#include "Lightning.h"

Lightning::Lightning()
{}

void Lightning::resize(unsigned w, unsigned h)
{
}

void Lightning::update(Timestep dt)
{
}

void Lightning::strike()
{
	int start = rng.binomial(0, height-1);
}
