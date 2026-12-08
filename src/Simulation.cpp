#include "Simulation.h"
#include "Utils.h"

#include <algorithm>
#include <vector>
#include <thread>

Simulation::Simulation(SimSpec s) : spec(s)
{
}

Simulation::~Simulation()
{
	if(nc)
		notcurses_stop(nc);
}

void Simulation::run()
{
	initNC();
	initSim();

	Clock dtClock, frameClock;
	running = true;

	while (running) {
		frameClock.tick();
		Timestep dt = dtClock.tick();

		handleEvents();
		updateRain(dt);
		render(dt);

		// Cap the max amount of FPS
		int remaining = spec.targetFrameTime - frameClock.tick().milliseconds();
		if(remaining > 0)
			std::this_thread::sleep_for( std::chrono::milliseconds(remaining));
	}
}

void Simulation::handleEvents()
{
	unsigned int h = height, w = width;
	ncplane_dim_yx(plane, &height, &width);

	// If the dimensions changed we have to restart the simulation
	if(width != w || height != h)
	{
		initSim();
	}

	// User input listening
	ncinput input;
	if(notcurses_get_nblock(nc, &input))
	{
		if(input.id == 'q' || input.id == NCKEY_ESC)
		{
			running = 0;
		}
		else if(input.id == 'd' && input.evtype == NCTYPE_PRESS)
		{
			spec.showDebug = !spec.showDebug;
		}
	}
}

void Simulation::updateRain(Timestep dt)
{
	float wind = getWindSpeed();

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

float Simulation::getWindSpeed()
{
	return 0;
}

void Simulation::render(Timestep dt)
{
	ncplane_erase(plane);

	renderRain(dt);

	if(spec.showDebug)
		renderDebugText(dt);

	notcurses_render(nc);
}

void Simulation::renderRain(Timestep dt)
{
	for(const auto &drop : drops)
	{
		int x = drop.x;
		int y = drop.y;

		if(x >= 0 && x < (int)width && y >= 0 && y < (int)height)
		{
			auto [r,g,b] = getDropColor(drop);
			ncplane_set_fg_rgb8(plane, r, g, b);
			ncplane_putchar_yx(plane, y, x, getDropChar(drop));
		}
	}
}

void Simulation::renderDebugText(Timestep dt)
{
	ncplane_set_fg_rgb8(plane, 200,200,200);
	ncplane_printf_yx(plane, 0, 0, "FPS: %.1f", dt.fps());
	ncplane_printf_yx(plane, 1, 0, "Speed: %d", spec.speed);
	ncplane_printf_yx(plane, 2, 0, "Speed range: %d", spec.speedRange);
	ncplane_printf_yx(plane, 3, 0, "Density: %d", spec.rainDensity);
	ncplane_printf_yx(plane, 4, 0, "Charset: %s", spec.dropChars.c_str());
	ncplane_printf_yx(plane, 5, 0, "Drop count: %lu", drops.size());
}

void Simulation::initNC()
{
	notcurses_options options{};
	options.flags = NCOPTION_SUPPRESS_BANNERS;

	nc = notcurses_core_init(&options, stdout);

	if (!nc) {
		TEMPEST_ERR("notcurses_core_init");
	}

	plane = notcurses_stddim_yx(nc, &height, &width);
}

void Simulation::initSim()
{
	drops.clear();
	drops.reserve(getDropCount());
	for (int i = 0; i < getDropCount(); ++i)
	{
		drops.push_back(spawnDrop(1));
	}
}

float Simulation::normalizeSpeed(const Raindrop &drop)
{
	float minSpeed = std::max(1, spec.speed - spec.speedRange);
	float maxSpeed = std::max(1, spec.speed + spec.speedRange);

	if(maxSpeed <= minSpeed) return 0.5f;

	return std::clamp(
			(drop.speed - minSpeed) / (maxSpeed - minSpeed),
			0.0f,
			1.0f);
}

int Simulation::getDropCount()
{
	return spec.rainDensity * width * height / refScreenSurface;
}

Raindrop Simulation::spawnDrop(bool init)
{
	float minSpeed = std::max(1, spec.speed - spec.speedRange);
	float maxSpeed = std::max(1, spec.speed + spec.speedRange);

	return Raindrop(
			rng.integer(0, width-1),
			init ? rng.real(0, height) : 0,
			rng.real(minSpeed, maxSpeed)
			);
}

char Simulation::getDropChar(const Raindrop &drop)
{
	if(spec.dropChars.empty())
		return '|';

	size_t n = spec.dropChars.size();

	size_t index = std::min(n-1,
			(size_t)((1.0f - normalizeSpeed(drop)) * n));

	return spec.dropChars[index];
}

std::tuple<int,int,int> Simulation::getDropColor(const Raindrop &drop)
{
	int r = 230, g = 230, b = 255;
	float minTint = .6f, maxTint = 1;

	float tint = std::lerp(minTint, maxTint, normalizeSpeed(drop));

	return {r*tint, g*tint, b*tint};
}
