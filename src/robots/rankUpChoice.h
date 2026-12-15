#ifndef RANK_UP_CHOICE_H
#define RANK_UP_CHOICE_H

#include "../abilities/abilityType.h"

class RankUpChoice {
	public:
		enum class Kind {
			NewAbility,
			Upgrade
		};

		RankUpChoice(Kind kind, AbilityType abilityType);

		Kind GetKind() const;
		AbilityType GetAbilityType() const;

	private:
		Kind kind_;
		AbilityType abilityType_;
};

#endif