#ifndef ABILITY_FACTORY_H
#define ABILITY_FACTORY_H

#include <memory>
#include <vector>

#include "ability.h"
#include "abilityType.h"

class AbilityFactory {
	public:
		std::unique_ptr<Ability> Create(AbilityType type) const;
		std::vector<AbilityType> GetAllTypes() const;
};

#endif