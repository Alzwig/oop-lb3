#include "allyRobot.h"

namespace {
const int MAX_HEALTH = 100;
const int MAX_ENERGY = 50;
const int ATTACK_POWER = 1;
const int SPEED = 0;
const int VISION = 0;
const int HEAL_AMOUNT = 10;
}

AllyRobot::AllyRobot():
	Robot(Team::Ally, MAX_HEALTH, MAX_ENERGY, ATTACK_POWER, SPEED, VISION),
	healAmount_(HEAL_AMOUNT) {
}

void AllyRobot::OnInteractedBy(Robot& initiator) {
	if (initiator.GetTeam() == Team::Enemy) {
		return;
	}
	initiator.Heal(healAmount_);
}