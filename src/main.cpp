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

#include <cstdlib>
#include <iostream>

#ifndef TEMPEST_VERSION
#define TEMPEST_VERSION "unknown"
#endif

void usage(const char *prog)
{
	std::cout
		<<"A thunderstorm simulation in your terminal!\n\n"
		<<"Usage:\n"
		<<"  "<<prog<<" [options]\n\n"
		<<"Options:\n"
		<<"  -d, --density <value>           Controls the amount of raindrops (default = 100)\n"
		<<"  -s, --speed <value>             Sets the average raindrop speed (default = 70)\n"
		<<"  -r, --range <value>             Controls how much drops can deviate from the average speed (default = 30)\n"
		<<"  -c, --chars <string>            Specifies the characters to be used for raindrops\n"
		<<"  -R  --disable-rain              Equivalent to --density 0\n"
		<<"\n"
		<<"  -f, --lightning-freq <value>    About how many strikes you can expect per minute (l to trigger manually)\n"
		<<"  -l  --disable-lightning         Equivalent to --lightning-freq 0\n"
		<<"  -L  --duration <value>          Sets the approximate lightning flash duration in seconds (Note that a strike\n"
		<<"                                      is followed by one or more restrikes which take half the time)\n"
		<<"\n"
		<<"  -F, --frame-delay <value>       Controls the target amount of ms between simulation steps/frames\n"
		<<"  -D, --debug                     Render debug information (press d to toggle)\n"
		<<"  -h, --help                      Display help information\n"
		<<"  -v, --version                   Display version information\n"
		;
}

void version(const char *prog)
{
	std::cout<<prog<<" "<<TEMPEST_VERSION<<std::endl;
}

int main(int argc, char *argv[])
{
	InputParser parser(argc, argv);
	std::string raw;
	SimSpec spec;

	if(parser.has("--help") || parser.has("-h"))
	{
		usage(argv[0]);
		return EXIT_SUCCESS;
	}

	if(parser.has("--version") || parser.has("-v"))
	{
		version(argv[0]);
		return EXIT_SUCCESS;
	}

	if(parser.has("--debug") || parser.has("-D"))
	{
		spec.showDebug = 1;
	}

	raw = parser.getOr("70", "--speed", "-s");
	try { spec.rain.speed = std::stoi(raw); }
	catch (...) 
	{
		std::cerr<<"Failed to parse value given to --speed: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}

	raw = parser.getOr("100", "--density", "-d");
	try { spec.rain.density = std::stoi(raw); }
	catch (...) 
	{
		std::cerr<<"Failed to parse value given to --drops: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}

	raw = parser.getOr("30", "--range", "-r");
	try { spec.rain.speedRange = std::stoi(raw); }
	catch (...) 
	{
		std::cerr<<"Failed to parse value given to --range: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}

	raw = parser.getOr("15", "--frame-delay", "-F");
	int delay;
	try { delay = std::stoi(raw); }
	catch (...) 
	{
		std::cerr<<"Failed to parse value given to --frame-delay: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}
	spec.targetFrameTime = delay;

	raw = parser.getOr("20", "--lightning-freq", "-f");
	float freq;
	try { freq = std::stof(raw); }
	catch(...)
	{
		std::cerr<<"Failed to parse value given to --lightning-freq: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}
	spec.lightning.frequency = freq;

	if(parser.has("--disable-lightning") || parser.has("-l"))
	{
		spec.lightning.frequency = 0;
	}

	if(parser.has("--disable-rain") || parser.has("-R"))
	{
		spec.rain.density = 0;
	}

	raw = parser.getOr("0.3", "--duration", "-L");
	float duration;
	try { duration = std::stof(raw); }
	catch(...)
	{
		std::cerr<<"Failed to parse value given to --duration: "<<raw<<", it must be a number!"<<std::endl;
		return EXIT_FAILURE;
	}
	spec.lightning.duration = duration;

	spec.dropChars = parser.getOr("|:.", "--chars", "-c");

	Simulation sim(spec);
	sim.run();

	return EXIT_SUCCESS;
}
