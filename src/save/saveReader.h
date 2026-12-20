#ifndef SAVE_READER_H
#define SAVE_READER_H

#include "saveFormat.h"

#include <algorithm>
#include <limits>
#include <stdexcept>
#include <string>

class SaveReader {
	public:
		explicit SaveReader(const SaveJson& object);
		int ReadNumber(const char* field, int minimum = 0, int maximum = std::numeric_limits<int>::max()) const;
		bool ReadFlag(const char* field) const;
		std::string ReadString(const char* field) const;
		const SaveJson& ReadArray(const char* field, int minimum, int maximum) const;

		template <std::size_t Size>
		int ReadChoice(const char* field, const std::array<const char*, Size>& choices) const {
			std::string value = ReadString(field);
			auto choice = std::find(choices.begin(), choices.end(), value);
			if (choice == choices.end()) {
				throw std::runtime_error(std::string("Неизвестное значение поля ") + field + ": " + value);
			}
			return static_cast<int>(choice - choices.begin());
		}

	private:
		const SaveJson& GetField(const char* field) const;

		const SaveJson& object_;
};

#endif
