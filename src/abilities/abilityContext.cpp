#include "abilityContext.h"

#include <stdexcept>

AbilityContext::AbilityContext(Game& game, Robot& user, const std::optional<Position>& target):
	game_(game),
	user_(user),
	target_(target) {
}

Game& AbilityContext::GetGame() const {
	return game_;
}

Robot& AbilityContext::GetUser() const {
	return user_;
}

bool AbilityContext::HasTarget() const {
	return target_.has_value();
}

const Position& AbilityContext::GetTarget() const {
	if (!target_.has_value()) {
		throw std::logic_error("Цель не задана");
	}
	return *target_;
}