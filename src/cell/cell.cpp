#include "cell.h"
#include "../robots/robot.h"

#include <stdexcept>

namespace {
const std::size_t MAX_STATUS_COUNT = 2;
}

Cell::Cell(CellType type):
    type_(type) {
}

CellType Cell::GetType() const {
    return type_;
}

bool Cell::IsPassable() const {
    return type_ != CellType::Wall;
}

int Cell::GetMovementCost() const {
    if (type_ == CellType::Wall) {
        throw std::logic_error("Стена");
    }
    if (type_ == CellType::Slow) {
        return 2;
    } else {
        return 1;
    }
}

void Cell::AddStatus(const Status& status) {
	if (type_ == CellType::Wall) {
		throw std::logic_error("Стена не может накладывать статусы");
	}
	if (statuses_.size() >= MAX_STATUS_COUNT) {
		throw std::logic_error("На клетке не может быть больше двух статусов");
	}
	statuses_.push_back(status.Clone());
}

bool Cell::HasStatuses() const {
	return !statuses_.empty();
}

std::size_t Cell::GetStatusCount() const {
	return statuses_.size();
}

const std::vector<std::shared_ptr<const Status>>& Cell::GetStatuses() const {
	return statuses_;
}

std::vector<std::size_t> Cell::ApplyStatusesTo(Robot& robot) const {
	std::vector<std::size_t> applied;
	for (std::size_t i = 0; i < statuses_.size(); ++i) {
		if (statuses_[i]->ApplyTo(robot)) {
			applied.push_back(i);
		}
	}
	return applied;
}

void Cell::RemoveStatusAt(std::size_t index) {
	if (index >= statuses_.size()) {
		throw std::out_of_range("Нет статуса с таким номером");
	}
	statuses_.erase(statuses_.begin() + index);
}
