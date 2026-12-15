#include "consoleRender.h"
#include "../statuses/statusType.h"

#include <iostream>

namespace {
const char* RESET = "\033[0m";
const char* GREEN = "\033[1;32m";
const char* RED = "\033[1;31m";
const char* GRAY = "\033[90m";
const char* YELLOW = "\033[33m";
const char* DIM = "\033[2m";
const char* CYAN = "\033[36m";
const char* BACKGROUND_ENEMY = "\033[43m";
const char* BACKGROUND_IMPASSABLE = "\033[41m";
const char* BACKGROUND_STATUS = "\033[45m";
}

std::string ConsoleRender::RenderCell(const Game& game, const Position& pos) const {
    const GameBoard& board = game.GetBoard();
    const VisibilityMap& vis = game.GetVisibility();

    if (vis.IsVisible(pos)) {
        Robot* robot = board.GetRobot(pos);
        if (robot != nullptr) {
            if (robot->GetTeam() == Team::Player) {
                return std::string(GREEN) + "P " + RESET;
            }
            if (robot->GetTeam() == Team::Ally) {
				return std::string(CYAN) + "A " + RESET;
            }
            return std::string(RED) + "E " + RESET;
        }
        // switch (board.GetCell(pos).GetType()) {
        //     case CellType::Wall: return std::string(GRAY) + "##" + RESET;
        //     case CellType::Slow: return std::string(YELLOW) + "~~" + RESET;
        //     default: return ". ";
        // }
        switch (board.GetCell(pos).GetType()) {
            case CellType::Wall: return std::string(GRAY) + "##" + RESET;
            case CellType::Slow: return std::string(YELLOW) + "~~" + RESET;
            default: {
	            const Cell& cell = board.GetCell(pos);
	            for (const auto& status : cell.GetStatuses()) {
		            if (status->GetType() == StatusType::ItemPickup) {
			            return std::string(GREEN) + "! " + RESET;
		            }
	            }
	            return cell.HasStatuses() ? std::string(CYAN) + "* " + RESET : ". ";
            }
        }
    }
    if (vis.IsKnown(pos)) {
        switch (board.GetCell(pos).GetType()) {
            case CellType::Wall: return std::string(DIM) + GRAY + "##" + RESET;
            case CellType::Slow: return std::string(DIM) + YELLOW + "~~" + RESET;
            default: break;
        }
    }
    return std::string(DIM) + "? " + RESET;
}


void ConsoleRender::DrawStatus(const Game& game) const {
    const PlayerRobot& player = game.GetPlayer();
    std::cout   << "   Ранг: " << player.GetRank()
                << "   Опыт: " << player.GetExp() << "\n";
    std::cout << "Статусы:";
	    for (const auto& status : player.GetStatuses().GetAll()) {
		    std::cout << " " << status->GetDescription();
	    }
	    std::cout << "\n";
    const Inventory& inventory = player.GetInventory();
    std::cout << "Инвентарь (" << inventory.GetCount() << "/" << inventory.GetCapacity() << "):";
    for (std::size_t i = 0; i < inventory.GetCount(); ++i) {
	    std::cout << " [" << (i + 1) << "] " << inventory.Get(i).GetName();
    }
    std::cout << "\n";
    const AbilitySet& abilities = player.GetAbilities();
	for (std::size_t i = 0; i < abilities.GetCount(); ++i) {
		std::cout << "[" << (i + 1) << "] " << abilities.Get(i).GetName()
				  << ", энергия: " << abilities.Get(i).GetEnergyCost() << "\n";
	}
    std::cout << "Режим отображения: " << GetModeName() << "\n";
    std::cout << "\n(w/a/s/d - ход, 1-9 - способность, i - инвентарь, m - режим отображения, q - конец хода, x - выход)\n> ";
}

void ConsoleRender::DrawLegend() const {
    std::cout   << GREEN << "P" << RESET << " игрок  "
                << CYAN << "A" << RESET << " союзник  "
                << RED << "E" << RESET << " враг  "
                << GRAY << "#" << RESET << " стена  "
                << YELLOW << "~" << RESET << " медленная  "
                << DIM << "?" << RESET << " неизвестно\n";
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
		std::cout << RED << "E" << RESET << " (" << position.GetX() << "," << position.GetY() << ") HP: "
			<< robot->GetHealth() << "/" << robot->GetMaxHealth();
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

const char* ConsoleRender::GetHighlightColor() const {
	switch (mode_) {
		case RenderMode::HighlightEnemies: return BACKGROUND_ENEMY;
		case RenderMode::HighlightImpassable: return BACKGROUND_IMPASSABLE;
		case RenderMode::HighlightStatusCells: return BACKGROUND_STATUS;
		default: return "";
	}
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


void ConsoleRender::Draw(const Game& game) const {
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
				std::cout << GetHighlightColor() << RenderCell(game, position) << RESET;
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
    DrawStatus(game);
}

