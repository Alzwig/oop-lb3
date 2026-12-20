#include "consoleRender.h"
#include "../statuses/statusType.h"

#include <iostream>

namespace {
const char* RESET = "[0m";
const char* CYAN = "[36m";
}

ConsoleRender::ConsoleRender(const RenderPalette& palette):
	palette_(palette) {
}

std::string ConsoleRender::RenderCell(const Game& game, const Position& position) const {
	const GameBoard& board = game.GetBoard();
	const VisibilityMap& visibility = game.GetVisibility();
	if (visibility.IsVisible(position)) {
		const Robot* robot = board.GetRobot(position);
		if (robot != nullptr) {
			switch (robot->GetTeam()) {
				case Team::Player: return palette_.Paint(mode_, RenderEntity::Player, true);
				case Team::Ally: return palette_.Paint(mode_, RenderEntity::Ally, true);
				case Team::Enemy: return palette_.Paint(mode_, RenderEntity::Enemy, true);
			}
		}
		return palette_.Paint(mode_, GetCellEntity(board.GetCell(position)), true);
	}
	if (visibility.IsKnown(position)) {
		CellType type = board.GetCell(position).GetType();
		if (type == CellType::Wall || type == CellType::Slow) {
			return palette_.Paint(mode_, GetCellEntity(board.GetCell(position)), true, true);
		}
	}
	return palette_.Paint(mode_, RenderEntity::Unknown, true);
}

RenderEntity ConsoleRender::GetCellEntity(const Cell& cell) const {
	if (cell.GetType() == CellType::Wall) {
		return RenderEntity::Wall;
	}
	if (cell.GetType() == CellType::Slow) {
		return RenderEntity::Slow;
	}
	for (const auto& status : cell.GetStatuses()) {
		if (status->GetType() == StatusType::ItemPickup) {
			return RenderEntity::Item;
		}
	}
	return cell.HasStatuses() ? RenderEntity::Status : RenderEntity::Floor;
}

void ConsoleRender::DrawStatus(const Game& game, const std::string& slotKeys) const {
	const PlayerRobot& player = game.GetPlayer();
	std::cout << "   Ранг: " << player.GetRank()
		<< "   Опыт: " << player.GetExp() << "\n";
	std::cout << "Статусы:";
	for (const auto& status : player.GetStatuses().GetAll()) {
		std::cout << " " << status->GetDescription();
	}
	std::cout << "\n";
	const Inventory& inventory = player.GetInventory();
	std::cout << "Инвентарь (" << inventory.GetCount() << "/" << inventory.GetCapacity() << "):";
	for (std::size_t index = 0; index < inventory.GetCount(); ++index) {
		std::cout << " [" << slotKeys.at(index) << "] " << inventory.Get(index).GetName();
	}
	std::cout << "\n";
	const AbilitySet& abilities = player.GetAbilities();
	for (std::size_t index = 0; index < abilities.GetCount(); ++index) {
		std::cout << "[" << slotKeys.at(index) << "] " << abilities.Get(index).GetName()
			<< ", энергия: " << abilities.Get(index).GetEnergyCost() << "\n";
	}
	std::cout << "Режим отображения: " << GetModeName() << "\n";
}

void ConsoleRender::DrawLegend() const {
	std::cout << palette_.Paint(mode_, RenderEntity::Player, false) << " игрок  "
		<< palette_.Paint(mode_, RenderEntity::Ally, false) << " союзник  "
		<< palette_.Paint(mode_, RenderEntity::Enemy, false) << " враг  "
		<< palette_.Paint(mode_, RenderEntity::Wall, false) << " стена  "
		<< palette_.Paint(mode_, RenderEntity::Slow, false) << " медленная  "
		<< palette_.Paint(mode_, RenderEntity::Status, false) << " статус  "
		<< palette_.Paint(mode_, RenderEntity::Item, false) << " предмет  "
		<< palette_.Paint(mode_, RenderEntity::Unknown, false) << " неизвестно\n";
}

void ConsoleRender::DrawEnemies(const Game& game) const {
	const GameBoard& board = game.GetBoard();
	const VisibilityMap& visibility = game.GetVisibility();
	for (const auto& robot : game.GetRobots()) {
		if (robot->GetTeam() != Team::Enemy || !robot->IsAlive()) {
			continue;
		}
		Position position = board.GetPositionOf(*robot);
		if (!visibility.IsVisible(position)) {
			continue;
		}
		const EnemyRobot& enemy = static_cast<const EnemyRobot&>(*robot);
		std::cout << palette_.Paint(mode_, RenderEntity::Enemy, false) << " (" << position.GetX() << "," << position.GetY() << ")"
			<< " Ранг: " << enemy.GetRank() << "  HP: " << enemy.GetHealth() << "/" << enemy.GetMaxHealth();
		for (const auto& status : robot->GetStatuses().GetAll()) {
			std::cout << " " << status->GetDescription();
		}
		std::cout << "\n";
	}
}

void ConsoleRender::DrawHUD(const Game& game) const {
	const PlayerRobot& player = game.GetPlayer();
	std::cout << "Скорость: " << player.GetRemainingSpeed()
		<< "  HP: " << player.GetHealth() << "/" << player.GetMaxHealth()
		<< "  Энергия: " << player.GetEnergy() << "/" << player.GetMaxEnergy()
        << "  Атака: " << player.GetAttack();
}

void ConsoleRender::SwitchMode() {
	switch (mode_) {
		case RenderMode::Standard:
			mode_ = RenderMode::HighlightEnemies;
			break;
		case RenderMode::HighlightEnemies:
			mode_ = RenderMode::HighlightImpassable;
			break;
		case RenderMode::HighlightImpassable:
			mode_ = RenderMode::HighlightStatusCells;
			break;
		case RenderMode::HighlightStatusCells:
			mode_ = RenderMode::Standard;
			break;
	}
}

std::string ConsoleRender::GetModeName() const {
	switch (mode_) {
		case RenderMode::Standard: return "стандартный";
		case RenderMode::HighlightEnemies: return "подсветка врагов";
		case RenderMode::HighlightImpassable: return "подсветка непроходимых клеток";
		case RenderMode::HighlightStatusCells: return "подсветка клеток со статусами";
	}
	return "";
}

bool ConsoleRender::IsHighlighted(const Game& game, const Position& position) const {
	const GameBoard& board = game.GetBoard();
	const VisibilityMap& visibility = game.GetVisibility();
	bool visible = visibility.IsVisible(position);
	switch (mode_) {
		case RenderMode::HighlightEnemies: {
			if (!visible) {
				return false;
			}
			Robot* robot = board.GetRobot(position);
			return robot != nullptr && robot->GetTeam() == Team::Enemy;
		}
		case RenderMode::HighlightImpassable:
			return (visible || visibility.IsKnown(position)) && !board.GetCell(position).IsPassable();
		case RenderMode::HighlightStatusCells:
			return visible && board.GetCell(position).HasStatuses();
		default:
			return false;
	}
}


void ConsoleRender::Draw(const Game& game, const std::string& slotKeys) const {
    const GameBoard& board = game.GetBoard();
    int width = board.GetWidth();
    int height = board.GetHeight();

    std::cout << "\n   ";
    for (int x = 0; x < width; ++x) {
        std::cout << CYAN << (x % 10) << " " << RESET;
    }
    std::cout << "\n  +" << std::string(width * 2, '-') << "+\n";

    for (int y = 0; y < height; ++y) {
        std::cout << CYAN << (y % 10) << RESET << " |";
        for (int x = 0; x < width; ++x) {
            Position position(x, y);
			if (IsHighlighted(game, position)) {
				std::cout << palette_.GetBackground(mode_) << RenderCell(game, position) << RESET;
			} else {
				std::cout << RenderCell(game, position);
			}
        }
        std::cout << "|\n";
    }
    std::cout << "  +" << std::string(width * 2, '-') << "+\n";

    DrawLegend();
    DrawEnemies(game);
    DrawHUD(game);
    DrawStatus(game, slotKeys);
}


void ConsoleRender::DrawMenu(const std::string& title,
	const std::vector<std::pair<char, std::string>>& entries) const {
	std::cout << "\n" << title << "\n";
	for (const auto& entry : entries) {
		std::cout << entry.first << ". " << entry.second << "\n";
	}
	ShowPrompt("> ");
}

void ConsoleRender::ShowMessage(const std::string& message) const {
	std::cout << message << "\n";
}

void ConsoleRender::ShowPrompt(const std::string& prompt) const {
	std::cout << prompt;
}
