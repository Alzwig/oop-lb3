#ifndef HEAL_ABILITY_H
#define HEAL_ABILITY_H

#include "ability.h"

class HealAbility : public Ability {
	public:
		HealAbility();

		AbilityType GetType() const override;
		std::string GetName() const override;
		int GetEnergyCost() const override;
		bool RequiresTarget() const override;
		std::string GetUnusableReason(const AbilityContext& context) const override;
		void Use(AbilityContext& context) override;
        bool CanUpgrade() const override;
		std::string GetUpgradeDescription() const override;

	private:
		void ApplyUpgrade() override;

		int healAmount_;
};

#endif
