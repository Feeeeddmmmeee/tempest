#pragma once

#include <ctime>
#include <random>

class Random
{
	public:
		Random() : rng(time(NULL)) {}
		Random(unsigned int seed) : rng(seed) {}

		int integer(int min, int max)
		{
			std::uniform_int_distribution dist(min, max);
			return dist(rng);
		}

		int binomial(int min, int max)
		{
			std::binomial_distribution dist(max-min, 0.5);
			return dist(rng) + min;
		}

		double real(double min, double max)
		{
			std::uniform_real_distribution dist(min, max);
			return dist(rng);
		}

		double normal(double mean, double stddev)
		{
			std::normal_distribution<double> dist(mean, stddev);
			return dist(rng);
		}

	private:
		std::mt19937 rng;
};
