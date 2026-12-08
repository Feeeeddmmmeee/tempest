#pragma once

#include "Random.h"
#include "Time.h"

struct LightningNode
{
};

class Lightning
{
	public:
		Lightning();

		void resize(unsigned w, unsigned h);
		void update(Timestep dt);
		void strike();

	private:
		unsigned width, height;
		Random rng;
};
