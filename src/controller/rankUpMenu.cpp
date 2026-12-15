#include "rankUpMenu.h"

#include <iostream>

#include "../abilities/abilityFactory.h"

namespace {
const char EXIT_KEY = 'x';
}

RankUpMenu::RankUpMenu(const ConsoleInput& input):
	input_(input) {
}

std::vector<RankUpChoice> RankUpMenu::BuildOptions(const PlayerRobot& player) const {
	AbilityFactory factory;
	std::vector<RankUpChoice> options;
	for (AbilityType type : factory.GetAllTypes()) {
		if (!player.GetAbilities().Has(type)) {
			options.emplace_back(RankUpChoice::Kind::NewAbility, type);
		} else if (player.GetAbilities().GetByType(type).CanUpgrade()) {
			options.emplace_back(RankUpChoice::Kind::Upgrade, type);
		}
	}
	return options;
}

std::optional<RankUpChoice> RankUpMenu::Choose(const PlayerRobot& player, bool& hasOptions) const {
	std::vector<RankUpChoice> options = BuildOptions(player);
	hasOptions = !options.empty();
	if (!hasOptions) {
		return std::nullopt;
	}
	AbilityFactory factory;
	std::optional<RankUpChoice> chosen;
	bool isExitRequested = false;
	while (!chosen.has_value() && !isExitRequested) {
		std::cout << "\nНовый ранг: " << player.GetRank() << "! Выберите награду (x - выход):\n";
		for (std::size_t i = 0; i < options.size(); ++i) {
			AbilityType type = options[i].GetAbilityType();
			std::cout << "  " << (i + 1) << ". ";
			if (options[i].GetKind() == RankUpChoice::Kind::NewAbility) {
				std::cout << "Новая способность: " << factory.Create(type)->GetName();
			} else {
				std::cout << "Улучшение: " << player.GetAbilities().GetByType(type).GetUpgradeDescription();
			}
			std::cout << "\n";
		}
		std::cout << "> ";
		char key = input_.ReadKey();
		int index = key - '1';
		if (key == EXIT_KEY) {
			isExitRequested = true;
		} else if (index >= 0 && index < static_cast<int>(options.size())) {
			chosen = options[index];
		} else {
			std::cout << "Неверный выбор\n";
		}
	}
	return chosen;
}