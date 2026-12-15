#include "gameBoard.h"

#include <stdexcept>
#include <algorithm>

GameBoard::GameBoard(int width, int height):
    width_(width),
    height_(height),
    cells_(height, std::vector<Cell>(width, Cell(CellType::Normal))),
    robots_(height, std::vector<Robot*>(width, nullptr)) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Размеры поля должны быть больше нуля");
    }
}

int GameBoard::GetWidth() const {
    return width_;
}

int GameBoard::GetHeight() const {
    return height_;
}

bool GameBoard::IsInside(const Position& position) const {
    return position.GetX() >= 0 && position.GetX() < width_ && position.GetY() >= 0 && position.GetY() < height_;
}

const Cell& GameBoard::GetCell(const Position& position) const {
    if(!IsInside(position)) {
        throw std::out_of_range("Позиция вне поле");
    }
    return cells_[position.GetY()][position.GetX()];
}

void GameBoard::SetCell(const Position& position, const Cell& cell) {
    if(!IsInside(position)) {
        throw std::out_of_range("Позиция вне поле");
    }
    if (robots_[position.GetY()][position.GetX()] != nullptr &&
        cell.GetType() == CellType::Wall) {
        throw std::logic_error("Нельзя поставить стену под роботом");
    }
    cells_[position.GetY()][position.GetX()] = cell;
}

bool GameBoard::IsFree(const Position& position) const {
    if (!IsInside(position)) {
        return false;
    }
    return cells_[position.GetY()][position.GetX()].IsPassable() && robots_[position.GetY()][position.GetX()] == nullptr;
}

Robot* GameBoard::GetRobot(const Position& position) const {
    if (!IsInside(position)) {
        throw std::out_of_range("Позиция вне поле");
    }
    return robots_[position.GetY()][position.GetX()];
}

bool GameBoard::ContainsRobot(const Robot& robot) const {
    for (const auto& row : robots_) {
        for (const Robot* current : row) {
            if (current == &robot) {
                return true;
            }
        }
    }
    return false;
}

Position GameBoard::GetPositionOf(const Robot& robot) const {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            if (robots_[y][x] == &robot) {
                return Position(x, y);
            }
        }
    }
    throw std::invalid_argument("Робота нет на поле");
}

void GameBoard::PlaceRobot(Robot& robot, const Position& position) {
    if (!IsFree(position)) {
        throw std::invalid_argument("Клетка занята или непроходима");
    }
    if (ContainsRobot(robot)) {
        throw std::invalid_argument("Робот уже стоит на поле");
    }
    robots_[position.GetY()][position.GetX()] = &robot;
}

void GameBoard::MoveRobot(const Position& from, const Position& to) {
    if (GetRobot(from) == nullptr) {
        throw std::invalid_argument("В клетке нет робота");
    }
    if (!IsFree(to)) {
        throw std::invalid_argument("Клетка занята или непроходима");
    }
    robots_[to.GetY()][to.GetX()] = robots_[from.GetY()][from.GetX()];
    robots_[from.GetY()][from.GetX()] = nullptr;
}

void GameBoard::RemoveRobot(const Position& position) {
    if (!IsInside(position)) {
        throw std::out_of_range("Позиция вне поле");
    }
    robots_[position.GetY()][position.GetX()] = nullptr;
}

int GameBoard::ActivateCell(const Position& position, Robot& robot, RandomGenerator& random) {
	if (!IsInside(position)) {
		throw std::out_of_range("Позиция вне поле");
	}
	Cell& cell = cells_[position.GetY()][position.GetX()];
	if (!cell.HasStatuses()) {
		return 0;
	}
	std::vector<std::size_t> applied = cell.ApplyStatusesTo(robot);
	int notApplied = static_cast<int>(cell.GetStatusCount() - applied.size());
	if (!applied.empty()) {
		int lastIndex = static_cast<int>(applied.size()) - 1;
		cell.RemoveStatusAt(applied[random.NextInt(0, lastIndex)]);
	}
	return notApplied;
}

std::vector<Robot*> GameBoard::GetRobotsInRadius(const Position& center, int radius) const {
	if (radius < 0) {
		throw std::invalid_argument("Радиус не может быть отрицательным");
	}
	std::vector<Robot*> result;
	int fromY = std::max(0, center.GetY() - radius);
	int toY = std::min(height_ - 1, center.GetY() + radius);
	int fromX = std::max(0, center.GetX() - radius);
	int toX = std::min(width_ - 1, center.GetX() + radius);
	for (int y = fromY; y <= toY; ++y) {
		for (int x = fromX; x <= toX; ++x) {
			if (robots_[y][x] != nullptr) {
				result.push_back(robots_[y][x]);
			}
		}
	}
	return result;
}