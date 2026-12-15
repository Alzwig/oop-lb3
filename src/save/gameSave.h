#ifndef GAME_SAVE_H
#define GAME_SAVE_H

#include "../game/gameProgress.h"
#include "saveFormat.h"

#include <string>

class GameSave {
	public:
		explicit GameSave(const std::string& path);
		void Save(const GameProgress& progress) const;
		std::unique_ptr<GameProgress> Load() const;

	private:
		GameRules ReadRules(const SaveJson& data) const;
		std::string ReadFile() const;

		std::string path_;
};

#endif
