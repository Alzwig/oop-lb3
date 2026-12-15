#include "game.h"
#include "../abilities/abilityContext.h"
#include "../abilities/abilityFactory.h"
#include "../statuses/statusFactory.h"

#include <array>
#include <cmath>
#include <stdexcept>
#include <memory>
#include <utility>
#include <algorithm>

Game::Game(int width, int height, RandomGenerator& random, const GameRules& rules):
    board_(width, height),
    visibility_(width, height),
	random_(random),
	rules_(rules),
    currentTeam_(Team::Player),
    player_(nullptr) {
}

void Game::SetCell(const Position& position, const Cell& cell) {
    board_.SetCell(position, cell);
    UpdateVisibility();
}

void Game::RememberCell(const Position& position) {
	visibility_.MarkKnown(position);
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

PlayerRobot& Game::AddPlayer(const Position& position, Game* previousLevel) {
	if (player_ != nullptr) {
		throw std::logic_error("Игрок уже добавлен");
	}
	if (!board_.IsFree(position)) {
		throw std::invalid_argument("Стартовая клетка игрока занята или непроходима");
	}

	robots_.reserve(robots_.size() + 1);
	std::unique_ptr<Robot> robot;
	if (previousLevel == nullptr) {
		robot = std::make_unique<PlayerRobot>();
	} else {
		robot = previousLevel->TakePlayer();
	}

	PlayerRobot& player = static_cast<PlayerRobot&>(*robot);
	PlaceRobot(std::move(robot), position);
	player_ = &player;
	if (previousLevel != nullptr) {
		player.ResetForNextLevel(rules_.HasModifier(GameModifier::KeepStatusesBetweenLevels));
	}
	UpdateVisibility();
	return player;
}

std::unique_ptr<Robot> Game::TakePlayer() {
	PlayerRobot& player = GetPlayer();
	if (!player.IsAlive()) {
		throw std::logic_error("Погибший игрок не может перейти на следующий уровень");
	}
	Position position = board_.GetPositionOf(player);
	for (auto robot = robots_.begin(); robot != robots_.end(); ++robot) {
		if (robot->get() == player_) {
			std::unique_ptr<Robot> result = std::move(*robot);
			board_.RemoveRobot(position);
			robots_.erase(robot);
			player_ = nullptr;
			UpdateVisibility();
			return result;
		}
	}
	throw std::logic_error("Игрок отсутствует в списке роботов");
}

EnemyRobot& Game::AddEnemy(const Position& position, int rank, AbilityType ability) {
	auto robot = std::make_unique<EnemyRobot>(rank, rules_);
	EnemyRobot& reference = *robot;
	AbilityFactory factory;
	reference.GetAbilities().Add(factory.Create(ability));
	PlaceRobot(std::move(robot), position);
	return reference;
}

AllyRobot& Game::AddAlly(const Position& position) {
	auto robot = std::make_unique<AllyRobot>();
	AllyRobot& reference = *robot;
	PlaceRobot(std::move(robot), position);
	return reference;
}

void Game::PlaceRobot(std::unique_ptr<Robot> robot, const Position& position) {
	robots_.push_back(std::move(robot));
	try {
		board_.PlaceRobot(*robots_.back(), position);
	} catch (...) {
		robots_.pop_back();
		throw;
	}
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


const GameRules& Game::GetRules() const {
	return rules_;
}

bool Game::IsPlayerAbilityUsed() const {
	return playerAbilityUsed_;
}

void Game::RestorePlayerAbilityUsed(bool used) {
	if (used && !rules_.HasModifier(GameModifier::OneAbilityPerTurn)) {
		throw std::invalid_argument("Лимит способностей выключен");
	}
	playerAbilityUsed_ = used;
}

void Game::ApplyRankUpChoice(const RankUpChoice& choice) {
	if (choice.GetKind() == RankUpChoice::Kind::Upgrade && rules_.HasModifier(GameModifier::NoAbilityUpgrades)) {
		throw std::logic_error("На этой сложности способности улучшать нельзя");
	}
	GetPlayer().ApplyRankUpChoice(choice);
}

void Game::StartPlayerTurn() {
	PlayerRobot& player = GetPlayer();
	currentTeam_ = Team::Player;
	playerAbilityUsed_ = false;
	if (player.IsAlive()) {
		player.RestoreSpeed();
		if (rules_.HasModifier(GameModifier::RandomStatusEachTurn)) {
			const std::array possible = {StatusType::Slow, StatusType::Overload, StatusType::Burn, StatusType::Shield};
			int index = random_.NextInt(0, static_cast<int>(possible.size()) - 1);
			auto status = StatusFactory().Create(possible[index]);
			player.AddStatus(*status);
			notices_.push_back("Случайный статус: " + status->GetDescription());
		}
	}
	StartTeamTurn(Team::Player);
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
	if (IsVictory() || IsDefeat()) {
		currentTeam_ = Team::Player;
		return;
	}
	EndRound();
}

void Game::EndRound() {
	for (auto& robotPtr : robots_) {
		if (robotPtr->IsAlive()) {
			robotPtr->RestoreEnergy(10);
		}
	}
	StartPlayerTurn();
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
	bool abilityLimited = &user == player_ && rules_.HasModifier(GameModifier::OneAbilityPerTurn);
	if (abilityLimited && playerAbilityUsed_) {
		throw std::logic_error("Можно использовать только одну способность за ход");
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
	if (abilityLimited) {
		playerAbilityUsed_ = true;
	}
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
