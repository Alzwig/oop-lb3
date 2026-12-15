#ifndef ABILITY_MENU_H
#define ABILITY_MENU_H

#include <optional>

#include "../abilities/abilityType.h"
#include "../input/consoleInput.h"

class AbilityMenu {
	public:
		explicit AbilityMenu(const ConsoleInput& input);

		std::optional<AbilityType> ChooseStartingAbility() const;

	private:
		const ConsoleInput& input_;
};

#endif