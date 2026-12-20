#ifndef CONSOLE_INPUT_H
#define CONSOLE_INPUT_H

#include "keyBindings.h"
#include "../position/position.h"

#include <cstddef>
#include <optional>

class ConsoleInput {
	public:
		explicit ConsoleInput(const KeyBindings& bindings);

		Command ReadCommand() const;
		const KeyBindings& GetBindings() const;
		std::optional<std::size_t> GetSlotIndex(Command command) const;
		std::optional<Position> ReadPosition() const;

	private:
		const KeyBindings& bindings_;
};

#endif
