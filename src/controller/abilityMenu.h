#ifndef ABILITY_MENU_H
#define ABILITY_MENU_H

#include <optional>

#include "../abilities/abilityType.h"
#include "consoleMenu.h"

class AbilityMenu {
	public:
		explicit AbilityMenu(const ConsoleMenu& menu);

		std::optional<AbilityType> ChooseStartingAbility() const;

	private:
		const ConsoleMenu& menu_;
};

#endif
