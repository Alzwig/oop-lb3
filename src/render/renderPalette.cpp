#include "renderPalette.h"

RenderPalette::RenderPalette():
	backgrounds_{"", "\033[43m", "\033[41m", "\033[45m"} {
	const std::array<Appearance, ENTITY_COUNT> standard = {{
		{"P", "\033[1;32m"},
		{"A", "\033[36m"},
		{"E", "\033[1;31m"},
		{".", ""},
		{"##", "\033[90m"},
		{"~~", "\033[33m"},
		{"*", "\033[36m"},
		{"!", "\033[1;32m"},
		{"?", "\033[2m"}
	}};
	appearances_.fill(standard);
}

std::string RenderPalette::Paint(RenderMode mode, RenderEntity entity, bool pad, bool dim) const {
	const auto& appearance = appearances_.at(static_cast<int>(mode)).at(static_cast<int>(entity));
	const std::string& symbol = appearance.first;
	const std::string& color = appearance.second;
	std::string result = dim ? "\033[2m" : "";
	result += color + symbol;
	if (pad && symbol.size() == 1) {
		result += ' ';
	}
	if (dim || !color.empty()) {
		result += "\033[0m";
	}
	return result;
}

const std::string& RenderPalette::GetBackground(RenderMode mode) const {
	return backgrounds_.at(static_cast<int>(mode));
}

void RenderPalette::SetAppearance(RenderMode mode, RenderEntity entity,
	const std::string& symbol, const std::string& color) {
	appearances_.at(static_cast<int>(mode)).at(static_cast<int>(entity)) = {symbol, color};
}

void RenderPalette::SetBackground(RenderMode mode, const std::string& color) {
	backgrounds_.at(static_cast<int>(mode)) = color;
}
