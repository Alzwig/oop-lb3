#include "boardGenerator.h"
#include "../statuses/itemPickupStatus.h"

namespace {
const int NO_STATUS_CHANCE = 60;
const int ONE_STATUS_CHANCE = 30;
const int PERCENT_MAX = 100;
}

BoardGenerator::BoardGenerator(RandomGenerator& random):
	random_(random) {
}

int BoardGenerator::ChooseStatusCount() {
	int roll = random_.NextInt(1, PERCENT_MAX);
	if (roll <= NO_STATUS_CHANCE) {
		return 0;
	}
	if (roll <= NO_STATUS_CHANCE + ONE_STATUS_CHANCE) {
		return 1;
	}
	return 2;
}

Cell BoardGenerator::BuildCell(CellType type) {
	Cell cell(type);
	std::vector<StatusType> availableTypes = {
		StatusType::Slow, StatusType::Overload, StatusType::Burn,
		StatusType::Shield, StatusType::ItemPickup
	};
	int count = ChooseStatusCount();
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

void BoardGenerator::Fill(Game& game) {
	const GameBoard& board = game.GetBoard();
	for (int y = 0; y < board.GetHeight(); ++y) {
		for (int x = 0; x < board.GetWidth(); ++x) {
			Position position(x, y);
			CellType type = board.GetCell(position).GetType();
			if (type == CellType::Wall || board.GetRobot(position) != nullptr) {
				continue;
			}
			game.SetCell(position, BuildCell(type));
		}
	}
}