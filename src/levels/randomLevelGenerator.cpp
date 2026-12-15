#include "randomLevelGenerator.h"

#include <algorithm>
#include <stdexcept>
#include <vector>

RandomLevelGenerator::RandomLevelGenerator(RandomGenerator& random):
	random_(random),
	boardGenerator_(random) {
}

std::unique_ptr<Game> RandomLevelGenerator::Create(int levelNumber, Game* previousLevel, const GameRules& rules) {
	if (levelNumber < 1) {
		throw std::invalid_argument("Номер уровня должен быть положительным");
	}
	const int width = 10;
	const int height = 8;
	auto game = std::make_unique<Game>(width, height, random_, rules);
	const GameBoard& board = game->GetBoard();
	Position playerStart(0, random_.NextInt(0, height - 1));
	AddTerrain(*game);
	game->AddAlly(ChooseFreePosition(board, 1));

	int enemyCount = 2 + std::min((levelNumber - 1) / 2, 3);
	const int maxEnemyRank = 1000000;
	int enemyRank = std::min(levelNumber, maxEnemyRank - 1) + 1;
	for (int enemyNumber = 0; enemyNumber < enemyCount; ++enemyNumber) {
		Position position = ChooseFreePosition(board, width / 2);
		AbilityType ability = random_.NextInt(0, 1) == 0 ? AbilityType::Heal : AbilityType::Teleport;
		game->AddEnemy(position, enemyRank, ability);
	}

	int statusCellCount = 12 + 6 * std::min(levelNumber - 1, width * height);
	boardGenerator_.Fill(*game, playerStart, statusCellCount);
	game->AddPlayer(playerStart, previousLevel);
	return game;
}

void RandomLevelGenerator::AddTerrain(Game& game) {
	const GameBoard& board = game.GetBoard();
	for (int y = 0; y < board.GetHeight(); ++y) {
		for (int x = 1; x < board.GetWidth(); ++x) {
			Position position(x, y);
			if (x % 2 == 1 && y % 2 == 1 && random_.NextInt(1, 4) == 1) {
				game.SetCell(position, Cell(CellType::Wall));
			} else if (random_.NextInt(1, 8) == 1) {
				game.SetCell(position, Cell(CellType::Slow));
			}
		}
	}
}

Position RandomLevelGenerator::ChooseFreePosition(const GameBoard& board, int firstColumn) {
	std::vector<Position> freePositions;
	for (int y = 0; y < board.GetHeight(); ++y) {
		for (int x = firstColumn; x < board.GetWidth(); ++x) {
			Position position(x, y);
			if (board.IsFree(position)) {
				freePositions.push_back(position);
			}
		}
	}
	if (freePositions.empty()) {
		throw std::logic_error("На поле нет свободных клеток для робота");
	}
	int index = random_.NextInt(0, static_cast<int>(freePositions.size()) - 1);
	return freePositions[index];
}
