#ifndef POSITION_H
#define POSITION_H

class Position {
    int x_;
	int y_;

	public:
		Position(int x, int y);

		int GetX() const;
		int GetY() const;

		int GetStepDistanceTo(const Position& other) const;
		int GetChebyshevDistanceTo(const Position& other) const;		
};

#endif