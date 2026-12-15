#include "statusFactory.h"

#include <stdexcept>

#include "burnStatus.h"
#include "overloadStatus.h"
#include "shieldStatus.h"
#include "slowStatus.h"

namespace {
const int CELL_SLOW_TURNS = 1;
const int CELL_BURN_TURNS = 2;
const int CELL_SHIELD_AMOUNT = 10;
}

std::unique_ptr<Status> StatusFactory::Create(StatusType type) const {
	switch (type) {
		case StatusType::Slow:
			return std::make_unique<SlowStatus>(CELL_SLOW_TURNS);
		case StatusType::Overload:
			return std::make_unique<OverloadStatus>();
		case StatusType::Burn:
			return std::make_unique<BurnStatus>(CELL_BURN_TURNS);
		case StatusType::Shield:
			return std::make_unique<ShieldStatus>(CELL_SHIELD_AMOUNT);
        case StatusType::ItemPickup:
	        throw std::invalid_argument("Статус предмета создаётся отдельно");
	}
	throw std::invalid_argument("Неизвестный тип статуса");
}