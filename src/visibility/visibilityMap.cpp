#include "visibilityMap.h"

#include <stdexcept>

VisibilityMap::VisibilityMap(int width, int height):
    width_(width),
    height_(height),
    visible_(height, std::vector<bool>(width, false)),
    known_(height, std::vector<bool>(width, false)) {
    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Неверные значения карты");
    }
}

int VisibilityMap::GetWidth() const {
    return width_;
}

int VisibilityMap::GetHeight() const {
    return height_;
}

bool VisibilityMap::IsInside(const Position& position) const{
    return position.GetX() >= 0 && position.GetX() < width_ && position.GetY() >= 0 && position.GetY() < height_;
}

void VisibilityMap::Reveal(const Position& center, int radius) {
    if (radius < 0) {
        throw std::invalid_argument("Неверный радиус");
    }
    for (int offsetY = -radius; offsetY <= radius; ++offsetY) {
        for (int offsetX = -radius; offsetX <= radius; ++offsetX){
            int x = center.GetX() + offsetX;
            int y = center.GetY() + offsetY;
            if (x >= 0 && x < width_ && y >= 0 && y < height_) {
                visible_[y][x] = true;
            }
        }
    }
}

void VisibilityMap::MarkKnown(const Position& position) {
    if (!IsInside(position)) {
        throw std::out_of_range("Позиция вне поля");
    }
    known_[position.GetY()][position.GetX()] = true;
}

bool VisibilityMap::IsVisible(const Position& position) const {
    if (!IsInside(position)) {
        throw std::out_of_range("Позиция вне поля");
    }
    return visible_[position.GetY()][position.GetX()];
}

bool VisibilityMap::IsKnown(const Position& position) const {
    if (!IsInside(position)) {
        throw std::out_of_range("Позиция вне поля");
    }
    return known_[position.GetY()][position.GetX()];
}

void VisibilityMap::ClearVisible() {
    for (int y = 0; y < height_; ++y) {
        for (int x = 0; x < width_; ++x) {
            visible_[y][x] = false;
        }
    }
}