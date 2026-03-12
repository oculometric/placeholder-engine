
#pragma once

#include <cmath>
#include <chrono>

#include "logger.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 2/3/2026. Last updated 10/3/2026.                                      *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

namespace PEngine
{

/**
* @brief This class is desgined to act as a means of tracking delta time for update loops and for physics updates. It can also be used to track the time between two points easily if instanaited.
*
* class is: instantiable, and copyable
*/
class Timer
{

public:

	/**
	* @brief exacute this at the start point of the program or dont and the start point will be set to the time that static content is loaded in
	*/
	static void SetProgramStartPoint();

	/**
	* @brief use this to get the total amount of time that the program has experienced up to this point
	*
	* @return amount of time that the program has experienced up to this point
	*/
	static double GetTimeSinceProgramStartPoint();

	/**
	* @brief gets the amount of timne the timer last created timer has experienced up to this point
	*
	* @return amount of timne the timer has experienced up to this point
	*/
	static double GetTimeSinceLastTimersCreation();

	/**
	* @brief sets timerCreationTime to now and lastTimerCreationTime to timerCreationTime
	*/
	Timer();
	~Timer();

	/**
	* @brief explicitled declration for class copying
	*
	* @param[other] other: what we copy from
	*/
	Timer(const Timer& other) = default;
	Timer& operator=(const Timer& other) = default;

	/**
	* @brief creates a startpoint for the timer and attempting to use functions like GetTimeBetweenStartAndEnd after this will not work unless forced
	*/
	void StartTimer();


	/**
	* @brief creates a endpoint for the timer and attempting to use functions like GetTimeBetweenStartAndEnd after this will work
	*/
	void EndTimer();


	/**
	* @brief runs start timer the first time its exacuted then it runs end timer the next time its exacuted
	*/
	void FlipTimer();


	/**
	* @brief runs start timer the first time its exacuted then it runs end timer the next time its exacuted
	*
	* @return amount of time that has passed between StartTimer running and EndTimer running
	*/
	double GetTimeBetweenStartAndEnd();


	/**
	* @brief will return the amount of time that has passed between StartTimer running and EndTimer in a way that is best used for physics simulations.
	*  The best way to understand how it works is to imagine a buch of boxes of size div then we split up the timespan into sequments of size div and put them in the boxes (we also dont care if the last sequment is smaller) and after that the box with the the matching index is returned
	*
	* @param[index] index: the index of the part of the timespan we want starting from 0
	* @param[div] div: the max length of any given division
	*
	* @return most of the time it will return div for longer time spans between start and end but everyonce in a while it will retun something shorter than div but it will never return anything longer
	*/
	double GetTimeBetweenStartAndEndDivisible(unsigned int index, double div);

	/**
	* @brief figures out how many divisions there are for the current time span
	*
	* @param[div] div: the max length of any given division
	*
	* @return an unsigned int repasenting the max amount of divisions for this div length
	*/
	unsigned int GetDivisibleCount(double div);


	/**
	* @brief finds out how long it has been since this timer was made
	*
	* @return how long it has been since this timer was made
	*/
	double GetTimeSinceTimerCreation();

private:
	static std::chrono::time_point<std::chrono::steady_clock> m_s_programStartTime;
	static Timer* m_s_lastTimerCreated;

	std::chrono::time_point<std::chrono::steady_clock> m_timerCreationTime = std::chrono::steady_clock::now();
	std::chrono::time_point<std::chrono::steady_clock> m_startTime = std::chrono::steady_clock::now();
	std::chrono::time_point<std::chrono::steady_clock> m_endTime = std::chrono::steady_clock::now();

	bool m_isInFlippedState = false;

}; //class Timer

} //namespace PEngine