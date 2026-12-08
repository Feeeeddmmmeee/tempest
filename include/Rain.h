#pragma once

#include "Random.h"
#include "Time.h"

struct RainSpec
{
	int speed = 70;
	int speedRange = 30;
	int density = 100;
};

struct Raindrop 
{
    float x;
    float y;
    float speed;
};

class Rain
{
	public:
		Rain(RainSpec spec);

		void resize(unsigned w, unsigned h);
		void update(Timestep dt, float wind);

		const std::vector<Raindrop> &getDrops() const;
		float normalizeSpeed(const Raindrop &drop) const;
		size_t getDropCount() const;

	private:
		RainSpec spec;
		unsigned width, height;
		unsigned refScreenSurface = 80 * 25;

		Random rng;

		std::vector<Raindrop> drops;
		Raindrop spawnDrop(bool init);
};
