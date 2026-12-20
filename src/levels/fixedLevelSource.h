#ifndef FIXED_LEVEL_SOURCE_H
#define FIXED_LEVEL_SOURCE_H

#include "../game/game.h"

#include <memory>
#include <string>
#include <vector>

class FixedLevelSource {
	public:
		FixedLevelSource(RandomGenerator& random, const std::string& path);
		FixedLevelSource(RandomGenerator& random, const std::vector<std::vector<std::string>>& layouts);
		const std::vector<std::vector<std::string>>& GetLayouts() const;
		std::unique_ptr<Game> Create(int levelNumber, Game* previousLevel, const GameRules& rules = GameRules{}) const;

	private:
		void AddLayout(const std::vector<std::string>& rows);
		void PlaceCell(Game& game, const Position& position, char symbol) const;

		RandomGenerator& random_;
		std::vector<std::vector<std::string>> layouts_;
};

#endif
