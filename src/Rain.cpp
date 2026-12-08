#include "Rain.h"

Rain::Rain(RainSpec spec) : spec(spec)
{}

void Rain::resize(unsigned w, unsigned h)
{
	width = w;
	height = h;

	drops.clear();
	drops.reserve(getDropCount());
	for(int i = 0; i < getDropCount(); ++i)
		drops.push_back(spawnDrop(1));
}

void Rain::update(Timestep dt, float wind)
{
	for(auto &drop : drops)
	{
		drop.y += drop.speed * dt;
		drop.x += wind * dt;

		if(drop.x < 0) drop.x = width-1;
		if(drop.x >= width) drop.x = 0;

		if(drop.y >= height)
		{
			drop = spawnDrop(0);
		}
	}
}

const std::vector<Raindrop> &Rain::getDrops() const
{
	return drops;
}

float Rain::normalizeSpeed(const Raindrop &drop) const
{
	float minSpeed = std::max(1, spec.speed - spec.speedRange);
	float maxSpeed = std::max(1, spec.speed + spec.speedRange);

	if(maxSpeed <= minSpeed) return 0.5f;

	return std::clamp(
			(drop.speed - minSpeed) / (maxSpeed - minSpeed),
			0.0f,
			1.0f);
}

size_t Rain::getDropCount() const
{
	return spec.density * width * height / refScreenSurface;
}

Raindrop Rain::spawnDrop(bool init)
{
	float minSpeed = std::max(1, spec.speed - spec.speedRange);
	float maxSpeed = std::max(1, spec.speed + spec.speedRange);

	return Raindrop(
			rng.integer(0, width-1),
			init ? rng.real(0, height) : 0,
			rng.real(minSpeed, maxSpeed)
			);
}
