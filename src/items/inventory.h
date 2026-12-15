#ifndef INVENTORY_H
#define INVENTORY_H

#include <cstddef>
#include <vector>

#include "item.h"

class Inventory {
	public:
		explicit Inventory(std::size_t capacity);

		bool IsFull() const;
		std::size_t GetCount() const;
		std::size_t GetCapacity() const;
		const Item& Get(std::size_t index) const;

		void Add(const Item& item);
		void Use(std::size_t index, Robot& user);

	private:
		std::size_t capacity_;
		std::vector<Item> items_;
};

#endif