#ifndef STATUS_H
#define STATUS_H

#include <memory>
#include <string>

#include "statusType.h"

class Robot;

class Status {
	public:
		virtual ~Status() = default;

		virtual StatusType GetType() const = 0;
		virtual std::string GetDescription() const = 0;
		virtual std::unique_ptr<Status> Clone() const = 0;
		virtual void Merge(const Status& other) = 0;
		virtual bool IsExpired() const = 0;

		virtual void OnTurnStart(Robot& owner) = 0;
		virtual void OnTurnEnd(Robot& owner) = 0;
		virtual int ModifyIncomingDamage(int damage) = 0;
		virtual bool BlocksMovement() const = 0;
		virtual bool BlocksAbilities() const = 0;
		virtual void OnAbilityAttempt() = 0;
        virtual bool ApplyTo(Robot& target) const = 0;
};

#endif