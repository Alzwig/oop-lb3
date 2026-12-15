#ifndef ABILITY_H
#define ABILITY_H

#include <string>

#include "abilityType.h"

class AbilityContext;

class Ability {
	public:
		virtual ~Ability() = default;

		virtual AbilityType GetType() const = 0;
		virtual std::string GetName() const = 0;
		virtual int GetEnergyCost() const = 0;
		virtual bool RequiresTarget() const = 0;
		virtual std::string GetUnusableReason(const AbilityContext& context) const = 0;
		virtual void Use(AbilityContext& context) = 0;
		virtual void Upgrade() = 0;
        virtual bool CanUpgrade() const = 0;
		virtual std::string GetUpgradeDescription() const = 0;
};

#endif