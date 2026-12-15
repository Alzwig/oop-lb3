#ifndef VISIBILITY_MAP_H
#define VISIBILITY_MAP_H

#include <vector>

#include "../position/position.h"

class VisibilityMap {
    public:
        VisibilityMap(int width, int height);
        int GetWidth() const;
        int GetHeight() const;

        void Reveal(const Position& center, int radius);
        void MarkKnown(const Position& position);
        bool IsVisible(const Position& position) const;
        bool IsKnown(const Position& position) const;
        void ClearVisible();

    private:
        bool IsInside(const Position& position) const;
        int width_;
        int height_;
        std::vector<std::vector<bool>> visible_;
        std::vector<std::vector<bool>> known_;
};

#endif