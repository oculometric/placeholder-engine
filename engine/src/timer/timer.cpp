#include "timer.h"

const double PEngine::Timer::timeCountdivisionConstant = 1000000.0;

std::chrono::time_point<std::chrono::steady_clock> PEngine::Timer::programStartTime = std::chrono::steady_clock::now();
PEngine::Timer* PEngine::Timer::lastTimerCreated = nullptr;


void PEngine::Timer::SetProgramStartPoint()
{
	programStartTime = std::chrono::steady_clock::now();
}


double PEngine::Timer::GetTimeSinceProgramStartPoint()
{
	return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - programStartTime).count() / timeCountdivisionConstant;
}

PEngine::TimerReturnDouble PEngine::Timer::GetTimeSinceLastTimersCreation()
{
	TimerReturnDouble returnObject = TimerReturnDouble();

	if (lastTimerCreated == nullptr) {
		returnObject = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_UnableToFindTimer;
	}
	else {
		returnObject = std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - lastTimerCreated->timerCreationTime).count() / timeCountdivisionConstant;
	}

	return returnObject;
}


PEngine::Timer::Timer()
{
	timerCreationTime = std::chrono::steady_clock::now();
	lastTimerCreated = this;
}

PEngine::Timer::~Timer()
{
}


void PEngine::Timer::StartTimer()
{
	isInFlippedState = false;

	isStartValid = true;
	isEndValid = false;

	startTime = std::chrono::steady_clock::now();
}

void PEngine::Timer::EndTimer()
{
	isInFlippedState = true;
	isEndValid = true;

	endTime = std::chrono::steady_clock::now();
}

void PEngine::Timer::FlipTimer()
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


PEngine::TimerReturnDouble PEngine::Timer::GetTimeBetweenStartAndEnd(bool forceResult)
{
	PEngine::TimerReturnDouble returnData = PEngine::TimerReturnDouble();
	returnData = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_Unknown; //just encase something unknown happenes

	if ((isStartValid == true && isEndValid == true) || forceResult == true)
	{
		returnData = (double)(std::chrono::duration_cast<std::chrono::microseconds>(endTime - startTime).count()) / timeCountdivisionConstant;
	}
	else
	{
		returnData = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_TimeSpanInvalid;
	}

	return returnData;
}

PEngine::TimerReturnDouble PEngine::Timer::GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult)
{
	TimerReturnDouble returnData = GetTimeBetweenStartAndEnd(forceResult);

	if (std::holds_alternative<ErrorCodes_Class_Timer>(returnData) == false)
	{
		double time = std::get<double>(returnData); //gets timne in seconds then on the line bellow we subtract div from the time index abount of times
		time -= (((double)(index)) * div);

		returnData = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_Unknown; //just encase something unknown happenes

		if (time >= 0)
		{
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
			returnData = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_DivisibleIndexInvalid;
		}
	}

	return returnData;
}

PEngine::TimerReturnUnsignedInt PEngine::Timer::GetDivisibleCount(double div, bool forceResult)
{
	TimerReturnDouble inputData = GetTimeBetweenStartAndEnd(forceResult);
	TimerReturnUnsignedInt returnData = TimerReturnUnsignedInt();


	if (std::holds_alternative<ErrorCodes_Class_Timer>(returnData) == false)
	{
		double time = std::get<double>(inputData);
		time /= div; //retuns how many divs fint in time

		returnData = ErrorCodes_Class_Timer::ErrorCodes_Class_Timer_Unknown; //just encase something unknown happenes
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
		returnData = std::get<ErrorCodes_Class_Timer>(inputData);
	}

	return returnData;
}

double PEngine::Timer::GetTimeSinceTimerCreation()
{
	return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now() - timerCreationTime).count() / timeCountdivisionConstant;
}


