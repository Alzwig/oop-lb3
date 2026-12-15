#ifndef AREA_STRIKE_ABILITY_H
#define AREA_STRIKE_ABILITY_H

#include "ability.h"

class AreaStrikeAbility : public Ability {
	public:
		AreaStrikeAbility();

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

		int radius_;
		int damage_;
};

#endif
