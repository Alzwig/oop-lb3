#include "abilityMenu.h"
#include "../abilities/abilityFactory.h"

#include <vector>

AbilityMenu::AbilityMenu(const ConsoleMenu& menu):
	menu_(menu) {
}

std::optional<AbilityType> AbilityMenu::ChooseStartingAbility() const {
	AbilityFactory factory;
	std::vector<AbilityType> types = factory.GetAllTypes();
	std::vector<std::string> options;
	for (AbilityType type : types) {
		auto ability = factory.Create(type);
		options.push_back(ability->GetName() + ", энергия: " + std::to_string(ability->GetEnergyCost()));
	}
	auto choice = menu_.Choose("Выберите начальную способность", options, "Вернуться в главное меню");
	if (!choice.has_value()) {
		return std::nullopt;
	}
	return types[*choice];
}
