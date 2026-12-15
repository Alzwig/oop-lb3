#ifndef ABILITY_SET_H
#define ABILITY_SET_H

#include <cstddef>
#include <memory>
#include <vector>

#include "ability.h"

class AbilitySet {
	public:
		void Add(std::unique_ptr<Ability> ability);
		bool Has(AbilityType type) const;
		std::size_t GetCount() const;
		Ability& Get(std::size_t index);
		const Ability& Get(std::size_t index) const;
		Ability& GetByType(AbilityType type);
        const Ability& GetByType(AbilityType type) const;

	private:
		std::vector<std::unique_ptr<Ability>> abilities_;
};

#endif