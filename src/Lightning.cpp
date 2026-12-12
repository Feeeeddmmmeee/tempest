#include "Lightning.h"
#include <endian.h>
#include <netinet/in.h>
#include <unistd.h>

constexpr static float MIN_DURATION = .25f;
constexpr static float MAX_DURATION = .5f;
constexpr static float GROWTH_DURATION = .35f;

Lightning::Lightning()
{}

void Lightning::resize(unsigned w, unsigned h)
{
	width = w;
	height = h;
	reset();
}

void Lightning::update(Timestep dt)
{
	if(timeLeft <= 0 || nodes.empty()) return;
	timeLeft -= dt.seconds();

	if(timeLeft <= 0)
	{
		if(rng.integer(1, 100) <= 20)
		{
			++numStrike;
			duration = timeLeft = rng.real(MIN_DURATION, MAX_DURATION);
		}
		else
		{
			reset();
		}
	}
}

void Lightning::strike()
{
	reset();
	duration = timeLeft = rng.real(MIN_DURATION, MAX_DURATION);

	int start = std::clamp(
			(float)rng.normal((width-1)/2.0f, width * 0.1f),
			0.0f,
			(float)(width - 1));

	size_t root = addNode(start, 0, -1);
	genLightning(root);
}

const std::vector<LightningNode> &Lightning::getNodes() const
{
	return nodes;
}

void Lightning::genLightning(size_t n)
{
	if(nodes[n].y >= height || nodes[n].y < 0 || nodes[n].x < 0 || nodes[n].x >= width)
		return;

	int splitChance = rng.integer(1, 100);
	if(splitChance <= 15)
	{
		//left
		genLightning(addNode(
					nodes[n].x * rng.real(0.6, 0.9),
					nodes[n].y + rng.integer(5, 10),
					n));
		//right
		genLightning(addNode(
					nodes[n].x * rng.real(1.1, 1.4),
					nodes[n].y + rng.integer(5, 10),
					n));
		return;
	}

	genLightning(addNode(
				nodes[n].x * rng.real(0.8, 1.2),
				nodes[n].y + rng.integer(5, 15),
				n));
}

size_t Lightning::addNode(float x, float y, int parent)
{
	nodes.push_back({.x=x, .y=y, .parent=parent});
	float dist = nodes[nodes.size() - 1].distFromRoot = parent == -1 
		? 0 
		: nodes[parent].distFromRoot + calcDist(parent, nodes.size() - 1);

	if(dist > maxDist) maxDist = dist;
	
	return nodes.size() - 1;
}

float Lightning::calcDist(size_t n1, size_t n2)
{
	return std::sqrt(pow(nodes[n1].x - nodes[n2].x, 2)
			+ pow(nodes[n1].y - nodes[n2].y, 2));
}

float Lightning::getNodeLightness(const LightningNode &node) const
{
	if(duration <= 0.0f) return 0;
	float maxLen = 300;

	float time = getLightness();
	float dist = std::clamp(1.0f - node.distFromRoot / maxLen, 0.0f, 1.0f);

	return time * dist;
}

void Lightning::reset()
{
	nodes.clear();
	maxDist = 0;
	timeLeft = 0;
	numStrike = 0;
	duration = 0;
}

float Lightning::getReachedDistance() const
{
	return maxDist * getGrowthProgress();
}

bool Lightning::reachedNode(const LightningNode &node)
{
	return node.distFromRoot <= getReachedDistance();
}

float Lightning::getGrowthProgress() const
{
	if(nodes.empty() || duration <= 0.0f) return 0;
	if(numStrike || GROWTH_DURATION <= 0.0f) return 1;

	float growthDuration = GROWTH_DURATION * duration;

	return std::clamp((duration - timeLeft) / growthDuration, 0.0f , 1.0f);
}

float Lightning::getLightness() const
{
	if(nodes.empty() || duration <= 0.0f) return 0;

	if(numStrike)
		return timeLeft / duration;

	return std::clamp(timeLeft / (duration * (1.0f-GROWTH_DURATION)),
			0.0f, 1.0f);
}
