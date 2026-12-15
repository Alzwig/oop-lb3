#include "playerRobot.h"
#include "../abilities/abilityFactory.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <cstddef>

namespace {
const int MAX_HEALTH = 100;
const int MAX_ENERGY = 50;
const int ATTACK_POWER = 15;
const int SPEED = 4;
const int VISION = 3;
const int START_MAX_EXP = 100;
const int EXP_FOR_KILL = 100;
const int HEALTH_PER_RANK = 10;
const int ENERGY_PER_RANK = 10;
const int ATTACK_PER_RANK = 2;
const int INVENTORY_CAPACITY = 3;
const int MAX_RANK = (std::numeric_limits<int>::max() - MAX_HEALTH) / HEALTH_PER_RANK + 1;
}

PlayerRobot::PlayerRobot():
	Robot(Team::Player, MAX_HEALTH, MAX_ENERGY, ATTACK_POWER, SPEED, VISION),
	exp_(START_MAX_EXP, 0),
	rank_(1),
	pendingRankUps_(0),
	inventory_(INVENTORY_CAPACITY) {
}

int PlayerRobot::GetRank() const {
	return rank_;
}

int PlayerRobot::GetExp() const {
	return exp_.GetCurrent();
}

int PlayerRobot::GetMaxExp() const {
	return exp_.GetMax();
}

void PlayerRobot::GainExperience(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Опыт не может быть отрицательным");
	}
	long long total = static_cast<long long>(exp_.GetCurrent()) + amount;
	while (total >= exp_.GetMax() && rank_ < MAX_RANK) {
		total -= exp_.GetMax();
		RankUp();
	}
	exp_ = Value(exp_.GetMax(), static_cast<int>(std::min(total, static_cast<long long>(exp_.GetMax() - 1))));
}

void PlayerRobot::OnEnemyDefeated(Robot&) {
	GainExperience(EXP_FOR_KILL);
}

void PlayerRobot::RankUp() {
	++rank_;
	++pendingRankUps_;
	IncreaseRankStats(1);
	exp_ = Value(GetExperienceLimit(rank_), 0);
}

void PlayerRobot::RestoreProgress(int rank, int experience, int pendingRankUps) {
	if (rank_ != 1 || rank < 1 || rank > MAX_RANK || pendingRankUps < 0 || pendingRankUps >= rank) {
		throw std::invalid_argument("Некорректный ранг игрока");
	}
	int experienceLimit = GetExperienceLimit(rank);
	if (experience < 0 || experience >= experienceLimit) {
		throw std::invalid_argument("Некорректный опыт игрока");
	}
	if (rank > 1) {
		IncreaseRankStats(rank - 1);
	}
	rank_ = rank;
	pendingRankUps_ = pendingRankUps;
	exp_ = Value(experienceLimit, experience);
}

void PlayerRobot::IncreaseRankStats(int ranks) {
	IncreaseMaxHealth(HEALTH_PER_RANK * ranks);
	IncreaseMaxEnergy(ENERGY_PER_RANK * ranks);
	IncreaseAttack(ATTACK_PER_RANK * ranks);
}

int PlayerRobot::GetExperienceLimit(int rank) const {
	const int maxExperience = std::numeric_limits<int>::max();
	int limit = START_MAX_EXP;
	for (int currentRank = 1; currentRank < rank; ++currentRank) {
		if (limit > maxExperience / 2) {
			return maxExperience;
		}
		limit *= 2;
	}
	return limit;
}

int PlayerRobot::GetPendingRankUps() const {
	return pendingRankUps_;
}

void PlayerRobot::ApplyRankUpChoice(const RankUpChoice& choice) {
	if (pendingRankUps_ <= 0) {
		throw std::logic_error("Нет неразобранных повышений ранга");
	}
	AbilitySet& abilities = GetAbilities();
	if (choice.GetKind() == RankUpChoice::Kind::NewAbility) {
		AbilityFactory factory;
		abilities.Add(factory.Create(choice.GetAbilityType()));
	} else {
		Ability& ability = abilities.GetByType(choice.GetAbilityType());
		if (!ability.CanUpgrade()) {
			throw std::logic_error("Способность нельзя улучшить");
		}
		ability.Upgrade();
	}
	--pendingRankUps_;
}

void PlayerRobot::DiscardRankUp() {
	if (pendingRankUps_ <= 0) {
		throw std::logic_error("Нет неразобранных повышений ранга");
	}
	--pendingRankUps_;
}

Inventory& PlayerRobot::GetInventory() {
	return inventory_;
}

const Inventory& PlayerRobot::GetInventory() const {
	return inventory_;
}

bool PlayerRobot::TryReceiveItem(ItemType type) {
	if (inventory_.IsFull()) {
		return false;
	}
	inventory_.Add(Item(type));
	return true;
}
