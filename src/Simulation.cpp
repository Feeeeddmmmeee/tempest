#include "Simulation.h"
#include "Lightning.h"
#include "Utils.h"

#include <notcurses/notcurses.h>
#include <thread>

Simulation::Simulation(SimSpec s) : spec(s), rain(s.rain)
{}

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
		rain.update(dt, getWindSpeed());
		lightning.update(dt);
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
	if(width != w || height != h)
	{
		rain.resize(width, height);
		lightning.resize(width, height);
	}

	// User input listening
	ncinput input;
	if(notcurses_get_nblock(nc, &input))
	{
		if(input.id == 'q' || input.id == NCKEY_ESC)
			running = 0;
		else if(input.id == 'd' && input.evtype == NCTYPE_PRESS)
			spec.showDebug = !spec.showDebug;
		else if(input.id == 'l' && input.evtype == NCTYPE_PRESS)
			lightning.strike();
	}
}

float Simulation::getWindSpeed()
{
	return 0;
}

void Simulation::render(Timestep dt)
{
	ncplane_erase(plane);

	renderRain();
	renderLightning();

	if(spec.showDebug)
		renderDebugText(dt);

	notcurses_render(nc);
}

void Simulation::renderLightning()
{
	const auto &nodes = lightning.getNodes();
	if(nodes.empty()) return;

	int rgbIndex = 0;
	std::vector<std::tuple<int,int,int>> rgb = {{255,0,0}, {0,255,0},{0,0,255}};
	for(size_t i = 1; i < nodes.size(); ++i)
	{
		const auto &parent = nodes[nodes[i].parent];

		float dx = nodes[i].x - parent.x;
		float dy = nodes[i].y - parent.y;

		int steps = std::ceil(std::max(abs(dx), abs(dy)));

		// auto [r,g,b] = rgb[(rgbIndex++) % 3];
		// ncplane_set_fg_rgb8(plane, r, g, b);
		float lp = lightning.getNodeLightness(parent);
		float lc = lightning.getNodeLightness(nodes[i]);
		for(int j = 0; j < steps; ++j)
		{
			auto [r,g,b] = getLightningColor(
					std::lerp(lp, lc, j/steps));
			ncplane_set_fg_rgb8(plane, r, g, b);

			ncplane_putchar_yx(plane, 
					parent.y + dy * j / steps,
					parent.x + dx * j / steps,
					getLightningChar(lightning.getNodeLightness(nodes[i])));
		}

		// Show lightning nodes
		if(spec.showDebug)
		{
			ncplane_set_fg_rgb8(plane, 255, 255, 0);
			ncplane_putchar_yx(plane, parent.y, parent.x, '@');
			ncplane_putchar_yx(plane, nodes[i].y, nodes[i].x, '@');
		}
	}
}

void Simulation::renderRain()
{
	for(const auto &drop : rain.getDrops())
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
	ncplane_printf_yx(plane, 1, 0, "Speed: %d", spec.rain.speed);
	ncplane_printf_yx(plane, 2, 0, "Speed range: %d", spec.rain.speedRange);
	ncplane_printf_yx(plane, 3, 0, "Density: %d", spec.rain.density);
	ncplane_printf_yx(plane, 4, 0, "Charset: %s", spec.dropChars.c_str());
	ncplane_printf_yx(plane, 5, 0, "Drop count: %lu", rain.getDrops().size());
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
	rain.resize(width, height);
	lightning.resize(width, height);
}

char Simulation::getLightningChar(float lightness)
{
	std::string charset = "@#%*+=:.";
	
	size_t n = charset.size();
	size_t index = std::min(n-1, (size_t)std::max(0.0f, ((1.0f - lightness) * n)));
	return charset[index];
}

std::tuple<int,int,int> Simulation::getLightningColor(float lightness)
{
	int r = 245, g = 245, b = 255;
	float minTint = .6f, maxTint = 1;

	float tint = std::lerp(minTint, maxTint, lightness);

	return {r*tint, g*tint, b*tint};
}

char Simulation::getDropChar(const Raindrop &drop)
{
	if(spec.dropChars.empty())
		return '|';

	size_t n = spec.dropChars.size();

	size_t index = std::min(n-1,
			(size_t)((1.0f - rain.normalizeSpeed(drop)) * n));

	return spec.dropChars[index];
}

std::tuple<int,int,int> Simulation::getDropColor(const Raindrop &drop)
{
	int r = 230, g = 230, b = 255;
	float minTint = .6f, maxTint = 1;

	float tint = std::lerp(minTint, maxTint, rain.normalizeSpeed(drop));

	return {r*tint, g*tint, b*tint};
}
