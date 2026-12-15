#include "keyParser.h"

#include <stdexcept>

bool MoveKeyParser::IsMoveKey(char key) const {
	int offsetX = 0;
	int offsetY = 0;
	return TryGetOffset(key, offsetX, offsetY);
}

Position MoveKeyParser::GetTarget(char key, const Position& from) const {
	int offsetX = 0;
	int offsetY = 0;
	if (!TryGetOffset(key, offsetX, offsetY)) {
		throw std::invalid_argument("Клавиша не относится к движению");
	}
	return Position(from.GetX() + offsetX, from.GetY() + offsetY);
}

bool MoveKeyParser::TryGetOffset(char key, int& offsetX, int& offsetY) const {
	offsetX = 0;
	offsetY = 0;
	switch (key) {
		case 'w':
			offsetY = -1;
			return true;
		case 's':
			offsetY = 1;
			return true;
		case 'a':
			offsetX = -1;
			return true;
		case 'd':
			offsetX = 1;
			return true;
		default:
			return false;
	}
}