#ifndef RANK_UP_MENU_H
#define RANK_UP_MENU_H

#include <optional>
#include <vector>

#include "../input/consoleInput.h"
#include "../robots/playerRobot.h"
#include "../robots/rankUpChoice.h"

class RankUpMenu {
	public:
		explicit RankUpMenu(const ConsoleInput& input);

		std::optional<RankUpChoice> Choose(const PlayerRobot& player, bool& hasOptions) const;

	private:
		std::vector<RankUpChoice> BuildOptions(const PlayerRobot& player) const;

		const ConsoleInput& input_;
};

#endif