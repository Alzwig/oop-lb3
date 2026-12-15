#include "fileRenderPalette.h"

#include <algorithm>
#include <array>
#include <fstream>
#include <stdexcept>

namespace {
constexpr std::array MODE_NAMES = {"standard", "highlight_enemies", "highlight_impassable", "highlight_statuses"};
constexpr std::array ENTITY_NAMES = {"player", "ally", "enemy", "floor", "wall", "slow", "status", "item", "unknown"};
constexpr std::array COLOR_NAMES = {"black", "red", "green", "yellow", "blue", "magenta", "cyan", "white"};
}

FileRenderPalette::FileRenderPalette(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		throw std::runtime_error("Не удалось открыть " + path);
	}
	auto data = nlohmann::json::parse(file);
	if (!data.is_object() || data.empty()) {
		throw std::runtime_error("В файле отображения нужен объект с настройками режимов");
	}
	if (data.contains("standard")) {
		ReadMode(data.at("standard"), RenderMode::Standard);
	}
	for (const auto& entry : data.items()) {
		auto mode = std::find(MODE_NAMES.begin(), MODE_NAMES.end(), entry.key());
		if (mode == MODE_NAMES.end()) {
			throw std::runtime_error("Неизвестный режим отображения: " + entry.key());
		}
		if (mode != MODE_NAMES.begin()) {
			ReadMode(entry.value(), static_cast<RenderMode>(mode - MODE_NAMES.begin()));
		}
	}
}

void FileRenderPalette::ReadMode(const nlohmann::json& section, RenderMode mode) {
	if (!section.is_object()) {
		throw std::runtime_error("Настройки режима должны быть объектом JSON");
	}
	for (const auto& entry : section.items()) {
		if (entry.key() == "highlightBackground" && mode != RenderMode::Standard) {
			SetBackground(mode, ReadColor(entry.value().get<std::string>(), true));
			continue;
		}
		auto entity = std::find(ENTITY_NAMES.begin(), ENTITY_NAMES.end(), entry.key());
		if (entity == ENTITY_NAMES.end()) {
			throw std::runtime_error("Неизвестная сущность: " + entry.key());
		}
		std::string symbol = entry.value().at("symbol").get<std::string>();
		if (symbol.empty() || symbol.size() > 2 ||
			std::any_of(symbol.begin(), symbol.end(), [](unsigned char ch) { return ch < '!' || ch > '~'; })) {
			throw std::runtime_error("Символ должен состоять из одного или двух печатных знаков ASCII");
		}
		std::string color = ReadColor(entry.value().at("color").get<std::string>(), false);
		RenderEntity kind = static_cast<RenderEntity>(entity - ENTITY_NAMES.begin());
		if (mode == RenderMode::Standard) {
			for (std::size_t index = 0; index < MODE_NAMES.size(); ++index) {
				SetAppearance(static_cast<RenderMode>(index), kind, symbol, color);
			}
		} else {
			SetAppearance(mode, kind, symbol, color);
		}
	}
}

std::string FileRenderPalette::ReadColor(const std::string& name, bool background) const {
	if (name == "default") {
		return "";
	}
	if (name == "gray") {
		return background ? "\033[100m" : "\033[90m";
	}
	bool bright = name.rfind("bright_", 0) == 0;
	std::string base = bright ? name.substr(7) : name;
	auto color = std::find(COLOR_NAMES.begin(), COLOR_NAMES.end(), base);
	if (color == COLOR_NAMES.end()) {
		throw std::runtime_error("Неизвестный цвет: " + name);
	}
	int code = (background ? 40 : 30) + static_cast<int>(color - COLOR_NAMES.begin());
	if (bright) {
		code += 60;
	}
	return "\033[" + std::to_string(code) + "m";
}
