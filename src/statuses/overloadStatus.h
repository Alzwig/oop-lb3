#ifndef OVERLOAD_STATUS_H
#define OVERLOAD_STATUS_H

#include "status.h"

class OverloadStatus : public Status {
	public:
		OverloadStatus();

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
		bool isTriggered_;
};

#endif