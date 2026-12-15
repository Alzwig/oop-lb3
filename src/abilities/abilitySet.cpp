#include "abilitySet.h"

#include <stdexcept>

void AbilitySet::Add(std::unique_ptr<Ability> ability) {
	if (ability == nullptr) {
		throw std::invalid_argument("Способность не задана");
	}
	if (Has(ability->GetType())) {
		throw std::logic_error("Такая способность уже есть");
	}
	abilities_.push_back(std::move(ability));
}

bool AbilitySet::Has(AbilityType type) const {
	for (const auto& ability : abilities_) {
		if (ability->GetType() == type) {
			return true;
		}
	}
	return false;
}

std::size_t AbilitySet::GetCount() const {
	return abilities_.size();
}

Ability& AbilitySet::Get(std::size_t index) {
	if (index >= abilities_.size()) {
		throw std::out_of_range("Нет способности с таким номером");
	}
	return *abilities_[index];
}

const Ability& AbilitySet::Get(std::size_t index) const {
	if (index >= abilities_.size()) {
		throw std::out_of_range("Нет способности с таким номером");
	}
	return *abilities_[index];
}

Ability& AbilitySet::GetByType(AbilityType type) {
	for (auto& ability : abilities_) {
		if (ability->GetType() == type) {
			return *ability;
		}
	}
	throw std::out_of_range("Такой способности нет");
}

const Ability& AbilitySet::GetByType(AbilityType type) const {
	for (const auto& ability : abilities_) {
		if (ability->GetType() == type) {
			return *ability;
		}
	}
	throw std::out_of_range("Такой способности нет");
}