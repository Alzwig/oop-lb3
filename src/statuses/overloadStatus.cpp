#include "overloadStatus.h"
#include "../robots/robot.h"

#include <stdexcept>

OverloadStatus::OverloadStatus():
	isTriggered_(false) {
}

StatusType OverloadStatus::GetType() const {
	return StatusType::Overload;
}

std::string OverloadStatus::GetDescription() const {
	return "Перегрузка";
}

std::unique_ptr<Status> OverloadStatus::Clone() const {
	return std::make_unique<OverloadStatus>(*this);
}

void OverloadStatus::Merge(const Status& other) {
	if (other.GetType() != StatusType::Overload) {
		throw std::invalid_argument("Нельзя объединить статусы разных типов");
	}
}

bool OverloadStatus::IsExpired() const {
	return isTriggered_;
}

void OverloadStatus::OnTurnStart(Robot&) {
}

void OverloadStatus::OnTurnEnd(Robot&) {
}

int OverloadStatus::ModifyIncomingDamage(int damage) {
	return damage;
}

bool OverloadStatus::BlocksMovement() const {
	return false;
}

bool OverloadStatus::BlocksAbilities() const {
	return !isTriggered_;
}

void OverloadStatus::OnAbilityAttempt() {
	isTriggered_ = true;
}

bool OverloadStatus::ApplyTo(Robot& target) const {
	target.AddStatus(*this);
	return true;
}