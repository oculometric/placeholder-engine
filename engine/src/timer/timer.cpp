#include <timer.h>

using namespace PEngine;

std::chrono::time_point<std::chrono::steady_clock> PEngine::Timer::m_s_programStartTime = std::chrono::steady_clock::now();
PEngine::Timer* PEngine::Timer::m_s_lastTimerCreated = nullptr;


void PEngine::Timer::SetProgramStartPoint()
{
	m_s_programStartTime = std::chrono::steady_clock::now();
}


double PEngine::Timer::GetTimeSinceProgramStartPoint()
{
	return std::chrono::duration<double>{std::chrono::steady_clock::now() - m_s_programStartTime}.count();
}

double PEngine::Timer::GetTimeSinceLastTimersCreation()
{
	if (m_s_lastTimerCreated == nullptr)
	{
		LOG_ERROR("wasnt able to find last timer");
	}
	else
	{
		//LOG_SUCCESS("timer.cpp: GetTimeSinceLastTimersCreation: was abale to get the time since the last timers creation.");
		return std::chrono::duration<double>{ std::chrono::steady_clock::now() - m_s_lastTimerCreated->m_timerCreationTime }.count();
	}

	return 0;
}


PEngine::Timer::Timer()
{
	m_timerCreationTime = std::chrono::steady_clock::now();
	m_s_lastTimerCreated = this;
}

PEngine::Timer::~Timer()
{
	if (m_s_lastTimerCreated == this)
	{
		m_s_lastTimerCreated = nullptr;
	}
}


void PEngine::Timer::StartTimer()
{
	m_isInFlippedState = false;

	m_startTime = std::chrono::steady_clock::now();
}

void PEngine::Timer::EndTimer()
{
	m_isInFlippedState = true;

	m_endTime = std::chrono::steady_clock::now();
}

void PEngine::Timer::FlipTimer()
{
	if (m_isInFlippedState == false)
	{
		StartTimer();
	}
	else
	{
		EndTimer();
	}

	m_isInFlippedState = !m_isInFlippedState;
}


double PEngine::Timer::GetTimeBetweenStartAndEnd()
{
	return std::chrono::duration<double>{ m_endTime - m_startTime }.count();
}

double PEngine::Timer::GetTimeBetweenStartAndEndDivisible(unsigned int index, double div) 
{
	double returntime = GetTimeBetweenStartAndEnd(); //gets time in seconds then on the line bellow we subtract div from the time index abount of times
	returntime -= (((double)(index)) * div);


	if (returntime >= 0)
	{
		if (returntime > div)
		{
			returntime = div;
		}
	}
	else
	{
		returntime = 0;
	}

	return returntime;
}

unsigned int PEngine::Timer::GetDivisibleCount(double div) {
	double timeSpan = GetTimeBetweenStartAndEnd();
	unsigned int returnData = 0;


	returnData = (unsigned int)(std::floor(timeSpan / div)); //retuns how many divs fint in time


	if (timeSpan / div > std::floor(timeSpan / div)) //if the las div cant fit perfectly we dont care and add one to say it did this way GetTimeBetweenStartAndEndDivisible works even if time left is less than div
	{
		returnData = (unsigned int)(std::floor(timeSpan) + 1);
	}

	if (timeSpan < div) //there will always be one
	{
		returnData = (unsigned int)(1);
	}

	return returnData;
}

double PEngine::Timer::GetTimeSinceTimerCreation()
{
	return std::chrono::duration<double>{std::chrono::steady_clock::now() - m_timerCreationTime}.count();
}


