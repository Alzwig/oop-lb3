#include "randomGenerator.h"

#include <istream>
#include <ostream>
#include <stdexcept>

RandomGenerator::RandomGenerator():
	RandomGenerator(std::random_device{}()) {
}

RandomGenerator::RandomGenerator(unsigned int seed):
	engine_(seed) {
}

int RandomGenerator::NextInt(int min, int max) {
	if (min > max) {
		throw std::invalid_argument("Минимум больше максимума");
	}
	std::uniform_int_distribution<int> distribution(min, max);
	return distribution(engine_);
}

void RandomGenerator::WriteState(std::ostream& output) const {
	output << engine_;
}

void RandomGenerator::ReadState(std::istream& input) {
	std::mt19937 engine;
	if (!(input >> engine)) {
		throw std::runtime_error("Некорректное состояние генератора случайных чисел");
	}
	engine_ = engine;
}
