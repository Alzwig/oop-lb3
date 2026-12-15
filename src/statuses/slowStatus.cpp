#include "slowStatus.h"
#include "../robots/robot.h"

#include <stdexcept>

SlowStatus::SlowStatus(int turns):
	remainingTurns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("Длительность замедления должна быть больше нуля");
	}
}

int SlowStatus::GetRemainingTurns() const {
	return remainingTurns_;
}

StatusType SlowStatus::GetType() const {
	return StatusType::Slow;
}

std::string SlowStatus::GetDescription() const {
	return "Замедление(" + std::to_string(remainingTurns_) + ")";
}

std::unique_ptr<Status> SlowStatus::Clone() const {
	return std::make_unique<SlowStatus>(*this);
}

void SlowStatus::Merge(const Status& other) {
	if (other.GetType() != StatusType::Slow) {
		throw std::invalid_argument("Нельзя объединить статусы разных типов");
	}
	remainingTurns_ += static_cast<const SlowStatus&>(other).remainingTurns_;
}

bool SlowStatus::IsExpired() const {
	return remainingTurns_ <= 0;
}

void SlowStatus::OnTurnStart(Robot&) {
}

void SlowStatus::OnTurnEnd(Robot&) {
	if (remainingTurns_ > 0) {
		--remainingTurns_;
	}
}

int SlowStatus::ModifyIncomingDamage(int damage) {
	return damage;
}

bool SlowStatus::BlocksMovement() const {
	return !IsExpired();
}

bool SlowStatus::BlocksAbilities() const {
	return false;
}

void SlowStatus::OnAbilityAttempt() {
}

bool SlowStatus::ApplyTo(Robot& target) const {
	target.AddStatus(*this);
	return true;
}
