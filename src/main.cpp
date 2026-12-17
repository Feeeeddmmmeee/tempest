/*
	   ⠀⠀⠀⠀⠀⠀⣀⡤⠖⠒⠦⢀⠀⠀⠀⠀⠀⠀
	⠀⠀⠀⠀⢀⡴⣲⠶⠞⠅⠀⠀⠀⠀⠀⢻⠀⠀⠀⠀⠀
	⠀⢀⠴⠊⠁⠛⠇⠀⠀⠀⠀⠀⠀⠀⠀⠸⠒⠒⠦⡀⠀
	⣰⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡜⡄
	⢻⠀⠐⠀⠀⣀⡀⠁⠂⠀⠀⠀⠀⠀⠀⠀⠁⠀⠀⢀⠇
	⠀⠙⠒⠒⢴⡻⣿⣤⡄⢵⡶⣶⢠⣀⣀⣴⠷⠾⠞⠋⠀
	⠀⠀/⠀⠀⠙⠛⠋⠀/⠀⠙⠛⠛⠛⠋/⠀⠀⠀⠀⠀
	    /      /  /

	 /ᐠ - ˕ -マ ᶻ 𝗓 𐰁

   Made with <3 by Feeeeddmmmeee

*/

#include "InputParser.h"
#include "Simulation.h"

#include <iostream>

#ifndef TEMPEST_VERSION
#define TEMPEST_VERSION "unknown"
#endif

void version(const std::string &prog)
{
	std::cout<<prog<<" "<<TEMPEST_VERSION<<std::endl;
}

int main(int argc, char *argv[])
{
	SimSpec spec;

	InputParser parser("A thunderstorm simulation in your terminal!",
			"For a more detailed breakdown check the man entry for tempest.");

	try
	{
		parser.addOption(spec.rain.density, 'd', "density", "Set the amount of raindrops relative to terminal dimensions.");
		parser.addOption(spec.rain.speed, 's', "speed", "Set the average raindrop speed.");
		parser.addOption(spec.rain.speedRange, 'r', "range", "Set how much a drop can deviate from its speed.");
		parser.addOption(spec.dropChars, 'c', "chars", "Set the characters to be used for raindrops.");
		parser.addFlag('R', "disable-rain", "Completely disable rain.");

		parser.addOption(spec.lightning.frequency, 'f', "frequency", "Set the approximate amount of lightning strikes per minute.", 1);
		parser.addOption(spec.lightning.duration, 'L', "duration", "Set the approximate lightning flash duration in seconds.", 1);
		parser.addFlag('l', "disable-lightning", "Completely disable natural lightning strikes.", 1);

		parser.addOption(spec.targetFrameTime, 'F', "frame-delay", "Set the target amount of milliseconds between each simulation frame.", 2);
		parser.addFlag('D', "debug", "Enable the debug overlay.", 2);
		parser.addFlag('h', "help", "Display help information.", 2);
		parser.addFlag('v', "version", "Display version information.", 2);

		parser.parse(argc, argv);
		spec.validate();
	}
	catch(const std::runtime_error &e)
	{
		std::cerr << parser.getProgramName() << ": " << e.what() << std::endl;
		return EXIT_FAILURE;
	}

	if(parser.has("help"))
	{
		std::cout<<parser.help();
		return EXIT_SUCCESS;
	}

	if(parser.has("version"))
	{
		version(parser.getProgramName());
		return EXIT_SUCCESS;
	}

	if(parser.has("disable-rain")) spec.rain.density = 0;
	if(parser.has("disable-lightning")) spec.lightning.frequency = 0;
	if(parser.has("debug")) spec.showDebug = 1;

	Simulation sim(spec);
	sim.run();

	return EXIT_SUCCESS;
}
