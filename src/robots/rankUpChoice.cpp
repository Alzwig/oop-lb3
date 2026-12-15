#include "rankUpChoice.h"

RankUpChoice::RankUpChoice(Kind kind, AbilityType abilityType):
	kind_(kind),
	abilityType_(abilityType) {
}

RankUpChoice::Kind RankUpChoice::GetKind() const {
	return kind_;
}

AbilityType RankUpChoice::GetAbilityType() const {
	return abilityType_;
}