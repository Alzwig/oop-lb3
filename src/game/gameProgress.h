#ifndef GAME_PROGRESS_H
#define GAME_PROGRESS_H

#include "gameMode.h"
#include "../levels/fixedLevelSource.h"

#include <optional>

class GameProgress {
	public:
		explicit GameProgress(GameMode mode);
		explicit GameProgress(const std::string& fixedLevelPath);
		explicit GameProgress(const std::vector<std::vector<std::string>>& layouts);
		GameProgress(const GameProgress&) = delete;
		GameProgress& operator=(const GameProgress&) = delete;

		GameMode GetMode() const;
		int GetLevelNumber() const;
		const GameRules& GetRules() const;
		void SetRules(const GameRules& rules);
		Game* GetGame();
		const Game* GetGame() const;
		RandomGenerator& GetRandom();
		const RandomGenerator& GetRandom() const;
		FixedLevelSource& GetFixedLevels();
		const FixedLevelSource& GetFixedLevels() const;
		void SetLevel(int number, std::unique_ptr<Game> game);

	private:
		GameMode mode_;
		int levelNumber_ = 1;
		RandomGenerator random_;
		GameRules rules_;
		std::optional<FixedLevelSource> fixedLevels_;
		std::unique_ptr<Game> game_;
};

#endif
