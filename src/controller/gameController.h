#ifndef GAME_CONTROLLER_H
#define GAME_CONTROLLER_H

#include "../input/consoleInput.h"
#include "../game/game.h"
#include "../render/consoleRender.h"
#include "abilityMenu.h"
#include "consoleMenu.h"
#include "rankUpMenu.h"
#include "turnAction.h"

#include <string>
#include <vector>

class GameProgress;
class GameSave;

class GameController {
	public:
		GameController(const ConsoleInput& input, const GameSave& save, ConsoleRender& render);

		bool ChooseStartingAbility(Game& game);
		TurnAction ResolveRankUps(Game& game);
		TurnAction ReadAction(Game& game);
		void SaveProgress(const GameProgress& progress);
		std::unique_ptr<GameProgress> TryLoadProgress();
		void AddMessage(const std::string& text);
		void ShowRules(const GameRules& rules) const;
		void ShowLevel(int levelNumber) const;
		void ShowResult(const Game& game, bool victory);

	private:
		TurnAction TryMovePlayer(Game& game, int offsetX, int offsetY);
		void TryUseAbility(Game& game, std::size_t index);
		void TryUseItem(Game& game);
		void CollectNotices(Game& game);

		void PrintMessages();

		ConsoleRender& render_;
		const ConsoleInput& input_;
		const GameSave& save_;
		ConsoleMenu selectionMenu_;
		AbilityMenu abilityMenu_;
		RankUpMenu rankUpMenu_;
		std::vector<std::string> messages_;
};

#endif
