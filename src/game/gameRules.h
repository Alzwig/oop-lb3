#ifndef GAME_RULES_H
#define GAME_RULES_H

#include "difficulty.h"
#include "gameModifier.h"
#include "../utils/randomGenerator.h"

#include <vector>

class GameRules {
	public:
		GameRules(Difficulty difficulty = Difficulty::Normal, const std::vector<GameModifier>& modifiers = {});
		GameRules(Difficulty difficulty, RandomGenerator& random);

		Difficulty GetDifficulty() const;
		const std::vector<GameModifier>& GetModifiers() const;
		bool HasModifier(GameModifier modifier) const;
		int GetEnemyHealth() const;
		int GetEnemyAttack() const;

	private:
		int GetRandomModifierCount() const;

		Difficulty difficulty_;
		std::vector<GameModifier> modifiers_;
};

#endif
