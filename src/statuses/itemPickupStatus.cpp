#include "itemPickupStatus.h"

#include <stdexcept>

#include "../items/item.h"
#include "../robots/robot.h"
#include "../robots/team.h"

ItemPickupStatus::ItemPickupStatus(ItemType itemType):
	itemType_(itemType) {
}

ItemType ItemPickupStatus::GetItemType() const {
	return itemType_;
}

StatusType ItemPickupStatus::GetType() const {
	return StatusType::ItemPickup;
}

std::string ItemPickupStatus::GetDescription() const {
	return "Предмет: " + Item(itemType_).GetName();
}

std::unique_ptr<Status> ItemPickupStatus::Clone() const {
	return std::make_unique<ItemPickupStatus>(*this);
}

void ItemPickupStatus::Merge(const Status&) {
	throw std::logic_error("Статус получения предмета не объединяется");
}

bool ItemPickupStatus::IsExpired() const {
	return false;
}

void ItemPickupStatus::OnTurnStart(Robot&) {
}

void ItemPickupStatus::OnTurnEnd(Robot&) {
}

int ItemPickupStatus::ModifyIncomingDamage(int damage) {
	return damage;
}

bool ItemPickupStatus::BlocksMovement() const {
	return false;
}

bool ItemPickupStatus::BlocksAbilities() const {
	return false;
}

void ItemPickupStatus::OnAbilityAttempt() {
}

bool ItemPickupStatus::ApplyTo(Robot& target) const {
	if (target.GetTeam() != Team::Player) {
		return false;
	}
	return target.TryReceiveItem(itemType_);
}