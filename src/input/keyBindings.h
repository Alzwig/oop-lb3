#ifndef KEY_BINDINGS_H
#define KEY_BINDINGS_H

#include "command.h"

#include <map>
#include <string>

class KeyBindings {
	public:
		explicit KeyBindings(const std::string& path);

		Command FindCommand(char key) const;
		char GetKey(Command command) const;
		std::string GetSlotKeys() const;
		const std::string& GetWarning() const;

	private:
		std::string Load(const std::string& path);

		std::map<Command, char> keys_;
		std::string warning_;
};

#endif
