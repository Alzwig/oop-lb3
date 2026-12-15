#ifndef RANDOM_GENERATOR_H
#define RANDOM_GENERATOR_H

#include <iosfwd>
#include <random>

class RandomGenerator {
	public:
		RandomGenerator();
		explicit RandomGenerator(unsigned int seed);

		int NextInt(int min, int max);
		void WriteState(std::ostream& output) const;
		void ReadState(std::istream& input);

	private:
		std::mt19937 engine_;
};

#endif
