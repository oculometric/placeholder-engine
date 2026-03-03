#include "timer.h"

std::chrono::time_point<std::chrono::steady_clock> Timer::programStartTime = std::chrono::steady_clock::now();
std::chrono::time_point<std::chrono::steady_clock> Timer::lastTimerCreationTime = std::chrono::steady_clock::now();

Timer::Timer()
{
	timerCreationTime = std::chrono::steady_clock::now();
	lastTimerCreationTime = timerCreationTime;
}

Timer::~Timer()
{
}


void Timer::StartTimer()
{
	isInFlippedState = false;

	isStartValid = true;
	isEndValid = false;

	startTime = std::chrono::steady_clock::now();
}

void Timer::EndTimer()
{
	isInFlippedState = true;
	isEndValid = true;

	endTime = std::chrono::steady_clock::now();
}

void Timer::FlipTimer()
{
	if (isInFlippedState == false)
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


std::optional<double> Timer::GetTimeBetweenStartAndEnd(bool forceResult)
{
	std::optional<double> returnData = std::optional<double>();
	if ((isStartValid == true && isEndValid == true) || forceResult == true)
	{
		returnData = std::chrono::duration_cast<std::chrono::milliseconds>(endTime - startTime).count();
	}

	return returnData;
}

std::optional<double> Timer::GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult)
{
	std::optional<double> timeSpan = GetTimeBetweenStartAndEnd(forceResult);
	std::optional<double> returnData = std::optional<double>();

	if (timeSpan.has_value() == true)
	{
		double time = timeSpan.value();
		time -= (((double)(index)) * div);

		if (time >= 0)
		{
			returnData = time;

			if (time > div)
			{
				returnData = div;
			}
		}
		else if(forceResult == true)
		{
			returnData = 0;
		}
	}

	return returnData;
}

std::optional<unsigned int> Timer::GetDivisibleCount(double div, bool forceResult)
{
	std::optional<double> timeSpan = GetTimeBetweenStartAndEnd(forceResult);
	std::optional<unsigned int> returnData = std::optional<unsigned int>();

	if (timeSpan.has_value() == true)
	{
		double time = timeSpan.value();
		time /= div;

		returnData = std::floor(time) + 1;

		if (time > std::floor(time))
		{
			returnData = std::floor(time) + 2;
		}

		if (time < div)
		{
			returnData = 1;
		}
	}

	return returnData;
}

double Timer::GetTimeSinceTimerCreation()
{
	return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now() - timerCreationTime).count();
}


