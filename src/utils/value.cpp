#include "value.h"

#include <stdexcept>

Value::Value(int maxValue, int currentValue) {
    if (maxValue <= 0) {
        throw std::invalid_argument("Максимум должен быть больше нуля");
    }
    if (currentValue < 0 || currentValue > maxValue) {
		throw std::invalid_argument("Текущее значение вне диапазона");
    }
    maxValue_ = maxValue;
	currentValue_ = currentValue;
}

int Value::GetCurrent() const {
	return currentValue_;
}

int Value::GetMax() const {
	return maxValue_;
}

bool Value::IsEmpty() const {
	return currentValue_ == 0;
}

bool Value::IsFull() const {
	return currentValue_ == maxValue_;
}

void Value::Increase(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Величина не может быть отрицательной");
	}
	currentValue_ += amount;
	if (currentValue_ > maxValue_) {
		currentValue_ = maxValue_;
	}
}

void Value::Decrease(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Величина не может быть отрицательной");
	}
	currentValue_ -= amount;
	if (currentValue_ < 0) {
		currentValue_ = 0;
	}
}

void Value::SetMax(int newMaxValue) {
	if (newMaxValue <= 0) {
		throw std::invalid_argument("Максимум должен быть больше нуля");
	}
	maxValue_ = newMaxValue;
	if (currentValue_ > maxValue_) {
		currentValue_ = maxValue_;
	}
}