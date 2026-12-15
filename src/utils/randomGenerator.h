#ifndef RANDOM_GENERATOR_H
#define RANDOM_GENERATOR_H

#include <random>

class RandomGenerator {
	public:
		RandomGenerator();
		explicit RandomGenerator(unsigned int seed);

		int NextInt(int min, int max);

	private:
		std::mt19937 engine_;
};

#endif