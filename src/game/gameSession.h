#ifndef GAME_SESSION_H
#define GAME_SESSION_H

#include "gameProgress.h"
#include "../controller/gameController.h"

#include <utility>

// Ноль означает, что число уровней определяет источник: файл или генератор.
template <typename LevelSource, int LevelCount = 0>
class GameSession {
	public:
		explicit GameSession(LevelSource& levelSource):
			levelSource_(levelSource) {
			static_assert(LevelCount >= 0, "Количество уровней не может быть отрицательным");
		}

		std::unique_ptr<GameProgress> Run(GameProgress& progress, GameController& controller) {
			if (progress.GetGame() == nullptr) {
				progress.SetLevel(1, levelSource_.Create(1, nullptr, progress.GetRules()));
				if (!controller.ChooseStartingAbility(*progress.GetGame())) {
					return nullptr;
				}
				progress.GetGame()->StartPlayerTurn();
			}
			controller.ShowRules(progress.GetRules());
			controller.ShowLevel(progress.GetLevelNumber());

			while (true) {
				Game& game = *progress.GetGame();
				if (game.IsDefeat()) {
					controller.ShowResult(game, false);
					return nullptr;
				}
				TurnAction action = controller.ResolveRankUps(game);
				if (action == TurnAction::Continue && game.IsVictory()) {
					int levelNumber = progress.GetLevelNumber();
					if (levelNumber == LevelCount) {
						controller.ShowResult(game, true);
						return nullptr;
					}
					auto nextLevel = levelSource_.Create(levelNumber + 1, &game, progress.GetRules());
					if (nextLevel == nullptr) {
						controller.ShowResult(game, true);
						return nullptr;
					}
					progress.SetLevel(levelNumber + 1, std::move(nextLevel));
					progress.GetGame()->StartPlayerTurn();
					controller.ShowLevel(progress.GetLevelNumber());
					continue;
				}

				if (action == TurnAction::Continue) {
					action = controller.ReadAction(game);
				}
				switch (action) {
					case TurnAction::ExitToMenu:
						return nullptr;
					case TurnAction::EndTurn:
						if (!game.IsVictory()) {
							game.EndPlayerTurn();
						}
						break;
					case TurnAction::Save:
						controller.SaveProgress(progress);
						break;
					case TurnAction::Load: {
						auto loaded = controller.TryLoadProgress();
						if (loaded != nullptr) {
							return loaded;
						}
						break;
					}
					case TurnAction::Continue:
						break;
				}
			}
		}

	private:
		LevelSource& levelSource_;
};

#endif
