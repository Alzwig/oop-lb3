#include "rangedStrikeAbility.h"

#include "abilityContext.h"
#include "../game/game.h"
#include "../statuses/burnStatus.h"

namespace {
const int RADIUS = 3;
const int START_DAMAGE = 20;
const int DAMAGE_UPGRADE = 10;
const int ENERGY_COST = 15;
const int BURN_TURNS = 3;
}

RangedStrikeAbility::RangedStrikeAbility():
	damage_(START_DAMAGE) {
}

AbilityType RangedStrikeAbility::GetType() const {
	return AbilityType::RangedStrike;
}

std::string RangedStrikeAbility::GetName() const {
	return "Дальний удар (радиус " + std::to_string(RADIUS) + ", урон " + std::to_string(damage_) + ")";
}

int RangedStrikeAbility::GetEnergyCost() const {
	return ENERGY_COST;
}

bool RangedStrikeAbility::RequiresTarget() const {
	return true;
}

std::string RangedStrikeAbility::GetUnusableReason(const AbilityContext& context) const {
	if (!context.HasTarget()) {
		return "Нужно указать цель";
	}
	const GameBoard& board = context.GetGame().GetBoard();
	const Position& target = context.GetTarget();
	if (!board.IsInside(target)) {
		return "Цель вне поля";
	}
	Position origin = board.GetPositionOf(context.GetUser());
	if (origin.GetChebyshevDistanceTo(target) > RADIUS) {
		return "Цель дальше " + std::to_string(RADIUS) + " клеток";
	}
	Robot* robot = board.GetRobot(target);
	if (robot == nullptr || !context.GetUser().IsEnemy(*robot)) {
		return "В этой клетке нет врага";
	}
	return "";
}

void RangedStrikeAbility::Use(AbilityContext& context) {
	Game& game = context.GetGame();
	Robot* target = game.GetBoard().GetRobot(context.GetTarget());
	game.DealDamage(context.GetUser(), *target, damage_);
    if (target->IsAlive()) {
        target->AddStatus(BurnStatus(BURN_TURNS));
    }
}

void RangedStrikeAbility::ApplyUpgrade() {
	damage_ += DAMAGE_UPGRADE;
}

std::string RangedStrikeAbility::GetUpgradeDescription() const {
	return "Дальний удар: урон " + std::to_string(damage_) + " -> " + std::to_string(damage_ + DAMAGE_UPGRADE);
}

bool RangedStrikeAbility::CanUpgrade() const {
	return true;
}
