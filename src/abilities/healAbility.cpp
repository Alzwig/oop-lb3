#include "healAbility.h"

#include "abilityContext.h"
#include "../robots/robot.h"
#include "../statuses/shieldStatus.h"

namespace {
const int START_HEAL_AMOUNT = 20;
const int HEAL_UPGRADE = 10;
const int ENERGY_COST = 15;
}

HealAbility::HealAbility():
	healAmount_(START_HEAL_AMOUNT) {
}

AbilityType HealAbility::GetType() const {
	return AbilityType::Heal;
}

std::string HealAbility::GetName() const {
	return "Лечение (+" + std::to_string(healAmount_) + " HP)";
}

int HealAbility::GetEnergyCost() const {
	return ENERGY_COST;
}

bool HealAbility::RequiresTarget() const {
	return false;
}

std::string HealAbility::GetUnusableReason(const AbilityContext&) const {
	return "";
}

void HealAbility::Use(AbilityContext& context) {
	Robot& user = context.GetUser();
	int excess = user.Heal(healAmount_);
	if (excess > 0) {
		user.AddStatus(ShieldStatus(excess));
	}
}

void HealAbility::ApplyUpgrade() {
	healAmount_ += HEAL_UPGRADE;
}

std::string HealAbility::GetUpgradeDescription() const {
	return "Лечение: " + std::to_string(healAmount_) + " -> " + std::to_string(healAmount_ + HEAL_UPGRADE);
}

bool HealAbility::CanUpgrade() const {
	return true;
}
