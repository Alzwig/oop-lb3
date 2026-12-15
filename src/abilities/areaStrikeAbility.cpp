#include "areaStrikeAbility.h"

#include "abilityContext.h"
#include "../game/game.h"
#include "../statuses/overloadStatus.h"

namespace {
const int START_RADIUS = 1;
const int DAMAGE = 15;
const int ENERGY_COST = 20;
}

AreaStrikeAbility::AreaStrikeAbility():
	radius_(START_RADIUS),
	damage_(DAMAGE) {
}

AbilityType AreaStrikeAbility::GetType() const {
	return AbilityType::AreaStrike;
}

std::string AreaStrikeAbility::GetName() const {
	return "Удар вокруг (радиус " + std::to_string(radius_) + ", урон " + std::to_string(damage_) + ")";
}

int AreaStrikeAbility::GetEnergyCost() const {
	return ENERGY_COST;
}

bool AreaStrikeAbility::RequiresTarget() const {
	return false;
}

std::string AreaStrikeAbility::GetUnusableReason(const AbilityContext&) const {
	return "";
}

void AreaStrikeAbility::Use(AbilityContext& context) {
	Game& game = context.GetGame();
	Robot& user = context.GetUser();
	Position center = game.GetBoard().GetPositionOf(user);
	for (Robot* target : game.GetBoard().GetRobotsInRadius(center, radius_)) {
		if (!user.IsEnemy(*target)) {
			continue;
		}
		game.DealDamage(user, *target, damage_);
        if (target->IsAlive()) {
			target->AddStatus(OverloadStatus());
		}
	}
}

void AreaStrikeAbility::ApplyUpgrade() {
	++radius_;
}

std::string AreaStrikeAbility::GetUpgradeDescription() const {
	return "Удар вокруг: радиус " + std::to_string(radius_) + " -> " + std::to_string(radius_ + 1);
}

bool AreaStrikeAbility::CanUpgrade() const {
	return true;
}
