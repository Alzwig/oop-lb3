#ifndef ITEM_H
#define ITEM_H

#include <string>

#include "itemType.h"

class Robot;

class Item {
	public:
		explicit Item(ItemType type);

		ItemType GetType() const;
		std::string GetName() const;
		void Use(Robot& user) const;

	private:
		ItemType type_;
};

#endif