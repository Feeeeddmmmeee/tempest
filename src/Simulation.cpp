#include "Simulation.h"
#include "Lightning.h"
#include "Utils.h"

#include <thread>

Simulation::Simulation(SimSpec s) 
	: spec(s), rain(s.rain), lightning(s.lightning)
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

		rain.update(dt, getWindSpeed());
		lightning.update(dt);
		handleEvents();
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
	while(notcurses_get_nblock(nc, &input))
	{
		// NCTYPE_UNKNOWN is required for tty support
		if(input.evtype == NCTYPE_RELEASE || input.evtype == NCTYPE_REPEAT) continue;

		// Only 'C' seems to work for me when pressing ctrl idk anymore
		bool ctrlCPressed = (input.id == 'C' || input.id == 'c') && ncinput_ctrl_p(&input);
		if(input.id == 'q' || input.id == NCKEY_ESC || ctrlCPressed)
			running = 0;
		else if(input.id == 'd')
			spec.showDebug = !spec.showDebug;
		else if(input.id == 'l')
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
		renderDebugOverlay(dt);

	notcurses_render(nc);
}

void Simulation::renderLightning()
{
	const auto &nodes = lightning.getNodes();
	if(nodes.empty()) return;

	float reached = lightning.getReachedDistance();
	for(size_t i = 1; i < nodes.size(); ++i)
	{
		const auto &node = nodes[i];

		if(lightning.isRestrike() && node.depth
				&& lightning.getNodeLightness(node) < 0.05f) continue;

		const auto &parent = nodes[node.parent];

		float dx = node.x - parent.x;
		float dy = node.y - parent.y;

		int steps = std::max(1.0f, std::ceil(std::max(std::abs(dx), std::abs(dy))));

		float lp = lightning.getNodeLightness(parent);
		float lc = lightning.getNodeLightness(node);
		for(int j = 0; j < steps; ++j)
		{
			float t = (float)j / (float)steps;
			float lightness = std::lerp(lp, lc, t);
			if(lightness < 0.05f) break;
			if(std::lerp(parent.distFromRoot, node.distFromRoot,t)
					> reached) break;

			int x = parent.x + dx * t;
			int y = parent.y + dy * t;

			if(x < 0 || y < 0 || x >= (int)width || y >= (int)height) continue;

			auto [r,g,b] = getLightningColor(lightness);
			ncplane_set_fg_rgb8(plane, r, g, b);

			ncplane_putchar_yx(plane, y, x,
					getLightningChar(lightness));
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

void Simulation::renderDebugOverlay(Timestep dt)
{
	int line = 0;
	ncplane_set_fg_rgb8(plane, 200,200,200);
	ncplane_printf_yx(plane, line++, 0, "FPS: %.1f", dt.fps());
	ncplane_printf_yx(plane, line++, 0, "Height: %d", height);
	ncplane_printf_yx(plane, line++, 0, "Rain:");
	ncplane_printf_yx(plane, line++, 0, "  Speed: %d", spec.rain.speed);
	ncplane_printf_yx(plane, line++, 0, "  Speed range: %d", spec.rain.speedRange);
	ncplane_printf_yx(plane, line++, 0, "  Density: %d", spec.rain.density);
	ncplane_printf_yx(plane, line++, 0, "  Charset: %s", spec.dropChars.c_str());
	ncplane_printf_yx(plane, line++, 0, "  Drop count: %lu", rain.getDrops().size());
	ncplane_printf_yx(plane, line++, 0, "Lightning:");
	ncplane_printf_yx(plane, line++, 0, "  Lightning nodes: %lu", lightning.getNodes().size());
	ncplane_printf_yx(plane, line++, 0, "  Next strike: %.2fs", lightning.getNextStrike());
	ncplane_printf_yx(plane, line++, 0, "  Min Duration: %.2fs", spec.lightning.duration);
	
	// Show lightning nodes
	for(const auto &node : lightning.getNodes())
	{
		if(node.x < 0 || node.x >= width - 1 
				|| node.y < 0 || node.y >= height - 1) continue;

		if(lightning.reachedNode(node))
			ncplane_set_fg_rgb8(plane, 0, 0, 255);
		else
			ncplane_set_fg_rgb8(plane, 255, 0, 0);

		ncplane_putchar_yx(plane, node.y, node.x, '@');
	}
}

void Simulation::initNC()
{
	notcurses_options options{};
	options.flags = NCOPTION_SUPPRESS_BANNERS;

	nc = notcurses_core_init(&options, stdout);

	if (!nc) {
		TEMPEST_ERR("notcurses_core_init");
	}

	notcurses_linesigs_disable(nc);
	plane = notcurses_stddim_yx(nc, &height, &width);
}

void Simulation::initSim()
{
	rain.resize(width, height);
	lightning.resize(width, height);
}

char Simulation::getLightningChar(float lightness)
{
	std::string_view charset = "@#%*+=:.";
	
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
