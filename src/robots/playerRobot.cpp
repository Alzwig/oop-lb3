#include "playerRobot.h"
#include "../abilities/abilityFactory.h"

#include <stdexcept>
#include <cstddef>

namespace {
const int MAX_HEALTH = 100;
const int MAX_ENERGY = 50;
const int ATTACK_POWER = 15;
const int SPEED = 4;
const int VISION = 3;
const int START_MAX_EXP = 100;
const int EXP_FOR_KILL = 100;
const int HEALTH_PER_RANK = 10;
const int ENERGY_PER_RANK = 10;
const int ATTACK_PER_RANK = 2;
const int INVENTORY_CAPACITY = 3;
}

PlayerRobot::PlayerRobot():
	Robot(Team::Player, MAX_HEALTH, MAX_ENERGY, ATTACK_POWER, SPEED, VISION),
	exp_(START_MAX_EXP, 0),
	rank_(1), 
    pendingRankUps_(0),
    inventory_(INVENTORY_CAPACITY) {
}

int PlayerRobot::GetRank() const {
	return rank_;
}

int PlayerRobot::GetExp() const {
	return exp_.GetCurrent();
}

int PlayerRobot::GetMaxExp() const {
	return exp_.GetMax();
}

void PlayerRobot::GainExperience(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Опыт не может быть отрицательным");
	}
	int total = exp_.GetCurrent() + amount;
	while (total >= exp_.GetMax()) {
		total -= exp_.GetMax();
		RankUp();
	}
	exp_.Increase(total);
}

void PlayerRobot::OnEnemyDefeated(Robot&) {
	GainExperience(EXP_FOR_KILL);
}

void PlayerRobot::RankUp() {
	++rank_;
    ++pendingRankUps_;
	IncreaseMaxHealth(HEALTH_PER_RANK);
	IncreaseMaxEnergy(ENERGY_PER_RANK);
	IncreaseAttack(ATTACK_PER_RANK);
	exp_ = Value(exp_.GetMax() * 2, 0);
}

int PlayerRobot::GetPendingRankUps() const {
	return pendingRankUps_;
}

void PlayerRobot::ApplyRankUpChoice(const RankUpChoice& choice) {
	if (pendingRankUps_ <= 0) {
		throw std::logic_error("Нет неразобранных повышений ранга");
	}
	AbilitySet& abilities = GetAbilities();
	if (choice.GetKind() == RankUpChoice::Kind::NewAbility) {
		AbilityFactory factory;
		abilities.Add(factory.Create(choice.GetAbilityType()));
	} else {
		Ability& ability = abilities.GetByType(choice.GetAbilityType());
		if (!ability.CanUpgrade()) {
			throw std::logic_error("Способность нельзя улучшить");
		}
		ability.Upgrade();
	}
	--pendingRankUps_;
}

void PlayerRobot::DiscardRankUp() {
	if (pendingRankUps_ <= 0) {
		throw std::logic_error("Нет неразобранных повышений ранга");
	}
	--pendingRankUps_;
}

Inventory& PlayerRobot::GetInventory() {
	return inventory_;
}

const Inventory& PlayerRobot::GetInventory() const {
	return inventory_;
}

bool PlayerRobot::TryReceiveItem(ItemType type) {
	if (inventory_.IsFull()) {
		return false;
	}
	inventory_.Add(Item(type));
	return true;
}