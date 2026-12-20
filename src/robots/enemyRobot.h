#ifndef ENEMY_ROBOT_H
#define ENEMY_ROBOT_H

#include "robot.h"
#include "../game/gameRules.h"

class EnemyRobot : public Robot {
	public:
		explicit EnemyRobot(int rank, const GameRules& rules = GameRules{});
		int GetRank() const;

	private:
		int rank_;
};

#endif