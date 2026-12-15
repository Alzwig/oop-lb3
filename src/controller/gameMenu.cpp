#include "gameMenu.h"
#include "consoleMenu.h"
#include "../game/gameSession.h"
#include "../levels/fixedLevelSource.h"
#include "../levels/randomLevelGenerator.h"
#include "../render/fileRenderPalette.h"
#include "../render/styledConsoleRender.h"

#include <exception>
#include <filesystem>
#include <optional>
#include <utility>

GameMenu::GameMenu():
	bindings_(std::filesystem::exists("controls.txt") ? "controls.txt" : "src/controls.txt"),
	input_(bindings_),
	save_("save.json") {
}

void GameMenu::Run() {
	ConsoleRender render;
	ConsoleMenu menu(input_, render);
	if (!bindings_.GetWarning().empty()) {
		render.ShowMessage(bindings_.GetWarning());
	}
	while (true) {
		auto mode = menu.Choose("Главное меню", {
			"Фиксированные уровни",
			"Случайные уровни",
			"Бесконечный режим",
			"Загрузить сохранение"
		}, "Выйти");
		if (!mode.has_value()) {
			return;
		}
		try {
			StartGame(*mode, menu);
		} catch (const std::exception& error) {
			render.ShowMessage(std::string("Ошибка игры: ") + error.what());
		}
	}
}

void GameMenu::StartGame(std::size_t mode, const ConsoleMenu& menu) {
	std::unique_ptr<GameProgress> progress;
	if (mode == 0) {
		const char* path = std::filesystem::exists("levels.txt") ? "levels.txt" : "src/levels.txt";
		progress = std::make_unique<GameProgress>(std::string(path));
	} else if (mode == 1) {
		progress = std::make_unique<GameProgress>(GameMode::Random);
	} else if (mode == 2) {
		progress = std::make_unique<GameProgress>(GameMode::Endless);
	} else {
		progress = save_.Load();
	}

	if (progress->GetGame() == nullptr) {
		auto difficulty = menu.Choose("Выберите сложность", {
			"Лёгкая (без модификаторов)",
			"Обычная (один модификатор)",
			"Сложная (два модификатора)"
		}, "Вернуться в главное меню");
		if (!difficulty.has_value()) {
			return;
		}
		progress->SetRules(GameRules(static_cast<Difficulty>(*difficulty), progress->GetRandom()));
	}

	auto style = menu.Choose("Выберите визуализацию", {
		"Стандартная", "Из файла appearance.json"
	}, "Вернуться в главное меню");
	if (!style.has_value()) {
		return;
	}
	StyledConsoleRender<RenderPalette> standard;
	if (*style == 1) {
		const char* path = std::filesystem::exists("appearance.json") ? "appearance.json" : "src/appearance.json";
		std::optional<FileRenderPalette> palette;
		try {
			palette.emplace(path);
		} catch (const std::exception& error) {
			standard.ShowMessage(std::string("Включено стандартное отображение. ") + error.what());
		}
		if (palette.has_value()) {
			StyledConsoleRender<FileRenderPalette> configured(*palette);
			Play(std::move(progress), configured);
			return;
		}
	}
	Play(std::move(progress), standard);
}

void GameMenu::Play(std::unique_ptr<GameProgress> progress, ConsoleRender& render) {
	GameController controller(input_, save_, render);
	if (progress->GetGame() != nullptr) {
		controller.AddMessage("Игра загружена");
	}
	while (progress != nullptr) {
		progress = RunSession(*progress, controller);
	}
}

std::unique_ptr<GameProgress> GameMenu::RunSession(GameProgress& progress, GameController& controller) {
	if (progress.GetMode() == GameMode::Fixed) {
		GameSession<FixedLevelSource> session(progress.GetFixedLevels());
		return session.Run(progress, controller);
	}
	RandomLevelGenerator levels(progress.GetRandom());
	if (progress.GetMode() == GameMode::Random) {
		GameSession<RandomLevelGenerator, RANDOM_LEVEL_COUNT> session(levels);
		return session.Run(progress, controller);
	}
	GameSession<RandomLevelGenerator> session(levels);
	return session.Run(progress, controller);
}
