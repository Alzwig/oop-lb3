#ifndef TELEPORT_ABILITY_H
#define TELEPORT_ABILITY_H

#include "ability.h"

class TeleportAbility : public Ability {
	public:
		TeleportAbility();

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

		int energyCost_;
};

#endif
