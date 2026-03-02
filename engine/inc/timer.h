
#pragma once

#include <cmath>
#include <optional>
#include <chrono>

class Timer
{
private:
	std::chrono::time_point<std::chrono::steady_clock> timerCreationTime = std::chrono::steady_clock::now();
	std::chrono::time_point<std::chrono::steady_clock> startTime = std::chrono::steady_clock::now();
	std::chrono::time_point<std::chrono::steady_clock> endTime = std::chrono::steady_clock::now();
	
	static std::chrono::time_point<std::chrono::steady_clock> programStartTime;
	static std::chrono::time_point<std::chrono::steady_clock> lastTimerCreationTime;

	bool isInFlippedState = false;
	unsigned int totalAmountOfStartAndEndCycles = 0;

public:
	Timer();
	virtual ~Timer();

	void StartTimer();
	void EndTimer();
	void FlipTimer();

	void SetProgramStartPoint();

	static double GetTimeSinceProgramStartPoint();
	static double GetTimeSinceLastTimersCreation();
	
	std::optional<double> GetTimeBetweenStartAndEnd();
	double GetTimeSiceCreation();
};