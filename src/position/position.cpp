#include "position.h"

#include <stdexcept>
# include <cmath>
#include <algorithm>

Position::Position(int x, int y) {
    if (x < 0) {
        throw std::invalid_argument("Значение x не может быть меньше 0");
    }
    if (y < 0) {
        throw std::invalid_argument("Значение y не может быть меньше 0");
    }
    x_ = x;
    y_ = y;
}

int Position::GetX() const {
    return x_;
}

int Position::GetY() const {
    return y_;
}



int Position::GetStepDistanceTo(const Position& other) const {
    return std::abs(x_ - other.x_) + std::abs(y_ - other.y_);
}

int Position::GetChebyshevDistanceTo(const Position& other) const {
	return std::max(std::abs(x_ - other.x_), std::abs(y_ - other.y_));
}