#ifndef CONSOLE_INPUT_H
#define CONSOLE_INPUT_H

#include <optional>
#include "../position/position.h"

class ConsoleInput {
	public:
		char ReadKey() const;
		std::optional<Position> ReadPosition() const;
};

#endif