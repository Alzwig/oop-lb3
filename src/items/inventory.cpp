#include "inventory.h"

#include <stdexcept>

Inventory::Inventory(std::size_t capacity):
	capacity_(capacity) {
	if (capacity == 0) {
		throw std::invalid_argument("Вместимость инвентаря должна быть больше нуля");
	}
}

bool Inventory::IsFull() const {
	return items_.size() >= capacity_;
}

std::size_t Inventory::GetCount() const {
	return items_.size();
}

std::size_t Inventory::GetCapacity() const {
	return capacity_;
}

const Item& Inventory::Get(std::size_t index) const {
	if (index >= items_.size()) {
		throw std::out_of_range("Нет предмета с таким номером");
	}
	return items_[index];
}

void Inventory::Add(const Item& item) {
	if (IsFull()) {
		throw std::logic_error("Инвентарь полон");
	}
	items_.push_back(item);
}

void Inventory::Use(std::size_t index, Robot& user) {
	if (index >= items_.size()) {
		throw std::out_of_range("Нет предмета с таким номером");
	}
	Item item = items_[index];
	items_.erase(items_.begin() + index);
	item.Use(user);
}