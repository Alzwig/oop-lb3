#include "ability.h"

void Ability::Upgrade() {
	if (CanUpgrade()) {
		ApplyUpgrade();
		++upgradeCount_;
	}
}

int Ability::GetUpgradeCount() const {
	return upgradeCount_;
}
