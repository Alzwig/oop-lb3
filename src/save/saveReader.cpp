#include "saveReader.h"

#include <cstdint>

SaveReader::SaveReader(const SaveJson& object):
	object_(object) {
	if (!object_.is_object()) {
		throw std::runtime_error("Ожидался объект JSON");
	}
}

int SaveReader::ReadNumber(const char* field, int minimum, int maximum) const {
	const SaveJson& value = GetField(field);
	if (!value.is_number_integer() ||
		(value.is_number_unsigned() && value.get<std::uint64_t>() > static_cast<std::uint64_t>(maximum))) {
		throw std::runtime_error(std::string("Некорректное целое число в поле ") + field);
	}
	std::int64_t number = value.get<std::int64_t>();
	if (number < minimum || number > maximum) {
		throw std::runtime_error(std::string("Число вне допустимого диапазона в поле ") + field);
	}
	return static_cast<int>(number);
}

bool SaveReader::ReadFlag(const char* field) const {
	const SaveJson& value = GetField(field);
	if (!value.is_boolean()) {
		throw std::runtime_error(std::string("Ожидалось true или false в поле ") + field);
	}
	return value.get<bool>();
}

std::string SaveReader::ReadString(const char* field) const {
	const SaveJson& value = GetField(field);
	if (!value.is_string()) {
		throw std::runtime_error(std::string("Ожидалась строка в поле ") + field);
	}
	return value.get<std::string>();
}

const SaveJson& SaveReader::ReadArray(const char* field, int minimum, int maximum) const {
	const SaveJson& value = GetField(field);
	if (!value.is_array() || value.size() < static_cast<std::size_t>(minimum) ||
		value.size() > static_cast<std::size_t>(maximum)) {
		throw std::runtime_error(std::string("Некорректный массив в поле ") + field);
	}
	return value;
}

const SaveJson& SaveReader::GetField(const char* field) const {
	auto value = object_.find(field);
	if (value == object_.end()) {
		throw std::runtime_error(std::string("Отсутствует поле ") + field);
	}
	return *value;
}
