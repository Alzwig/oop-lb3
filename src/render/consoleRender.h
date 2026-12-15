#ifndef CONSOLE_RENDER_H
#define CONSOLE_RENDER_H

#include <string>
#include <utility>
#include <vector>

#include "../game/game.h"
#include "renderPalette.h"

class ConsoleRender {
	public:
		explicit ConsoleRender(const RenderPalette& palette = RenderPalette{});
		void Draw(const Game& game, const std::string& slotKeys) const;
		void DrawMenu(const std::string& title,
			const std::vector<std::pair<char, std::string>>& entries) const;
		void ShowMessage(const std::string& message) const;
		void ShowPrompt(const std::string& prompt) const;
		void SwitchMode();

	private:
		std::string RenderCell(const Game& game, const Position& pos) const;
		void DrawStatus(const Game& game, const std::string& slotKeys) const;
		void DrawHUD(const Game& game) const;
		void DrawLegend() const;
		void DrawEnemies(const Game& game) const;
		bool IsHighlighted(const Game& game, const Position& position) const;
		std::string GetModeName() const;
		RenderEntity GetCellEntity(const Cell& cell) const;

		RenderPalette palette_;
		RenderMode mode_ = RenderMode::Standard;
};

#endif
