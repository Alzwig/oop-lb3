#include "rankUpMenu.h"

#include "../abilities/abilityFactory.h"

RankUpMenu::RankUpMenu(const ConsoleMenu& menu):
	menu_(menu) {
}

std::vector<RankUpChoice> RankUpMenu::BuildOptions(const PlayerRobot& player, bool allowUpgrades) const {
	AbilityFactory factory;
	std::vector<RankUpChoice> options;
	for (AbilityType type : factory.GetAllTypes()) {
		if (!player.GetAbilities().Has(type)) {
			options.emplace_back(RankUpChoice::Kind::NewAbility, type);
		} else if (allowUpgrades && player.GetAbilities().GetByType(type).CanUpgrade()) {
			options.emplace_back(RankUpChoice::Kind::Upgrade, type);
		}
	}
	return options;
}

TurnAction RankUpMenu::Choose(const PlayerRobot& player, std::optional<RankUpChoice>& choice, bool allowUpgrades) const {
	std::vector<RankUpChoice> options = BuildOptions(player, allowUpgrades);
	if (options.empty()) {
		return TurnAction::Continue;
	}
	AbilityFactory factory;
	std::vector<std::string> descriptions;
	for (const RankUpChoice& option : options) {
		AbilityType type = option.GetAbilityType();
		if (option.GetKind() == RankUpChoice::Kind::NewAbility) {
			descriptions.push_back("Новая способность: " + factory.Create(type)->GetName());
		} else {
			descriptions.push_back("Улучшение: " + player.GetAbilities().GetByType(type).GetUpgradeDescription());
		}
	}
	Command command = menu_.ReadChoice("Новый ранг: " + std::to_string(player.GetRank()) + "! Выберите награду",
		descriptions, "Вернуться в главное меню", true);
	switch (command) {
		case Command::Exit: return TurnAction::ExitToMenu;
		case Command::Save: return TurnAction::Save;
		case Command::Load: return TurnAction::Load;
		default:
			choice = options.at(menu_.GetSlotIndex(command).value());
			return TurnAction::Continue;
	}
}
