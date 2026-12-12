#pragma once

#include <limits>
#include <vector>

#include "Random.h"
#include "Time.h"

struct LightningNode
{
	float x, y;
	int parent;
	float distFromRoot;

	int depth = 0;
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
		bool isRestrike() const;

	private:
		unsigned width, height;
		Random rng;

		float timeLeft = 0;
		float duration = 0;
		float maxDist = 0;

		unsigned numStrike = 0;
		unsigned restrikes = 0;

		std::vector<LightningNode> nodes;
		size_t addNode(float x, float y, int parent, int depth = 0);
		float calcDist(size_t n1, size_t n2);

		// v2
		void genLightning(size_t n);
		void genBranch(size_t n, int depth, float slope,
				float branchLen = std::numeric_limits<float>::infinity());

		// v1
		void genLightningv1(size_t n);

		float getLightness() const;
		float getGrowthProgress() const;

		void reset();
};
