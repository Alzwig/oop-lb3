#ifndef MOVE_KEY_PARSER_H
#define MOVE_KEY_PARSER_H

#include "../position/position.h"

class MoveKeyParser {
	public:
		bool IsMoveKey(char key) const;
		Position GetTarget(char key, const Position& from) const;

	private:
		bool TryGetOffset(char key, int& offsetX, int& offsetY) const;
};

#endif