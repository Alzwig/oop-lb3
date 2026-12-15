#ifndef RANDOM_LEVEL_GENERATOR_H
#define RANDOM_LEVEL_GENERATOR_H

#include "../board/boardGenerator.h"

class RandomLevelGenerator {
	public:
		explicit RandomLevelGenerator(RandomGenerator& random);
		std::unique_ptr<Game> Create(int levelNumber, Game* previousLevel, const GameRules& rules = GameRules{});

	private:
		void AddTerrain(Game& game);
		Position ChooseFreePosition(const GameBoard& board, int firstColumn);

		RandomGenerator& random_;
		BoardGenerator boardGenerator_;
};

#endif
