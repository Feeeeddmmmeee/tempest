#pragma once

#include <vector>

#include "Random.h"
#include "Time.h"

struct LightningNode
{
	float x, y;
	int parent;
	float distFromRoot;
};

class Lightning
{
	public:
		Lightning();

		void resize(unsigned w, unsigned h);
		void update(Timestep dt);
		void strike();

		const std::vector<LightningNode> &getNodes() const;
		float getNodeLightness(const LightningNode &node) const;
		float getReachedDistance() const;
		bool reachedNode(const LightningNode &node) const;

	private:
		unsigned width, height;
		Random rng;

		float timeLeft = 0;
		float duration = 0;
		float maxDist = 0;
		unsigned numStrike = 0;

		std::vector<LightningNode> nodes;
		size_t addNode(float x, float y, int parent);
		float calcDist(size_t n1, size_t n2);

		void genLightning(size_t n);
		void genLightningv1(size_t n);

		float getLightness() const;
		float getGrowthProgress() const;

		void reset();
};
