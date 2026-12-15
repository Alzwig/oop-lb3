#include "gameRules.h"

#include <algorithm>
#include <stdexcept>

GameRules::GameRules(Difficulty difficulty, const std::vector<GameModifier>& modifiers):
	difficulty_(difficulty) {
	if (difficulty < Difficulty::Easy || difficulty > Difficulty::Hard) {
		throw std::invalid_argument("Неизвестная сложность игры");
	}
	for (GameModifier modifier : modifiers) {
		if (modifier < GameModifier::OneAbilityPerTurn || modifier > GameModifier::NoAbilityUpgrades ||
			HasModifier(modifier)) {
			throw std::invalid_argument("Некорректный модификатор игры");
		}
		modifiers_.push_back(modifier);
	}
}

GameRules::GameRules(Difficulty difficulty, RandomGenerator& random):
	GameRules(difficulty) {
	std::vector<GameModifier> available = {
		GameModifier::OneAbilityPerTurn,
		GameModifier::RandomStatusEachTurn,
		GameModifier::KeepStatusesBetweenLevels,
		GameModifier::NoAbilityUpgrades
	};
	int count = GetRandomModifierCount();
	for (int index = 0; index < count; ++index) {
		int selected = random.NextInt(0, static_cast<int>(available.size()) - 1);
		modifiers_.push_back(available[selected]);
		available.erase(available.begin() + selected);
	}
}

Difficulty GameRules::GetDifficulty() const {
	return difficulty_;
}

const std::vector<GameModifier>& GameRules::GetModifiers() const {
	return modifiers_;
}

bool GameRules::HasModifier(GameModifier modifier) const {
	return std::find(modifiers_.begin(), modifiers_.end(), modifier) != modifiers_.end();
}

int GameRules::GetRandomModifierCount() const {
	switch (difficulty_) {
		case Difficulty::Easy: return 0;
		case Difficulty::Normal: return 1;
		case Difficulty::Hard: return 2;
	}
	throw std::logic_error("Неизвестная сложность игры");
}

int GameRules::GetEnemyHealth() const {
	switch (difficulty_) {
		case Difficulty::Easy: return 80;
		case Difficulty::Normal: return 100;
		case Difficulty::Hard: return 120;
	}
	throw std::logic_error("Неизвестная сложность игры");
}

int GameRules::GetEnemyAttack() const {
	switch (difficulty_) {
		case Difficulty::Easy: return 3;
		case Difficulty::Normal: return 5;
		case Difficulty::Hard: return 8;
	}
	throw std::logic_error("Неизвестная сложность игры");
}
