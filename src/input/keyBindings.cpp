#include "keyBindings.h"

#include <fstream>
#include <set>
#include <sstream>

namespace {
struct DefaultBinding {
	Command command;
	const char* name;
	char key;
};

const DefaultBinding DEFAULT_BINDINGS[] = {
	{Command::MoveUp, "move_up", 'w'},
	{Command::MoveDown, "move_down", 's'},
	{Command::MoveLeft, "move_left", 'a'},
	{Command::MoveRight, "move_right", 'd'},
	{Command::EndTurn, "end_turn", 'q'},
	{Command::UseItem, "use_item", 'i'},
	{Command::SwitchView, "switch_view", 'm'},
	{Command::Save, "save_game", 'p'},
	{Command::Load, "load_game", 'l'},
	{Command::Exit, "exit", 'x'},
	{Command::Slot1, "slot_1", '1'},
	{Command::Slot2, "slot_2", '2'},
	{Command::Slot3, "slot_3", '3'},
	{Command::Slot4, "slot_4", '4'},
	{Command::Slot5, "slot_5", '5'},
	{Command::Slot6, "slot_6", '6'},
	{Command::Slot7, "slot_7", '7'},
	{Command::Slot8, "slot_8", '8'},
	{Command::Slot9, "slot_9", '9'}
};
}

KeyBindings::KeyBindings(const std::string& path) {
	std::string error = Load(path);
	if (!error.empty()) {
		for (const DefaultBinding& binding : DEFAULT_BINDINGS) {
			keys_.emplace(binding.command, binding.key);
		}
		warning_ = "Управление по умолчанию. Файл " + path + ": " + error;
	}
}

std::string KeyBindings::Load(const std::string& path) {
	std::ifstream file(path);
	if (!file) {
		return "не удалось открыть";
	}
	std::map<Command, char> loaded;
	std::set<char> usedKeys;
	std::string line;
	int lineNumber = 0;
	while (std::getline(file, line)) {
		++lineNumber;
		std::istringstream entry(line);
		std::string name;
		if (!(entry >> name) || name.front() == '#') {
			continue;
		}
		std::string key;
		std::string extra;
		std::string location = "строка " + std::to_string(lineNumber) + ": ";
		if (!(entry >> key) || key.size() != 1 || key[0] < '!' || key[0] > '~' || entry >> extra) {
			return location + "ожидаются имя команды и одна печатная клавиша ASCII";
		}
		Command command = Command::Unknown;
		for (const DefaultBinding& binding : DEFAULT_BINDINGS) {
			if (name == binding.name) {
				command = binding.command;
				break;
			}
		}
		if (command == Command::Unknown) {
			return location + "неизвестная команда " + name;
		}
		if (!loaded.emplace(command, key[0]).second) {
			return location + "повторное назначение команды " + name;
		}
		if (!usedKeys.insert(key[0]).second) {
			return location + "клавиша уже назначена другой команде";
		}
	}
	if (!file.eof() || file.bad()) {
		return "ошибка чтения";
	}
	for (const DefaultBinding& binding : DEFAULT_BINDINGS) {
		if (loaded.count(binding.command) == 0) {
			return std::string("не назначена клавиша для команды ") + binding.name;
		}
	}
	keys_.swap(loaded);
	return {};
}

Command KeyBindings::FindCommand(char key) const {
	for (const auto& entry : keys_) {
		if (entry.second == key) {
			return entry.first;
		}
	}
	return Command::Unknown;
}

char KeyBindings::GetKey(Command command) const {
	return keys_.at(command);
}

std::string KeyBindings::GetSlotKeys() const {
	std::string keys;
	for (auto entry = keys_.find(Command::Slot1); entry != keys_.end(); ++entry) {
		keys += entry->second;
		if (entry->first == Command::Slot9) {
			break;
		}
	}
	return keys;
}

const std::string& KeyBindings::GetWarning() const {
	return warning_;
}
