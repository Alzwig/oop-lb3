#ifndef CONSOLE_MENU_H
#define CONSOLE_MENU_H

#include "../input/consoleInput.h"
#include "../render/consoleRender.h"

#include <optional>
#include <string>
#include <vector>

class ConsoleMenu {
	public:
		ConsoleMenu(const ConsoleInput& input, const ConsoleRender& render);

		std::optional<std::size_t> Choose(const std::string& title,
			const std::vector<std::string>& options, const std::string& exitLabel) const;

		Command ReadChoice(const std::string& title, const std::vector<std::string>& options,
			const std::string& exitLabel, bool allowSaveAndLoad) const;

		std::optional<std::size_t> GetSlotIndex(Command command) const;

	private:
		const ConsoleInput& input_;
		const ConsoleRender& render_;
};

#endif
