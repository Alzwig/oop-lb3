#include "boardGenerator.h"
#include "../statuses/itemPickupStatus.h"

#include <algorithm>

BoardGenerator::BoardGenerator(RandomGenerator& random):
	random_(random) {
}

Cell BoardGenerator::BuildCell(CellType type) {
	Cell cell(type);
	std::vector<StatusType> availableTypes = {
		StatusType::Slow, StatusType::Overload, StatusType::Burn,
		StatusType::Shield, StatusType::ItemPickup
	};
	int count = random_.NextInt(1, 4) == 1 ? 2 : 1;
	for (int i = 0; i < count; ++i) {
		int index = random_.NextInt(0, static_cast<int>(availableTypes.size()) - 1);
		StatusType chosen = availableTypes[index];
		if (chosen == StatusType::ItemPickup) {
			cell.AddStatus(ItemPickupStatus(static_cast<ItemType>(random_.NextInt(0, 2))));
		} else {
			cell.AddStatus(*factory_.Create(chosen));
		}
		availableTypes.erase(availableTypes.begin() + index);
	}
	return cell;
}

void BoardGenerator::Fill(Game& game, const Position& playerStart, int statusCellCount) {
	const GameBoard& board = game.GetBoard();
	std::vector<Position> freePositions;
	for (int y = 0; y < board.GetHeight(); ++y) {
		for (int x = 0; x < board.GetWidth(); ++x) {
			Position position(x, y);
			if (position.GetStepDistanceTo(playerStart) != 0 && board.IsFree(position)) {
				freePositions.push_back(position);
			}
		}
	}

	int availableCount = static_cast<int>(freePositions.size());
	statusCellCount = std::min(availableCount, statusCellCount);
	for (int placedCount = 0; placedCount < statusCellCount; ++placedCount) {
		int index = random_.NextInt(0, static_cast<int>(freePositions.size()) - 1);
		Position position = freePositions[index];
		game.SetCell(position, BuildCell(board.GetCell(position).GetType()));
		freePositions[index] = freePositions.back();
		freePositions.pop_back();
	}
}
