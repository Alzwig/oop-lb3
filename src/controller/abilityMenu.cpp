#include "abilityMenu.h"

#include <iostream>
#include <vector>

#include "../abilities/abilityFactory.h"

namespace {
const char EXIT_KEY = 'x';
}

AbilityMenu::AbilityMenu(const ConsoleInput& input):
	input_(input) {
}

std::optional<AbilityType> AbilityMenu::ChooseStartingAbility() const {
	AbilityFactory factory;
	std::vector<AbilityType> types = factory.GetAllTypes();
	std::optional<AbilityType> chosen;
	bool isExitRequested = false;
	while (!chosen.has_value() && !isExitRequested) {
		std::cout << "Выберите начальную способность (x - выход):\n";
		for (std::size_t i = 0; i < types.size(); ++i) {
			auto ability = factory.Create(types[i]);
			std::cout << "  " << (i + 1) << ". " << ability->GetName()
					  << ", энергия: " << ability->GetEnergyCost() << "\n";
		}
		std::cout << "> ";
		char key = input_.ReadKey();
		int index = key - '1';
		if (key == EXIT_KEY) {
			isExitRequested = true;
		} else if (index >= 0 && index < static_cast<int>(types.size())) {
			chosen = types[index];
		} else {
			std::cout << "Неверный выбор\n";
		}
	}
	return chosen;
}