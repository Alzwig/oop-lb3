#include "consoleMenu.h"

#include <stdexcept>
#include <utility>

ConsoleMenu::ConsoleMenu(const ConsoleInput& input, const ConsoleRender& render):
	input_(input),
	render_(render) {
}

std::optional<std::size_t> ConsoleMenu::Choose(const std::string& title,
	const std::vector<std::string>& options, const std::string& exitLabel) const {
	return input_.GetSlotIndex(ReadChoice(title, options, exitLabel, false));
}

Command ConsoleMenu::ReadChoice(const std::string& title, const std::vector<std::string>& options,
	const std::string& exitLabel, bool allowSaveAndLoad) const {
	const KeyBindings& bindings = input_.GetBindings();
	std::string slotKeys = bindings.GetSlotKeys();
	if (options.size() > slotKeys.size()) {
		throw std::logic_error("Для пунктов меню не хватает клавиш");
	}
	std::vector<std::pair<char, std::string>> entries;
	for (std::size_t index = 0; index < options.size(); ++index) {
		entries.emplace_back(slotKeys[index], options[index]);
	}
	if (allowSaveAndLoad) {
		entries.emplace_back(bindings.GetKey(Command::Save), "Сохранить игру");
		entries.emplace_back(bindings.GetKey(Command::Load), "Загрузить сохранение");
	}
	entries.emplace_back(bindings.GetKey(Command::Exit), exitLabel);

	while (true) {
		render_.DrawMenu(title, entries);
		Command command = input_.ReadCommand();
		if (command == Command::Exit || (allowSaveAndLoad && (command == Command::Save || command == Command::Load))) {
			return command;
		}
		auto index = input_.GetSlotIndex(command);
		if (index.has_value() && *index < options.size()) {
			return command;
		}
		render_.ShowMessage("Неверный выбор");
	}
}

std::optional<std::size_t> ConsoleMenu::GetSlotIndex(Command command) const {
	return input_.GetSlotIndex(command);
}
