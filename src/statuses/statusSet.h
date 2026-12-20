#ifndef STATUS_SET_H
#define STATUS_SET_H

#include <memory>
#include <vector>

#include "status.h"

class StatusSet {
	public:
		void Add(const Status& status);
		void Clear();

		void OnTurnStart(Robot& owner);
		void OnTurnEnd(Robot& owner);
		int ModifyIncomingDamage(int damage);
		bool BlocksMovement() const;
		bool BlocksAbilities() const;
		void OnAbilityAttempt();

		const std::vector<std::unique_ptr<Status>>& GetAll() const;

	private:
		void RemoveExpired();

		std::vector<std::unique_ptr<Status>> statuses_;
};

#endif