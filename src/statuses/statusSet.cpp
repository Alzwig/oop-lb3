#include "statusSet.h"

#include <algorithm>

void StatusSet::Add(const Status& status) {
	if (status.IsExpired()) {
		return;
	}
	for (auto& existing : statuses_) {
		if (existing->GetType() == status.GetType()) {
			existing->Merge(status);
			return;
		}
	}
	statuses_.push_back(status.Clone());
}

void StatusSet::Clear() {
	statuses_.clear();
}

void StatusSet::OnTurnStart(Robot& owner) {
	for (auto& status : statuses_) {
		status->OnTurnStart(owner);
	}
	RemoveExpired();
}

void StatusSet::OnTurnEnd(Robot& owner) {
	for (auto& status : statuses_) {
		status->OnTurnEnd(owner);
	}
	RemoveExpired();
}

int StatusSet::ModifyIncomingDamage(int damage) {
	for (auto& status : statuses_) {
		damage = status->ModifyIncomingDamage(damage);
	}
	return damage;
}

bool StatusSet::BlocksMovement() const {
	return std::any_of(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->BlocksMovement(); });
}

bool StatusSet::BlocksAbilities() const {
	return std::any_of(statuses_.begin(), statuses_.end(),
		[](const std::unique_ptr<Status>& status) { return status->BlocksAbilities(); });
}

void StatusSet::OnAbilityAttempt() {
	for (auto& status : statuses_) {
		if (status->BlocksAbilities()) {
			status->OnAbilityAttempt();
		}
	}
	RemoveExpired();
}

const std::vector<std::unique_ptr<Status>>& StatusSet::GetAll() const {
	return statuses_;
}

void StatusSet::RemoveExpired() {
	statuses_.erase(
		std::remove_if(statuses_.begin(), statuses_.end(),
			[](const std::unique_ptr<Status>& status) { return status->IsExpired(); }),
		statuses_.end());
}