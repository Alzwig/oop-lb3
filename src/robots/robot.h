#ifndef ROBOT_H
#define ROBOT_H

#include "../utils/value.h"
#include "../statuses/statusSet.h"
#include "team.h"
#include "../abilities/abilitySet.h"
#include "../items/itemType.h"

class Robot {
    public:
        Robot(const Robot&) = delete;
		Robot& operator=(const Robot&) = delete;
		virtual ~Robot() = default;

        Team GetTeam() const;
		int GetHealth() const;
		int GetMaxHealth() const;
		int GetEnergy() const;
		int GetMaxEnergy() const;
		int GetAttack() const;
		int GetAttackBonus() const;
		int GetAttackBonusTurns() const;
		int GetSpeed() const;
		int GetVision() const;
		int GetRemainingSpeed() const;
		bool IsAlive() const;
		bool IsEnemy(const Robot& other) const;

        void TakeDamage(int amount);
		int Heal(int amount);
		void RestoreEnergy(int amount);
		void Attack(Robot& target);

        void SpendSpeed(int amount);
		void RestoreSpeed();
		void ResetForNextLevel(bool keepStatuses = false);

        virtual void OnInteractedBy(Robot& initiator);
        virtual void OnEnemyDefeated(Robot& defeated);

		void AddStatus(const Status& status);
		const StatusSet& GetStatuses() const;
		bool IsMovementBlocked() const;
		bool TryPermitAbility();
		void StartTurn();
		void EndTurn();

		bool HasEnergy(int amount) const;
		void SpendEnergy(int amount);
		AbilitySet& GetAbilities();
		const AbilitySet& GetAbilities() const;

		void AddAttackBoost(int bonus, int turns);
		virtual bool TryReceiveItem(ItemType type);

    protected:
        Robot(Team team, int maxHealth, int maxEnergy, int attackPower, int speed, int vision);
        void IncreaseMaxHealth(int amount);
		void IncreaseMaxEnergy(int amount);
		void IncreaseAttack(int amount);
    private:
        Team team_;
		Value health_;
		Value energy_;
		int attackPower_;
		int speed_;
		int remainingSpeed_;
		int vision_;
		StatusSet statuses_;
		AbilitySet abilities_;
		int attackBonus_;
		int attackBonusTurns_;
};

#endif
