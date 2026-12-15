#include "item.h"

#include "../robots/robot.h"

namespace {
const int ATTACK_BONUS = 5;
const int ATTACK_BONUS_TURNS = 3;
const int ENERGY_AMOUNT = 10;
const int HEAL_AMOUNT = 15;
}

Item::Item(ItemType type):
	type_(type) {
}

ItemType Item::GetType() const {
	return type_;
}

std::string Item::GetName() const {
	switch (type_) {
		case ItemType::AttackBoost: return "Усилитель атаки (+5 на 3 хода)";
		case ItemType::EnergyPotion: return "Батарея (+10 энергии)";
		case ItemType::HealthPotion: return "Ремкомплект (+15 HP)";
	}
	return "";
}

void Item::Use(Robot& user) const {
	switch (type_) {
		case ItemType::AttackBoost:
			user.AddAttackBoost(ATTACK_BONUS, ATTACK_BONUS_TURNS);
			break;
		case ItemType::EnergyPotion:
			user.RestoreEnergy(ENERGY_AMOUNT);
			break;
		case ItemType::HealthPotion:
			user.Heal(HEAL_AMOUNT);
			break;
	}
}