#ifndef GAME_MENU_H
#define GAME_MENU_H

#include "../input/consoleInput.h"
#include "../save/gameSave.h"

#include <cstddef>

class GameController;
class ConsoleMenu;
class ConsoleRender;

class GameMenu {
	public:
		GameMenu();
		void Run();

	private:
		void StartGame(std::size_t mode, const ConsoleMenu& menu);
		void Play(std::unique_ptr<GameProgress> progress, ConsoleRender& render);
		std::unique_ptr<GameProgress> RunSession(GameProgress& progress, GameController& controller);

		KeyBindings bindings_;
		ConsoleInput input_;
		GameSave save_;
};

#endif
