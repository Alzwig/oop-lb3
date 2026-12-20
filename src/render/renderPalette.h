#ifndef RENDER_PALETTE_H
#define RENDER_PALETTE_H

#include "renderEntity.h"
#include "renderMode.h"

#include <array>
#include <string>
#include <utility>

class RenderPalette {
	public:
		RenderPalette();

		std::string Paint(RenderMode mode, RenderEntity entity, bool pad, bool dim = false) const;
		const std::string& GetBackground(RenderMode mode) const;

	protected:
		void SetAppearance(RenderMode mode, RenderEntity entity, const std::string& symbol, const std::string& color);
		void SetBackground(RenderMode mode, const std::string& color);

	private:
		using Appearance = std::pair<std::string, std::string>;
		static constexpr int MODE_COUNT = static_cast<int>(RenderMode::HighlightStatusCells) + 1;
		static constexpr int ENTITY_COUNT = static_cast<int>(RenderEntity::Unknown) + 1;
		std::array<std::array<Appearance, ENTITY_COUNT>, MODE_COUNT> appearances_;
		std::array<std::string, MODE_COUNT> backgrounds_;
};

#endif
