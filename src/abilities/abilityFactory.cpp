#include "abilityFactory.h"

#include <stdexcept>

#include "areaStrikeAbility.h"
#include "healAbility.h"
#include "rangedStrikeAbility.h"
#include "teleportAbility.h"

std::unique_ptr<Ability> AbilityFactory::Create(AbilityType type) const {
	switch (type) {
		case AbilityType::AreaStrike:
			return std::make_unique<AreaStrikeAbility>();
		case AbilityType::RangedStrike:
			return std::make_unique<RangedStrikeAbility>();
		case AbilityType::Heal:
			return std::make_unique<HealAbility>();
		case AbilityType::Teleport:
			return std::make_unique<TeleportAbility>();
	}
	throw std::invalid_argument("Неизвестный тип способности");
}

std::vector<AbilityType> AbilityFactory::GetAllTypes() const {
	return {
		AbilityType::AreaStrike,
		AbilityType::RangedStrike,
		AbilityType::Heal,
		AbilityType::Teleport
	};
}