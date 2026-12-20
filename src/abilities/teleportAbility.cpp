#include "teleportAbility.h"

#include <algorithm>

#include "abilityContext.h"
#include "../game/game.h"

namespace {
const int RADIUS = 5;
const int START_ENERGY_COST = 20;
const int MIN_ENERGY_COST = 5;
const int COST_REDUCTION = 5;
}

TeleportAbility::TeleportAbility():
	energyCost_(START_ENERGY_COST) {
}

AbilityType TeleportAbility::GetType() const {
	return AbilityType::Teleport;
}

std::string TeleportAbility::GetName() const {
	return "Телепортация (радиус " + std::to_string(RADIUS) + ")";
}

int TeleportAbility::GetEnergyCost() const {
	return energyCost_;
}

bool TeleportAbility::RequiresTarget() const {
	return true;
}

std::string TeleportAbility::GetUnusableReason(const AbilityContext& context) const {
	if (!context.HasTarget()) {
		return "Нужно указать клетку";
	}
	const GameBoard& board = context.GetGame().GetBoard();
	const Position& target = context.GetTarget();
	if (!board.IsInside(target)) {
		return "Клетка вне поля";
	}
	Position origin = board.GetPositionOf(context.GetUser());
	if (origin.GetChebyshevDistanceTo(target) > RADIUS) {
		return "Ошибка телепорта: клетка дальше " + std::to_string(RADIUS) + " клеток";
	}
	if (!board.GetCell(target).IsPassable()) {
		return "Ошибка телепорта: клетка непроходима";
	}
	if (board.GetRobot(target) != nullptr) {
		return "Ошибка телепорта: клетка занята";
	}
	return "";
}

void TeleportAbility::Use(AbilityContext& context) {
	context.GetGame().TeleportRobot(context.GetUser(), context.GetTarget());
}

void TeleportAbility::ApplyUpgrade() {
	energyCost_ = std::max(MIN_ENERGY_COST, energyCost_ - COST_REDUCTION);
}

std::string TeleportAbility::GetUpgradeDescription() const {
	int newCost = std::max(MIN_ENERGY_COST, energyCost_ - COST_REDUCTION);
	return "Телепортация: энергия " + std::to_string(energyCost_) + " -> " + std::to_string(newCost);
}

bool TeleportAbility::CanUpgrade() const {
	return energyCost_ > MIN_ENERGY_COST;
}
