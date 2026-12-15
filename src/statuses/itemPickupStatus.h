#ifndef ITEM_PICKUP_STATUS_H
#define ITEM_PICKUP_STATUS_H

#include "status.h"
#include "../items/itemType.h"

class ItemPickupStatus : public Status {
	public:
		explicit ItemPickupStatus(ItemType itemType);

		ItemType GetItemType() const;

		StatusType GetType() const override;
		std::string GetDescription() const override;
		std::unique_ptr<Status> Clone() const override;
		void Merge(const Status& other) override;
		bool IsExpired() const override;

		void OnTurnStart(Robot& owner) override;
		void OnTurnEnd(Robot& owner) override;
		int ModifyIncomingDamage(int damage) override;
		bool BlocksMovement() const override;
		bool BlocksAbilities() const override;
		void OnAbilityAttempt() override;
		bool ApplyTo(Robot& target) const override;

	private:
		ItemType itemType_;
};

#endif