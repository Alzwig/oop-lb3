#ifndef LEVEL_SAVE_H
#define LEVEL_SAVE_H

#include "saveReader.h"
#include "../game/game.h"

class LevelSave {
	public:
		SaveJson Write(const Game& game) const;
		std::unique_ptr<Game> Read(const SaveJson& level, RandomGenerator& random, const GameRules& rules) const;

	private:
		SaveJson WriteBoard(const Game& game) const;
		void ReadBoard(const SaveReader& board, Game& game) const;
		SaveJson WriteRobot(const Robot& robot, const Position& position) const;
		void ReadRobot(const SaveJson& data, Game& game) const;
		Robot& PlaceRobot(const SaveReader& reader, const Position& position, Game& game) const;
		void WritePlayer(SaveJson& data, const PlayerRobot& player) const;
		void ReadPlayer(const SaveReader& reader, PlayerRobot& player, const GameRules& rules) const;
		void ReadRobotState(const SaveReader& reader, Robot& robot) const;
		SaveJson WriteStatus(const Status& status) const;
		std::unique_ptr<Status> ReadStatus(const SaveJson& data, bool onCell) const;
};

#endif
