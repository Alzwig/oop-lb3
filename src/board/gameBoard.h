#ifndef GAME_BOARD_H
#define GAME_BOARD_H

#include <vector>

#include "../cell/cell.h"
#include "../position/position.h"
#include "../robots/robot.h"
#include "../utils/randomGenerator.h"

class GameBoard {
    public:
        GameBoard(int width, int height);
        int GetWidth() const;
        int GetHeight() const;
        bool IsInside(const Position& position) const;

        const Cell& GetCell(const Position& position) const;
        void SetCell(const Position& position, const Cell& cell);

        bool IsFree(const Position& position) const;
        Robot* GetRobot(const Position& position) const;
        Position GetPositionOf(const Robot& robot) const;
        bool ContainsRobot(const Robot& robot) const;

        void PlaceRobot(Robot& robot, const Position& position);
        void MoveRobot(const Position& from, const Position& to);
        void RemoveRobot(const Position& position);

        int ActivateCell(const Position& position, Robot& robot, RandomGenerator& random);

        std::vector<Robot*> GetRobotsInRadius(const Position& center, int radius) const;
    private:
        int width_;
        int height_;
        std::vector<std::vector<Cell>> cells_;
        std::vector<std::vector<Robot*>> robots_;
};

#endif