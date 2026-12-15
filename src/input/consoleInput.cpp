#include "consoleInput.h"

#include <iostream>
#include <string>
#include <sstream>

char ConsoleInput::ReadKey() const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return 'x';
	}
	if (line.empty()) {
		return 0;
	}
	return line[0];
}

std::optional<Position> ConsoleInput::ReadPosition() const {
	std::string line;
	if (!std::getline(std::cin, line)) {
		return std::nullopt;
	}
	std::istringstream stream(line);
	int x = 0;
	int y = 0;
	if (!(stream >> x >> y) || x < 0 || y < 0) {
		return std::nullopt;
	}
	return Position(x, y);
}