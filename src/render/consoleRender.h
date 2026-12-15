#ifndef CONSOLE_RENDER_H
#define CONSOLE_RENDER_H

#include <string>

#include "../game/game.h"
#include "renderMode.h"

class ConsoleRender {
    public:
        void Draw(const Game& game) const;
        void SwitchMode();
    private:
        std::string RenderCell(const Game& game, const Position& pos) const;
        void DrawStatus(const Game& game) const;
        void DrawHUD(const Game& game) const;
        void DrawLegend() const;
        void DrawEnemies(const Game& game) const;
        bool IsHighlighted(const Game& game, const Position& position) const;
		std::string GetModeName() const;
		const char* GetHighlightColor() const;

		RenderMode mode_ = RenderMode::Standard;
};

#endif