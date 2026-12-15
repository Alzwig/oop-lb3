#include "enemyRobot.h"

#include <limits>
#include <stdexcept>

namespace {
const int MAX_ENERGY = 20;
const int SPEED = 4;
const int VISION = 3;
}

EnemyRobot::EnemyRobot(int rank, const GameRules& rules):
	Robot(Team::Enemy, rules.GetEnemyHealth(), MAX_ENERGY, rules.GetEnemyAttack(), SPEED, VISION),
	rank_(rank) {
	const int healthPerRank = 10;
	const int attackPerRank = 2;
	const int maxRank = (std::numeric_limits<int>::max() - GetMaxHealth()) / healthPerRank + 1;
	if (rank < 1 || rank > maxRank) {
		throw std::invalid_argument("Недопустимый ранг врага");
	}
	if (rank > 1) {
		IncreaseMaxHealth((rank - 1) * healthPerRank);
		IncreaseAttack((rank - 1) * attackPerRank);
	}
}

int EnemyRobot::GetRank() const {
	return rank_;
}
