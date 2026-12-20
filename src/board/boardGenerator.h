#ifndef BOARD_GENERATOR_H
#define BOARD_GENERATOR_H

#include <vector>

#include "../game/game.h"
#include "../statuses/statusFactory.h"
#include "../statuses/statusType.h"
#include "../utils/randomGenerator.h"

class BoardGenerator {
	public:
		explicit BoardGenerator(RandomGenerator& random);

		void Fill(Game& game, const Position& playerStart, int statusCellCount);

	private:
		Cell BuildCell(CellType type);

		RandomGenerator& random_;
		StatusFactory factory_;
};

#endif