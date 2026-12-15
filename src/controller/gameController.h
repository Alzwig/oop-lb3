#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "../input/consoleInput.h"
#include "../game/game.h"
#include "../input/keyParser.h"
#include "../render/consoleRender.h"
#include "abilityMenu.h"
#include "rankUpMenu.h"

#include <optional>
#include <string>
#include <vector>

class GameController {
	public:
		explicit GameController(Game& game);

		void Run();

	private:
		bool TryMovePlayer(char key);
		bool TryFinishGame();

		bool ChooseStartingAbility();
		bool IsAbilityKey(char key) const;
		bool TryUseAbility(char key);

		bool ResolveRankUps();

		bool TryUseItem();
		void PrintNotices();

		void AddMessage(const std::string& text);
		void PrintMessages();

		Game& game_;
		ConsoleRender render_;
		MoveKeyParser keyParser_;
		ConsoleInput input_;
		AbilityMenu abilityMenu_;
		RankUpMenu rankUpMenu_;
		std::vector<std::string> messages_;
};

#endif