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

PEngine::TimerReturnDouble PEngine::Timer::GetTimeSinceLastTimersCreation()
{
	TimerReturnDouble returnObject = TimerReturnDouble();

	if (m_s_lastTimerCreated == nullptr)
	{
		LOG_ERROR("wasnt able to find last timer");
		returnObject = ErrorCodesClassTimer::ErrorCodesClassTimer_UnableToFindTimer;
	}
	else
	{
		//LOG_SUCCESS("timer.cpp: GetTimeSinceLastTimersCreation: was abale to get the time since the last timers creation.");
		returnObject = std::chrono::duration<double>{ std::chrono::steady_clock::now() - m_s_lastTimerCreated->m_timerCreationTime }.count();
	}

	return returnObject;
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

	m_isStartValid = true;
	m_isEndValid = false;

	m_startTime = std::chrono::steady_clock::now();
}

void PEngine::Timer::EndTimer()
{
	m_isInFlippedState = true;
	m_isEndValid = true;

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


double PEngine::Timer::GetTimeBetweenStartAndEnd(bool forceResult)
{
	//Penguin::TimerReturnDouble returnData = Penguin::TimerReturnDouble();
	//returnData = ErrorCodesClassTimer::ErrorCodesClassTimer_Unknown; //just encase something unknown happenes

	//if ((m_isStartValid == true && m_isEndValid == true) || forceResult == true)
	//{
	//	//LOG_SUCCESS("timer.cpp: GetTimeBetweenStartAndEnd:was able to calulate the span of time that passed");
	double returnData = std::chrono::duration<double>{ m_endTime - m_startTime }.count();
	//}
	//else
	//{
	//	LOG_ERROR("wasnt able to find both time points or start was done after end");
	//	returnData = ErrorCodesClassTimer::ErrorCodesClassTimer_TimeSpanInvalid;
	//}

	return returnData;
}

PEngine::TimerReturnDouble PEngine::Timer::GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult) {
	TimerReturnDouble returnData = GetTimeBetweenStartAndEnd(forceResult);

	if (std::holds_alternative<ErrorCodesClassTimer>(returnData) == false) 
	{

		double time = std::get<double>(returnData); //gets timne in seconds then on the line bellow we subtract div from the time index abount of times
		time -= (((double)(index)) * div);

		returnData = ErrorCodesClassTimer::ErrorCodesClassTimer_Unknown; //just encase something unknown happenes

		if (time >= 0)
		{
			//LOG_SUCCESS("timer.cpp: GetTimeBetweenStartAndEndDivisible: was ablue toi get divisible chunk");

			returnData = time;

			if (time > div) //in this function nothing returend can be higher than div
			{
				returnData = div;
			}
		}
		else if (forceResult == true)
		{
			returnData = (double)(0.0);
		}
		else
		{

			LOG_ERROR("divisible index");
			returnData = ErrorCodesClassTimer::ErrorCodesClassTimer_DivisibleIndexInvalid;
		}
	}

	return returnData;
}

PEngine::TimerReturnUnsignedInt PEngine::Timer::GetDivisibleCount(double div, bool forceResult) {
	TimerReturnDouble inputData = GetTimeBetweenStartAndEnd(forceResult);
	TimerReturnUnsignedInt returnData = TimerReturnUnsignedInt();


	if (std::holds_alternative<ErrorCodesClassTimer>(returnData) == false)
	{
		double time = std::get<double>(inputData);
		time /= div; //retuns how many divs fint in time

		returnData = ErrorCodesClassTimer::ErrorCodesClassTimer_Unknown; //just encase something unknown happenes
		returnData = (unsigned int)(std::floor(time)); //retuns how many divs fit in time but with one added to account for the zero index

		if (time > std::floor(time)) //if the las div cant fit perfectly we dont care and add one to say it did this way GetTimeBetweenStartAndEndDivisible works even if time left is less than div
		{
			returnData = (unsigned int)(std::floor(time) + 1);
		}

		if (time < div) //there will always be one
		{
			returnData = (unsigned int)(1);
		}
	}
	else
	{
		returnData = std::get<ErrorCodesClassTimer>(inputData);
	}

	return returnData;
}

double PEngine::Timer::GetTimeSinceTimerCreation()
{
	return std::chrono::duration<double>{std::chrono::steady_clock::now() - m_timerCreationTime}.count();
}


