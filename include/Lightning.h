#pragma once

#include "Random.h"
#include "Clock.h"

#include <limits>
#include <vector>

struct LightningSpec
{
	float frequency = 20;
	float duration = .3f;

	void validate() const
	{
		if(frequency < 0) throw std::runtime_error("frequency must not be negative");
		if(duration < 0) throw std::runtime_error("duration must not be negative");
	}
};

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
		Lightning(LightningSpec s);

		void resize(unsigned w, unsigned h);
		void update(Timestep dt);
		void strike();

		const std::vector<LightningNode> &getNodes() const;
		float getNextStrike() const;
		float getNodeLightness(const LightningNode &node) const;
		float getReachedDistance() const;
		bool reachedNode(const LightningNode &node) const;
		bool isRestrike() const;
		float getLightness() const;

	private:
		unsigned width, height;
		Random rng;

		float timeLeft = 0;
		float duration = 0;
		float maxDist = 0;

		float minDuration;
		float maxDuration;

		LightningSpec spec;
		float nextStrike = 0;

		unsigned numStrike = 0;
		unsigned restrikes = 0;

		std::vector<LightningNode> nodes;

		size_t addNode(float x, float y, int parent, int depth = 0);
		float calcDist(size_t n1, size_t n2);

		void genLightning(size_t n);
		void genBranch(size_t n, int depth, float slope,
				float branchLen = std::numeric_limits<float>::infinity());
		void scheduleStrike();

		float getGrowthProgress() const;

		void reset();
};
