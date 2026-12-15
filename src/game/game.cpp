#include "game.h"
#include "../abilities/abilityContext.h"
#include "../abilities/abilityFactory.h"

#include <cmath>
#include <stdexcept>
#include <memory>
#include <utility>
#include <algorithm>

Game::Game(int width, int height, RandomGenerator& random):
    board_(width, height),
    visibility_(width, height),
    random_(random),
    currentTeam_(Team::Player),
    player_(nullptr) {
}

void Game::SetCell(const Position& position, const Cell& cell) {
    board_.SetCell(position, cell);
    UpdateVisibility();
}

PlayerRobot& Game::GetPlayer() {
	if (player_ == nullptr) {
		throw std::logic_error("Игрок ещё не добавлен");
	}
	return *player_;
}

const PlayerRobot& Game::GetPlayer() const {
	if (player_ == nullptr) {
		throw std::logic_error("Игрок ещё не добавлен");
	}
	return *player_;
}

Team Game::GetCurrentTeam() const {
    return currentTeam_;
}

const GameBoard& Game::GetBoard() const {
    return board_;
}

const VisibilityMap& Game::GetVisibility() const {
    return visibility_;
}

const std::vector<std::unique_ptr<Robot>>& Game::GetRobots() const {
    return robots_;
}

PlayerRobot& Game::AddPlayer(const Position& position) {
	if (player_ != nullptr) {
		throw std::logic_error("Игрок уже добавлен");
	}
	auto robot = std::make_unique<PlayerRobot>();
	PlayerRobot& reference = *robot;
	PlaceRobot(std::move(robot), position);
	player_ = &reference;
	UpdateVisibility();
	return reference;
}

EnemyRobot& Game::AddEnemy(const Position& position) {
	auto robot = std::make_unique<EnemyRobot>();
	EnemyRobot& reference = *robot;
	PlaceRobot(std::move(robot), position);
	AbilityFactory factory;
	AbilityType type = random_.NextInt(0, 1) == 0 ? AbilityType::Heal : AbilityType::Teleport;
	reference.GetAbilities().Add(factory.Create(type));
	return reference;
}

AllyRobot& Game::AddAlly(const Position& position) {
	auto robot = std::make_unique<AllyRobot>();
	AllyRobot& reference = *robot;
	PlaceRobot(std::move(robot), position);
	return reference;
}

void Game::PlaceRobot(std::unique_ptr<Robot> robot, const Position& position) {
	board_.PlaceRobot(*robot, position);
	robots_.push_back(std::move(robot));
}

void Game::UpdateVisibility() {
    visibility_.ClearVisible();
    for (auto& robotPtr : robots_) {
        if (robotPtr->GetTeam() != Team::Player) {
            continue;
        }
        if (!robotPtr->IsAlive()) {
            continue;
        }
        Position position = board_.GetPositionOf(*robotPtr);
        visibility_.Reveal(position, robotPtr->GetVision());
    }
    for (int y = 0; y < board_.GetHeight(); ++y) {
        for (int x = 0; x < board_.GetWidth(); ++x) {
            Position pos(x, y);
            if (!visibility_.IsVisible(pos)) {
                continue;
            }
            CellType type = board_.GetCell(pos).GetType();
            if (type == CellType::Wall || type == CellType::Slow) {
                visibility_.MarkKnown(pos);
            }
        }
    }
}

void Game::MoveRobot(Robot& robot, const Position& target) {
    if (!robot.IsAlive()){
        throw std::logic_error("Робот мертв");
    }
    Position from = board_.GetPositionOf(robot);
    if (from.GetStepDistanceTo(target) != 1) {
        throw std::invalid_argument("Цель должна быть соседней клеткой");
    }
    if (!board_.GetCell(target).IsPassable()) {
        throw std::invalid_argument("Клетка непроходима");
    }
    Robot* other = board_.GetRobot(target);
    if (other != nullptr) {
        Interact(robot, *other);
        return;
    } else {
        if (robot.IsMovementBlocked()) {
		    throw std::logic_error("Робот замедлен и не может двигаться");
	    }
	    int cost = board_.GetCell(target).GetMovementCost();
        robot.SpendSpeed(cost);
        board_.MoveRobot(from, target);
        ActivateCell(robot, target);
        UpdateVisibility();
    }
}

void Game::Interact(Robot& robot, Robot& target) {
	if (!robot.IsAlive() || !target.IsAlive()) {
		throw std::logic_error("Робот мертв");
	}
	if (&robot == &target) {
		throw std::invalid_argument("Робот не может взаимодействовать с собой");
	}
	if (robot.GetRemainingSpeed() <= 0) {
		throw std::logic_error("Ход закончен");
	}
	if (robot.IsEnemy(target)) {
		robot.Attack(target);
		if (!target.IsAlive()) {
			robot.OnEnemyDefeated(target);
		}
	} else {
		target.OnInteractedBy(robot);
	}
	RemoveIfDead(target);
	robot.SpendSpeed(robot.GetRemainingSpeed());
	UpdateVisibility();
}

void Game::RemoveIfDead(Robot& robot) {
	if (robot.IsAlive()) {
		return;
	}
	if (!board_.ContainsRobot(robot)) {
		return;
	}
	board_.RemoveRobot(board_.GetPositionOf(robot));
}


void Game::EndPlayerTurn() {
	if (currentTeam_ != Team::Player) {
		throw std::logic_error("Сейчас не ход игрока");
	}
	EndTeamTurn(Team::Player);
	currentTeam_ = Team::Enemy;
	StartTeamTurn(Team::Enemy);
	for (auto& robotPtr : robots_) {
		if (robotPtr->GetTeam() == Team::Enemy && robotPtr->IsAlive()) {
			robotPtr->RestoreSpeed();
		}
	}
	RunEnemyTurn();
	EndTeamTurn(Team::Enemy);
	EndRound();
}

void Game::EndRound() {
	for (auto& robotPtr : robots_) {
		if (robotPtr->IsAlive()) {
			robotPtr->RestoreEnergy(10);
		}
	}
	currentTeam_ = Team::Player;
	StartTeamTurn(Team::Player);
	for (auto& robotPtr : robots_) {
		if (robotPtr->GetTeam() == Team::Player && robotPtr->IsAlive()) {
			robotPtr->RestoreSpeed();
		}
	}
	UpdateVisibility();
}

bool Game::TryEnemyStep(Robot& enemy, int x, int y) {
    if (x < 0 || y < 0) {
        return false;
    }
    Position target(x, y);
    if (!board_.IsInside(target)) {
        return false;
    }
    if (!board_.GetCell(target).IsPassable()) {
        return false;
    }
    Robot* other = board_.GetRobot(target);
	if (other != nullptr) {
		if (!enemy.IsEnemy(*other)) {
			return false;
		}
	} else if (enemy.IsMovementBlocked() ||
		board_.GetCell(target).GetMovementCost() > enemy.GetRemainingSpeed()) {
		return false;
	}
    try {
        MoveRobot(enemy, target);
        return true;
    } catch (const std::exception&) {
        return false;
    }
}

void Game::RunEnemyTurn() {
    for (auto& robotPtr : robots_) {
        Robot& enemy = *robotPtr;
        if (enemy.GetTeam() != Team::Enemy || !enemy.IsAlive()) {
            continue;
        }
        UseEnemyAbilities(enemy);
        while (enemy.GetRemainingSpeed() > 0) {
            if (!GetPlayer().IsAlive()) {
                return;
            }
            Position from = board_.GetPositionOf(enemy);
            Position to = board_.GetPositionOf(GetPlayer());
            int dx = to.GetX() - from.GetX();
            int dy = to.GetY() - from.GetY();
            int stepX = (dx > 0) - (dx < 0);
            int stepY = (dy > 0) - (dy < 0);

            bool moved = false;
            if (std::abs(dx) >= std::abs(dy)) {
                if (stepX != 0) moved = TryEnemyStep(enemy, from.GetX() + stepX, from.GetY());
                if (!moved && stepY != 0) moved = TryEnemyStep(enemy, from.GetX(), from.GetY() + stepY);
            } else {
                if (stepY != 0) moved = TryEnemyStep(enemy, from.GetX(), from.GetY() + stepY);
                if (!moved && stepX != 0) moved = TryEnemyStep(enemy, from.GetX() + stepX, from.GetY());
            }
            if (!moved) {
                break;
            }
        }
    }
}

bool Game::IsVictory() const {
    for (const auto& robotPtr : robots_) {
        if (robotPtr->GetTeam() == Team::Enemy && robotPtr->IsAlive()) {
            return false;
        }
    }
    return true;
}

bool Game::IsDefeat() const {
    return !GetPlayer().IsAlive();
}

void Game::StartTeamTurn(Team team) {
	for (auto& robotPtr : robots_) {
		if (robotPtr->GetTeam() != team || !robotPtr->IsAlive()) {
			continue;
		}
		robotPtr->StartTurn();
		RemoveIfDead(*robotPtr);
	}
	UpdateVisibility();
}

void Game::EndTeamTurn(Team team) {
	for (auto& robotPtr : robots_) {
		if (robotPtr->GetTeam() == team && robotPtr->IsAlive()) {
			robotPtr->EndTurn();
		}
	}
}

bool Game::UseAbility(Robot& user, std::size_t index, const std::optional<Position>& target) {
	if (!user.IsAlive()) {
		throw std::logic_error("Робот мертв");
	}
	Ability& ability = user.GetAbilities().Get(index);
	AbilityContext context(*this, user, target);
	std::string reason = ability.GetUnusableReason(context);
	if (!reason.empty()) {
		throw std::invalid_argument(reason);
	}
	int cost = ability.GetEnergyCost();
	if (!user.HasEnergy(cost)) {
		throw std::logic_error("Недостаточно энергии");
	}
	if (!user.TryPermitAbility()) {
		return false;
	}
	ability.Use(context);
	user.SpendEnergy(cost);
	UpdateVisibility();
	return true;
}

void Game::DealDamage(Robot& attacker, Robot& target, int damage) {
	if (!attacker.IsEnemy(target)) {
		throw std::logic_error("Урон можно наносить только врагу");
	}
	target.TakeDamage(damage);
	if (!target.IsAlive()) {
		attacker.OnEnemyDefeated(target);
		RemoveIfDead(target);
	}
}

void Game::TeleportRobot(Robot& robot, const Position& target) {
	Position from = board_.GetPositionOf(robot);
	board_.MoveRobot(from, target);
	ActivateCell(robot, target);
	UpdateVisibility();
}

void Game::UseEnemyAbilities(Robot& enemy) {
	AbilitySet& abilities = enemy.GetAbilities();
	for (std::size_t i = 0; i < abilities.GetCount(); ++i) {
		switch (abilities.Get(i).GetType()) {
			case AbilityType::Heal:
				UseEnemyHeal(enemy, i);
				break;
			case AbilityType::Teleport:
				UseEnemyTeleport(enemy, i);
				break;
			default:
				break;
		}
	}
}

void Game::UseEnemyHeal(Robot& enemy, std::size_t index) {
	while (enemy.GetHealth() < enemy.GetMaxHealth() &&
		enemy.HasEnergy(enemy.GetAbilities().Get(index).GetEnergyCost())) {
		UseAbility(enemy, index, std::nullopt);
	}
}

void Game::UseEnemyTeleport(Robot& enemy, std::size_t index) {
	const int SEARCH_RADIUS = 5;
	while (GetPlayer().IsAlive() &&
		enemy.HasEnergy(enemy.GetAbilities().Get(index).GetEnergyCost())) {
		Position playerPosition = board_.GetPositionOf(GetPlayer());
		Position current = board_.GetPositionOf(enemy);
		int bestDistance = current.GetStepDistanceTo(playerPosition);
		if (bestDistance <= 1) {
			return;
		}
		std::optional<Position> best;
		int fromY = std::max(0, current.GetY() - SEARCH_RADIUS);
		int toY = std::min(board_.GetHeight() - 1, current.GetY() + SEARCH_RADIUS);
		int fromX = std::max(0, current.GetX() - SEARCH_RADIUS);
		int toX = std::min(board_.GetWidth() - 1, current.GetX() + SEARCH_RADIUS);
		for (int y = fromY; y <= toY; ++y) {
			for (int x = fromX; x <= toX; ++x) {
				Position candidate(x, y);
				int distance = candidate.GetStepDistanceTo(playerPosition);
				if (distance >= bestDistance) {
					continue;
				}
				AbilityContext context(*this, enemy, candidate);
				if (enemy.GetAbilities().Get(index).GetUnusableReason(context).empty()) {
					best = candidate;
					bestDistance = distance;
				}
			}
		}
		if (!best.has_value()) {
			return;
		}
		UseAbility(enemy, index, best);
	}
}

void Game::ActivateCell(Robot& robot, const Position& position) {
	int notApplied = board_.ActivateCell(position, robot, random_);
	if (notApplied > 0 && robot.GetTeam() == Team::Player) {
		notices_.push_back("Инвентарь полон: предмет остался на клетке");
	}
}

std::vector<std::string> Game::TakeNotices() {
	std::vector<std::string> result = std::move(notices_);
	notices_.clear();
	return result;
}