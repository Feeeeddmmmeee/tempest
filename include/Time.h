#pragma once

#include <chrono>

class Timestep
{
	public:
		Timestep(float t = 0) : time(t) {}

		inline operator float() const { return time; }
		inline float seconds() const { return time; }
		inline float milliseconds() const { return time*1000; }
		inline float fps() const { return time > 0 ? 1/time : 0; }

	private:
		float time;
};

class Clock
{
	public:
		Clock() : last(std::chrono::steady_clock::now()) {}

		inline Timestep tick()
		{
			auto now = std::chrono::steady_clock::now();
			std::chrono::duration<float> delta = now - last;
			last = now;

			return Timestep(delta.count());
		}

	private:
		std::chrono::steady_clock::time_point last;
};
