#include "enemyRobot.h"

namespace {
const int MAX_HEALTH = 100;
const int MAX_ENERGY = 20;
const int ATTACK_POWER = 5;
const int SPEED = 4;
const int VISION = 3;
}

EnemyRobot::EnemyRobot():
	Robot(Team::Enemy, MAX_HEALTH, MAX_ENERGY, ATTACK_POWER, SPEED, VISION) {
}