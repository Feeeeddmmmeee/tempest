#pragma once

#include "Lightning.h"
#include "Time.h"
#include "Random.h"
#include "Rain.h"

#include <notcurses/notcurses.h>

struct SimSpec
{
	RainSpec rain;
	LightningSpec lightning;

	bool showDebug = 0;
	std::string dropChars = "|:.";
	int targetFrameTime = 15;
};

class Simulation
{
	public:
		Simulation(SimSpec s);
		~Simulation();

		void run();
		int getDropCount();
		char getLightningChar(float lightness);
		std::tuple<int,int,int> getLightningColor(float lightness);
		char getDropChar(const Raindrop &drop);
		std::tuple<int,int,int> getDropColor(const Raindrop &drop);

	private:
		SimSpec spec;
		bool running;
		Random rng;

		notcurses *nc = nullptr;
		ncplane *plane = nullptr;
		unsigned int width, height;

		Rain rain;
		Lightning lightning;

		void handleEvents();

		float getWindSpeed();

		void render(Timestep dt);
		void renderRain();
		void renderLightning();
		void renderDebugOverlay(Timestep dt);

		void initNC();
		void initSim();
};
