#include "timer.h"
#include "timer.h"
#include "timer.h"
#include "timer.h"
#include <timer.h>

std::chrono::time_point<std::chrono::steady_clock> Timer::programStartTime;
std::chrono::time_point<std::chrono::steady_clock> Timer::lastTimerCreationTime;

Timer::Timer()
{
	timerCreationTime = std::chrono::steady_clock::now();
	lastTimerCreationTime = timerCreationTime;
}

void Timer::StartTimer()
{
	isInFlippedState = false;
	startTime = std::chrono::steady_clock::now();
}

void Timer::EndTimer()
{
	isInFlippedState = true;
	
	if (totalAmountOfStartAndEndCycles < INT_MAX)
	{
		totalAmountOfStartAndEndCycles++;
	}

	endTime = std::chrono::steady_clock::now();
}

void Timer::FlipTimer()
{
	if (isInFlippedState == true)
	{
		StartTimer();
	}
	else
	{
		EndTimer();
	}

	isInFlippedState = !isInFlippedState;
}


void Timer::SetProgramStartPoint()
{
	programStartTime = std::chrono::steady_clock::now();
}


double Timer::GetTimeSinceProgramStartPoint()
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - programStartTime).count();
}

double Timer::GetTimeSinceLastTimersCreation()
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - lastTimerCreationTime).count();
}


std::optional<double> Timer::GetTimeBetweenStartAndEnd()
{
	std::optional<double> returnData = std::optional<double>();
	if (totalAmountOfStartAndEndCycles >= 1)
	{
		//to do 	std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
	}

	return returnData;
}

double Timer::GetTimeSiceCreation()
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - timerCreationTime).count();
}


