#ifndef ABILITY_CONTEXT_H
#define ABILITY_CONTEXT_H

#include <optional>

#include "../position/position.h"

class Game;
class Robot;

class AbilityContext {
	public:
		AbilityContext(Game& game, Robot& user, const std::optional<Position>& target);

		Game& GetGame() const;
		Robot& GetUser() const;
		bool HasTarget() const;
		const Position& GetTarget() const;

	private:
		Game& game_;
		Robot& user_;
		std::optional<Position> target_;
};

#endif