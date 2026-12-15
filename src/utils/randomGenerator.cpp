#include "randomGenerator.h"

#include <stdexcept>

RandomGenerator::RandomGenerator():
	engine_(std::random_device()()) {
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