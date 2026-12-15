#ifndef PLAYER_ROBOT_H
#define PLAYER_ROBOT_H

#include "robot.h"
#include "../utils/value.h"
#include "rankUpChoice.h"
#include "../items/inventory.h"

class PlayerRobot : public Robot {
	public:
		PlayerRobot();

		int GetRank() const;
		int GetExp() const;
		int GetMaxExp() const;

		void GainExperience(int amount);
		void RestoreProgress(int rank, int experience, int pendingRankUps);
		void OnEnemyDefeated(Robot& defeated) override;

		int GetPendingRankUps() const;
		void ApplyRankUpChoice(const RankUpChoice& choice);
		void DiscardRankUp();

		Inventory& GetInventory();
		const Inventory& GetInventory() const;
		bool TryReceiveItem(ItemType type) override;

	private:
		void RankUp();
		void IncreaseRankStats(int ranks);
		int GetExperienceLimit(int rank) const;

		Value exp_;
		int rank_;
		int pendingRankUps_;
		Inventory inventory_;
};

#endif
