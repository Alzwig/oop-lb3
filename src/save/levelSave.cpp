#include "levelSave.h"
#include "../abilities/abilityFactory.h"
#include "../statuses/burnStatus.h"
#include "../statuses/itemPickupStatus.h"
#include "../statuses/overloadStatus.h"
#include "../statuses/shieldStatus.h"
#include "../statuses/slowStatus.h"

#include <algorithm>
#include <set>
#include <stdexcept>

SaveJson LevelSave::Write(const Game& game) const {
	SaveJson robots = SaveJson::array();
	for (const auto& robot : game.GetRobots()) {
		if (robot->IsAlive()) {
			robots.push_back(WriteRobot(*robot, game.GetBoard().GetPositionOf(*robot)));
		}
	}
	return {{"robots", std::move(robots)}, {"board", WriteBoard(game)}, {"playerAbilityUsed", game.IsPlayerAbilityUsed()}};
}

std::unique_ptr<Game> LevelSave::Read(const SaveJson& level, RandomGenerator& random, const GameRules& rules) const {
	SaveReader reader(level);
	SaveReader board(level.at("board"));
	int width = board.ReadNumber("width", 1, SaveFormat::MAX_FIELD_SIZE);
	int height = board.ReadNumber("height", 1, SaveFormat::MAX_FIELD_SIZE);
	auto game = std::make_unique<Game>(width, height, random, rules);
	ReadBoard(board, *game);
	for (const auto& robot : reader.ReadArray("robots", 1, width * height)) {
		ReadRobot(robot, *game);
	}
	game->GetPlayer();
	return game;
}

SaveJson LevelSave::WriteBoard(const Game& game) const {
	const GameBoard& board = game.GetBoard();
	SaveJson rows = SaveJson::array();
	for (int y = 0; y < board.GetHeight(); ++y) {
		SaveJson row = SaveJson::array();
		for (int x = 0; x < board.GetWidth(); ++x) {
			Position position(x, y);
			const Cell& cell = board.GetCell(position);
			SaveJson statuses = SaveJson::array();
			for (const auto& status : cell.GetStatuses()) {
				statuses.push_back(WriteStatus(*status));
			}
			row.push_back({
				{"type", SaveFormat::CELL_TYPES.at(static_cast<int>(cell.GetType()))},
				{"known", game.GetVisibility().IsKnown(position)},
				{"statuses", std::move(statuses)}
			});
		}
		rows.push_back(std::move(row));
	}
	return {{"width", board.GetWidth()}, {"height", board.GetHeight()}, {"cells", std::move(rows)}};
}

void LevelSave::ReadBoard(const SaveReader& board, Game& game) const {
	int height = game.GetBoard().GetHeight();
	int width = game.GetBoard().GetWidth();
	const SaveJson& rows = board.ReadArray("cells", height, height);
	for (int y = 0; y < height; ++y) {
		const SaveJson& row = rows.at(y);
		if (!row.is_array() || row.size() != static_cast<std::size_t>(width)) {
			throw std::runtime_error("Строка поля не соответствует ширине карты");
		}
		for (int x = 0; x < width; ++x) {
			SaveReader entry(row.at(x));
			Position position(x, y);
			CellType type = static_cast<CellType>(entry.ReadChoice("type", SaveFormat::CELL_TYPES));
			Cell cell(type);
			for (const auto& status : entry.ReadArray("statuses", 0, SaveFormat::MAX_CELL_STATUSES)) {
				cell.AddStatus(*ReadStatus(status, true));
			}
			game.SetCell(position, cell);
			if (entry.ReadFlag("known")) {
				if (type == CellType::Normal) {
					throw std::runtime_error("В памяти карты могут быть только стены и медленные клетки");
				}
				game.RememberCell(position);
			}
		}
	}
}

SaveJson LevelSave::WriteRobot(const Robot& robot, const Position& position) const {
	SaveJson data = {
		{"team", SaveFormat::TEAMS.at(static_cast<int>(robot.GetTeam()))},
		{"x", position.GetX()},
		{"y", position.GetY()},
		{"health", robot.GetHealth()},
		{"energy", robot.GetEnergy()},
		{"remainingSpeed", robot.GetRemainingSpeed()},
		{"attackBonus", robot.GetAttackBonus()},
		{"attackBonusTurns", robot.GetAttackBonusTurns()}
	};
	if (robot.GetTeam() == Team::Player) {
		WritePlayer(data, static_cast<const PlayerRobot&>(robot));
	} else if (robot.GetTeam() == Team::Enemy) {
		const EnemyRobot& enemy = static_cast<const EnemyRobot&>(robot);
		data["rank"] = enemy.GetRank();
		data["ability"] = SaveFormat::ABILITIES.at(static_cast<int>(enemy.GetAbilities().Get(0).GetType()));
	}
	data["statuses"] = SaveJson::array();
	for (const auto& status : robot.GetStatuses().GetAll()) {
		if (!status->IsExpired()) {
			data["statuses"].push_back(WriteStatus(*status));
		}
	}
	return data;
}

void LevelSave::ReadRobot(const SaveJson& data, Game& game) const {
	SaveReader reader(data);
	int x = reader.ReadNumber("x", 0, game.GetBoard().GetWidth() - 1);
	int y = reader.ReadNumber("y", 0, game.GetBoard().GetHeight() - 1);
	Robot& robot = PlaceRobot(reader, Position(x, y), game);
	ReadRobotState(reader, robot);
}

Robot& LevelSave::PlaceRobot(const SaveReader& reader, const Position& position, Game& game) const {
	Team team = static_cast<Team>(reader.ReadChoice("team", SaveFormat::TEAMS));
	switch (team) {
		case Team::Player: {
			PlayerRobot& player = game.AddPlayer(position);
			ReadPlayer(reader, player, game.GetRules());
			return player;
		}
		case Team::Ally:
			return game.AddAlly(position);
		case Team::Enemy: {
			int rank = reader.ReadNumber("rank", 1);
			AbilityType ability = static_cast<AbilityType>(reader.ReadChoice("ability", SaveFormat::ABILITIES));
			if (ability != AbilityType::Heal && ability != AbilityType::Teleport) {
				throw std::runtime_error("Некорректная способность врага");
			}
			return game.AddEnemy(position, rank, ability);
		}
	}
	throw std::runtime_error("Некорректная команда робота");
}

void LevelSave::WritePlayer(SaveJson& data, const PlayerRobot& player) const {
	data["rank"] = player.GetRank();
	data["experience"] = player.GetExp();
	data["pendingRankUps"] = player.GetPendingRankUps();

	const Inventory& inventory = player.GetInventory();
	data["items"] = SaveJson::array();
	for (std::size_t index = 0; index < inventory.GetCount(); ++index) {
		data["items"].push_back({{"type", SaveFormat::ITEMS.at(static_cast<int>(inventory.Get(index).GetType()))}});
	}
	const AbilitySet& abilities = player.GetAbilities();
	data["abilities"] = SaveJson::array();
	for (std::size_t index = 0; index < abilities.GetCount(); ++index) {
		const Ability& ability = abilities.Get(index);
		data["abilities"].push_back({
			{"type", SaveFormat::ABILITIES.at(static_cast<int>(ability.GetType()))},
			{"upgrades", ability.GetUpgradeCount()}
		});
	}
}

void LevelSave::ReadPlayer(const SaveReader& reader, PlayerRobot& player, const GameRules& rules) const {
	int rank = reader.ReadNumber("rank", 1);
	int experience = reader.ReadNumber("experience");
	int pending = reader.ReadNumber("pendingRankUps", 0, rank - 1);
	player.RestoreProgress(rank, experience, pending);
	for (const auto& item : reader.ReadArray("items", 0, static_cast<int>(player.GetInventory().GetCapacity()))) {
		ItemType type = static_cast<ItemType>(SaveReader(item).ReadChoice("type", SaveFormat::ITEMS));
		player.GetInventory().Add(Item(type));
	}

	AbilityFactory factory;
	int maxAbilities = std::min(rank - pending, static_cast<int>(factory.GetAllTypes().size()));
	const SaveJson& abilities = reader.ReadArray("abilities", 1, maxAbilities);
	int upgradesLeft = rules.HasModifier(GameModifier::NoAbilityUpgrades)
		? 0 : rank - pending - static_cast<int>(abilities.size());
	for (const auto& entry : abilities) {
		SaveReader abilityReader(entry);
		AbilityType type = static_cast<AbilityType>(abilityReader.ReadChoice("type", SaveFormat::ABILITIES));
		int upgrades = abilityReader.ReadNumber("upgrades", 0, upgradesLeft);
		auto ability = factory.Create(type);
		for (int upgrade = 0; upgrade < upgrades; ++upgrade) {
			if (!ability->CanUpgrade()) {
				throw std::runtime_error("Превышено число улучшений способности");
			}
			ability->Upgrade();
		}
		player.GetAbilities().Add(std::move(ability));
		upgradesLeft -= upgrades;
	}
}

void LevelSave::ReadRobotState(const SaveReader& reader, Robot& robot) const {
	int health = reader.ReadNumber("health", 1, robot.GetMaxHealth());
	int energy = reader.ReadNumber("energy", 0, robot.GetMaxEnergy());
	int speed = reader.ReadNumber("remainingSpeed", 0, robot.GetSpeed());
	int bonus = reader.ReadNumber("attackBonus", 0, std::numeric_limits<int>::max() - robot.GetAttack());
	int turns = reader.ReadNumber("attackBonusTurns");
	if ((bonus == 0) != (turns == 0)) {
		throw std::runtime_error("Некорректное усиление атаки");
	}
	robot.TakeDamage(robot.GetMaxHealth() - health);
	robot.SpendEnergy(robot.GetMaxEnergy() - energy);
	robot.SpendSpeed(robot.GetSpeed() - speed);
	if (bonus > 0) {
		robot.AddAttackBoost(bonus, turns);
	}

	std::set<StatusType> types;
	for (const auto& entry : reader.ReadArray("statuses", 0, SaveFormat::MAX_ROBOT_STATUSES)) {
		auto status = ReadStatus(entry, false);
		if (!types.insert(status->GetType()).second) {
			throw std::runtime_error("Статус робота повторяется");
		}
		robot.AddStatus(*status);
	}
}

SaveJson LevelSave::WriteStatus(const Status& status) const {
	SaveJson data = {{"type", SaveFormat::STATUSES.at(static_cast<int>(status.GetType()))}};
	switch (status.GetType()) {
		case StatusType::Slow:
			data["turns"] = static_cast<const SlowStatus&>(status).GetRemainingTurns();
			break;
		case StatusType::Burn:
			data["turns"] = static_cast<const BurnStatus&>(status).GetRemainingTurns();
			break;
		case StatusType::Shield:
			data["amount"] = static_cast<const ShieldStatus&>(status).GetRemainingAmount();
			break;
		case StatusType::ItemPickup:
			data["item"] = SaveFormat::ITEMS.at(static_cast<int>(static_cast<const ItemPickupStatus&>(status).GetItemType()));
			break;
		case StatusType::Overload:
			break;
	}
	return data;
}

std::unique_ptr<Status> LevelSave::ReadStatus(const SaveJson& data, bool onCell) const {
	SaveReader reader(data);
	StatusType type = static_cast<StatusType>(reader.ReadChoice("type", SaveFormat::STATUSES));
	switch (type) {
		case StatusType::Slow:
			return std::make_unique<SlowStatus>(reader.ReadNumber("turns", 1));
		case StatusType::Burn:
			return std::make_unique<BurnStatus>(reader.ReadNumber("turns", 1));
		case StatusType::Shield:
			return std::make_unique<ShieldStatus>(reader.ReadNumber("amount", 1));
		case StatusType::ItemPickup:
			if (!onCell) {
				throw std::runtime_error("Предмет должен лежать на клетке или быть в инвентаре");
			}
			return std::make_unique<ItemPickupStatus>(static_cast<ItemType>(reader.ReadChoice("item", SaveFormat::ITEMS)));
		case StatusType::Overload:
			return std::make_unique<OverloadStatus>();
	}
	throw std::runtime_error("Некорректный статус");
}
