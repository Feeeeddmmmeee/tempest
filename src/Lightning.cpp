#include "Lightning.h"

constexpr static float MIN_DURATION = .3f;
constexpr static float MAX_DURATION = .55f;
constexpr static float GROWTH_DURATION = .5f;
constexpr static float MAX_DEPTH = 4;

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
		if(restrikes)
		{
			++numStrike;
			--restrikes;
			duration = timeLeft = rng.real(MIN_DURATION/2, MAX_DURATION/2);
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

	restrikes = 1;
	if(rng.integer(1, 100) <= 30)
		restrikes = rng.integer(2, 3);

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
	genBranch(n, 0, rng.real(-.8f, .8f));
}

void Lightning::genBranch(size_t n, int depth, float slope, float branchLen)
{
	if(depth > MAX_DEPTH) return;

	float startDist = nodes[n].distFromRoot;
	while(1)
	{
		const auto &parent = nodes[n];
		slope = .6f * slope + rng.normal(0, 0.5);

		float dy = rng.real(3.0f, 8.0f);
		float x = parent.x + slope * dy;
		float y = parent.y + dy;

		auto next = addNode(x, y, n, depth);

		if(x < 0 || x >= width - 1 || y < 0 || y >= height - 1
			|| nodes[next].distFromRoot - startDist > branchLen)
			break;

		// Start a new branch if we're far enough from the bottom
		// Chance gets lower with each recursion level
		if(y <= (height) * .9f && rng.real(0, 1) < (MAX_DEPTH - depth) * 0.1f)
		{
			float newSlope = slope > 0 ? -1 : 1;
			newSlope *= rng.real(2.2f, 3.2f);
			genBranch(n, depth+1, newSlope,
					(height - y) * rng.real(.5f, .8f));
		}

		n = next;
	}
}

void Lightning::genLightningv1(size_t n)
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

size_t Lightning::addNode(float x, float y, int parent, int depth)
{
	nodes.push_back({.x=x, .y=y, .parent=parent, .depth = depth});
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

	float time = getLightness();
	float dist = std::clamp(1.0f - 0.4f * node.distFromRoot / maxDist, 0.0f, 1.0f);
	
	float branchMult = 1.0f;
	if(node.depth)
	{
		if(numStrike) branchMult = 0.05f;
		else branchMult = pow((MAX_DEPTH+1 - node.depth) / (MAX_DEPTH+1), 2);
	}

	return time * dist * branchMult;
}

void Lightning::reset()
{
	nodes.clear();
	maxDist = 0;
	timeLeft = 0;
	numStrike = 0;
	duration = 0;
	restrikes = 0;
}

float Lightning::getReachedDistance() const
{
	return maxDist * getGrowthProgress();
}

bool Lightning::reachedNode(const LightningNode &node) const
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

bool Lightning::isRestrike() const
{
	return numStrike > 0;
}
