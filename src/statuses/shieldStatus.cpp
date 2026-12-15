#include "shieldStatus.h"
#include "../robots/robot.h"

#include <algorithm>
#include <stdexcept>

ShieldStatus::ShieldStatus(int amount):
	remainingAmount_(amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Размер щита должен быть больше нуля");
	}
}

int ShieldStatus::GetRemainingAmount() const {
	return remainingAmount_;
}

StatusType ShieldStatus::GetType() const {
	return StatusType::Shield;
}

std::string ShieldStatus::GetDescription() const {
	return "Щит(" + std::to_string(remainingAmount_) + ")";
}

std::unique_ptr<Status> ShieldStatus::Clone() const {
	return std::make_unique<ShieldStatus>(*this);
}

void ShieldStatus::Merge(const Status& other) {
	if (other.GetType() != StatusType::Shield) {
		throw std::invalid_argument("Нельзя объединить статусы разных типов");
	}
	remainingAmount_ += static_cast<const ShieldStatus&>(other).remainingAmount_;
}

bool ShieldStatus::IsExpired() const {
	return remainingAmount_ <= 0;
}

void ShieldStatus::OnTurnStart(Robot&) {
}

void ShieldStatus::OnTurnEnd(Robot&) {
}

int ShieldStatus::ModifyIncomingDamage(int damage) {
	if (damage < 0) {
		throw std::invalid_argument("Урон не может быть отрицательным");
	}
	int absorbed = std::min(remainingAmount_, damage);
	remainingAmount_ -= absorbed;
	return damage - absorbed;
}

bool ShieldStatus::BlocksMovement() const {
	return false;
}

bool ShieldStatus::BlocksAbilities() const {
	return false;
}

void ShieldStatus::OnAbilityAttempt() {
}

bool ShieldStatus::ApplyTo(Robot& target) const {
	target.AddStatus(*this);
	return true;
}
