#ifndef GAME_H
#define GAME_H

#include "gameRules.h"
#include "../robots/allyRobot.h"
#include "../robots/enemyRobot.h"
#include "../robots/playerRobot.h"
#include "../position/position.h"
#include "../board/gameBoard.h"
#include "../visibility/visibilityMap.h"
#include "../utils/randomGenerator.h"

#include <vector>
#include <memory>
#include <optional>
#include <cstddef>
#include <string>

class Game {
	public:
		Game(int width, int height, RandomGenerator& random, const GameRules& rules = GameRules{});

		PlayerRobot& AddPlayer(const Position& position, Game* previousLevel = nullptr);
		EnemyRobot& AddEnemy(const Position& position, int rank, AbilityType ability);
		AllyRobot& AddAlly(const Position& position);

		void MoveRobot(Robot& robot, const Position& target);
		void Interact(Robot& robot, Robot& target);

		Team GetCurrentTeam() const;
		const GameBoard& GetBoard() const;
		const VisibilityMap& GetVisibility() const;
		const std::vector<std::unique_ptr<Robot>>& GetRobots() const;
		PlayerRobot& GetPlayer();
		const PlayerRobot& GetPlayer() const;

		void StartPlayerTurn();
		void EndPlayerTurn();
		const GameRules& GetRules() const;
		bool IsPlayerAbilityUsed() const;
		void RestorePlayerAbilityUsed(bool used);
		void ApplyRankUpChoice(const RankUpChoice& choice);
		bool IsVictory() const;
		bool IsDefeat() const;

		void SetCell(const Position& position, const Cell& cell);
		void RememberCell(const Position& position);

		bool UseAbility(Robot& user, std::size_t index, const std::optional<Position>& target);
		void DealDamage(Robot& attacker, Robot& target, int damage);
		void TeleportRobot(Robot& robot, const Position& target);
		std::vector<std::string> TakeNotices();

	private:
		void PlaceRobot(std::unique_ptr<Robot> robot, const Position& position);
		std::unique_ptr<Robot> TakePlayer();
		void UpdateVisibility();
		void RemoveIfDead(Robot& robot);
		void RunEnemyTurn();
		bool TryEnemyStep(Robot& enemy, int x, int y);
		void EndRound();
		void StartTeamTurn(Team team);
		void EndTeamTurn(Team team);

		void UseEnemyAbilities(Robot& enemy);
		void UseEnemyHeal(Robot& enemy, std::size_t index);
		void UseEnemyTeleport(Robot& enemy, std::size_t index);
		void ActivateCell(Robot& robot, const Position& position);

		GameBoard board_;
		VisibilityMap visibility_;
		RandomGenerator& random_;
		GameRules rules_;
		bool playerAbilityUsed_ = false;
		std::vector<std::unique_ptr<Robot>> robots_;
		std::vector<std::string> notices_;
		Team currentTeam_;
		PlayerRobot* player_;
};

#endif
