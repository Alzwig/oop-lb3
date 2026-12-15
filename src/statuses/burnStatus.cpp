#include "burnStatus.h"
#include "../robots/robot.h"

#include <stdexcept>

namespace {
const int DAMAGE_PER_TURN = 5;
}

BurnStatus::BurnStatus(int turns):
	remainingTurns_(turns) {
	if (turns <= 0) {
		throw std::invalid_argument("Длительность горения должна быть больше нуля");
	}
}

int BurnStatus::GetRemainingTurns() const {
	return remainingTurns_;
}

StatusType BurnStatus::GetType() const {
	return StatusType::Burn;
}

std::string BurnStatus::GetDescription() const {
	return "Горение(" + std::to_string(remainingTurns_) + ")";
}

std::unique_ptr<Status> BurnStatus::Clone() const {
	return std::make_unique<BurnStatus>(*this);
}

void BurnStatus::Merge(const Status& other) {
	if (other.GetType() != StatusType::Burn) {
		throw std::invalid_argument("Нельзя объединить статусы разных типов");
	}
	remainingTurns_ += static_cast<const BurnStatus&>(other).remainingTurns_;
}

bool BurnStatus::IsExpired() const {
	return remainingTurns_ <= 0;
}

void BurnStatus::OnTurnStart(Robot& owner) {
	if (IsExpired()) {
		return;
	}
	--remainingTurns_;
	owner.TakeDamage(DAMAGE_PER_TURN);
}

void BurnStatus::OnTurnEnd(Robot&) {
}

int BurnStatus::ModifyIncomingDamage(int damage) {
	return damage;
}

bool BurnStatus::BlocksMovement() const {
	return false;
}

bool BurnStatus::BlocksAbilities() const {
	return false;
}

void BurnStatus::OnAbilityAttempt() {
}

bool BurnStatus::ApplyTo(Robot& target) const {
	target.AddStatus(*this);
	return true;
}
