#ifndef RANK_UP_MENU_H
#define RANK_UP_MENU_H

#include <optional>
#include <vector>

#include "consoleMenu.h"
#include "turnAction.h"
#include "../robots/playerRobot.h"
#include "../robots/rankUpChoice.h"

class RankUpMenu {
	public:
		explicit RankUpMenu(const ConsoleMenu& menu);

		TurnAction Choose(const PlayerRobot& player, std::optional<RankUpChoice>& choice, bool allowUpgrades) const;

	private:
		std::vector<RankUpChoice> BuildOptions(const PlayerRobot& player, bool allowUpgrades) const;

		const ConsoleMenu& menu_;
};

#endif
