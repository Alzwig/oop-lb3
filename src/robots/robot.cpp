#include "robot.h"

#include <stdexcept>

Robot::Robot(Team team, int maxHealth, int maxEnergy, int attackPower, int speed, int vision):
	team_(team),
	health_(maxHealth, maxHealth),
	energy_(maxEnergy, maxEnergy),
	attackPower_(attackPower),
	speed_(speed),
	remainingSpeed_(speed),
	vision_(vision),
    attackBonus_(0),
    attackBonusTurns_(0) {
	if (attackPower <= 0) {
		throw std::invalid_argument("Сила атаки должна быть больше нуля");
	}
	if (speed < 0) {
		throw std::invalid_argument("Скорость не может быть отрицательной");
	}
	if (vision < 0) {
		throw std::invalid_argument("Радиус обзора не может быть отрицательным");
	}
}

Team Robot::GetTeam() const {
	return team_;
}

int Robot::GetHealth() const {
	return health_.GetCurrent();
}

int Robot::GetMaxHealth() const {
	return health_.GetMax();
}

int Robot::GetEnergy() const {
	return energy_.GetCurrent();
}

int Robot::GetMaxEnergy() const {
	return energy_.GetMax();
}

int Robot::GetAttack() const {
	return attackPower_ + attackBonus_;
}

int Robot::GetAttackBonus() const {
	return attackBonus_;
}

int Robot::GetAttackBonusTurns() const {
	return attackBonusTurns_;
}

int Robot::GetSpeed() const {
	return speed_;
}

int Robot::GetVision() const {
	return vision_;
}

int Robot::GetRemainingSpeed() const {
	return remainingSpeed_;
}

bool Robot::IsAlive() const {
	return !health_.IsEmpty();
}

bool Robot::IsEnemy(const Robot& other) const {
	return (team_ == Team::Player && other.team_ == Team::Enemy) || (team_ == Team::Enemy && other.team_ == Team::Player);
}

void Robot::TakeDamage(int amount) {
	health_.Decrease(statuses_.ModifyIncomingDamage(amount));
}

int Robot::Heal(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Лечение не может быть отрицательным");
	}
	int missing = health_.GetMax() - health_.GetCurrent();
	health_.Increase(amount);
	return amount > missing ? amount - missing : 0;
}

void Robot::RestoreEnergy(int amount) {
	energy_.Increase(amount);
}

void Robot::Attack(Robot& target) {
	if (!IsEnemy(target)) {
		throw std::logic_error("Можно атаковать только врага");
	}
	target.TakeDamage(GetAttack());
}

void Robot::AddAttackBoost(int bonus, int turns) {
	if (bonus <= 0 || turns <= 0) {
		throw std::invalid_argument("Бонус и длительность должны быть больше нуля");
	}
	attackBonus_ = bonus;
	attackBonusTurns_ += turns;
}

bool Robot::TryReceiveItem(ItemType) {
	return false;
}

void Robot::SpendSpeed(int amount) {
	if (amount < 0 || amount > remainingSpeed_) {
		throw std::invalid_argument("Неверное значение скорости");
	}
	remainingSpeed_ -= amount;
}

void Robot::RestoreSpeed() {
	remainingSpeed_ = speed_;
}

void Robot::ResetForNextLevel(bool keepStatuses) {
	RestoreEnergy(GetMaxEnergy() - GetEnergy());
	RestoreSpeed();
	if (!keepStatuses) {
		statuses_.Clear();
	}
	attackBonus_ = 0;
	attackBonusTurns_ = 0;
}

void Robot::OnInteractedBy(Robot&) {
}

void Robot::OnEnemyDefeated(Robot&) {
}

void Robot::IncreaseMaxHealth(int amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Прирост должен быть больше нуля");
	}
	health_.SetMax(health_.GetMax() + amount);
	health_.Increase(health_.GetMax());
}

void Robot::IncreaseMaxEnergy(int amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Прирост должен быть больше нуля");
	}
	energy_.SetMax(energy_.GetMax() + amount);
	energy_.Increase(energy_.GetMax());
}

void Robot::IncreaseAttack(int amount) {
	if (amount <= 0) {
		throw std::invalid_argument("Прирост должен быть больше нуля");
	}
	attackPower_ += amount;
}

void Robot::AddStatus(const Status& status) {
	statuses_.Add(status);
}

const StatusSet& Robot::GetStatuses() const {
	return statuses_;
}

bool Robot::IsMovementBlocked() const {
	return statuses_.BlocksMovement();
}

bool Robot::TryPermitAbility() {
	if (statuses_.BlocksAbilities()) {
		statuses_.OnAbilityAttempt();
		return false;
	}
	return true;
}

void Robot::StartTurn() {
	statuses_.OnTurnStart(*this);
}

void Robot::EndTurn() {
	statuses_.OnTurnEnd(*this);
    if (attackBonusTurns_ > 0) {
		--attackBonusTurns_;
		if (attackBonusTurns_ == 0) {
			attackBonus_ = 0;
		}
	}
}

bool Robot::HasEnergy(int amount) const {
	return energy_.GetCurrent() >= amount;
}

void Robot::SpendEnergy(int amount) {
	if (amount < 0 || !HasEnergy(amount)) {
		throw std::invalid_argument("Недостаточно энергии");
	}
	energy_.Decrease(amount);
}

AbilitySet& Robot::GetAbilities() {
	return abilities_;
}

const AbilitySet& Robot::GetAbilities() const {
	return abilities_;
}
