#include "consoleInput.h"

#include <iostream>
#include <sstream>
#include <string>

ConsoleInput::ConsoleInput(const KeyBindings& bindings):
	bindings_(bindings) {
}

Command ConsoleInput::ReadCommand() const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return Command::Exit;
	}
	std::istringstream stream(line);
	char key;
	char extra;
	if (!(stream >> key) || stream >> extra) {
		return Command::Unknown;
	}
	return bindings_.FindCommand(key);
}

const KeyBindings& ConsoleInput::GetBindings() const {
	return bindings_;
}

std::optional<std::size_t> ConsoleInput::GetSlotIndex(Command command) const {
	if (command < Command::Slot1 || command > Command::Slot9) {
		return std::nullopt;
	}
	return static_cast<std::size_t>(static_cast<int>(command) - static_cast<int>(Command::Slot1));
}

std::optional<Position> ConsoleInput::ReadPosition() const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return std::nullopt;
	}
	std::istringstream stream(line);
	int x;
	int y;
	char extra;
	if (!(stream >> x >> y) || x < 0 || y < 0 || stream >> extra) {
		return std::nullopt;
	}
	return Position(x, y);
}
