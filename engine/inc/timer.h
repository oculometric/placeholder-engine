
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
	bool isStartValid = false;
	bool isEndValid = false;

public:

	/// <summary>
	/// sets timerCreationTime to now and lastTimerCreationTime to timerCreationTime
	/// </summary>
	Timer();
	~Timer();

	/// <summary>
	/// creates a startpoint for the timer and attempting to use functions like GetTimeBetweenStartAndEnd after this will not work unless forced
	/// </summary>
	void StartTimer();


	/// <summary>
	///  creates a endpoint for the timer and attempting to use functions like GetTimeBetweenStartAndEnd after this will work
	/// </summary>
	void EndTimer();

	/// <summary>
	/// runs start timer the first time its exacuted then it runs end timer the next time its exacuted
	/// </summary>
	void FlipTimer();


	/// <summary>
	///  exacute this at the start point of the program or dont and the start point will be set to the time that static content is loaded in
	/// </summary>
	static void SetProgramStartPoint();


	/// <summary>
	/// use this to get the total amount of time that the program has experienced up to this point
	/// </summary>
	/// <returns> amount of time that the program has experienced up to this point</returns>
	static double GetTimeSinceProgramStartPoint();

	/// <summary>
	/// gets the amount of timne the timer last created timer has experienced up to this point
	/// </summary>
	/// <returns>amount of timne the timer has experienced up to this point</returns>
	static double GetTimeSinceLastTimersCreation();
	

	/// <summary>
	/// will return the amount of time that has passed between StartTimer running and EndTimer running
	/// </summary>
	/// <param name="forceResult">will force a result to be returened even if there is an error</param>
	/// <returns>amount of time that has passed between StartTimer running and EndTimer running if both start time and end time has been exacuted or if the results are forced</returns>
	std::optional<double> GetTimeBetweenStartAndEnd(bool forceResult = false);

	/// <summary>
	/// will return the amount of time that has passed between StartTimer running and EndTimer in a way that is best used for physics simulations.
	/// 
	/// The best way to understand how it works is to imagine a buch of boxes of size div then we split up the timespan into sequments of size div and put them in the boxes (we also dont care if the last sequment is smaller) and after that the box with the the matching index is returned
	/// </summary>
	/// <param name="index">the index of the part of the timespan we want starting from 0</param>
	/// <param name="div">the max length of any given division</param>
	/// <param name="forceResult">force a result to be retuned</param>
	/// <returns>most of the time it will return div for longer time spans between start and end but everyonce in a while it will retun something shorter than div but it will never return anything longer or it will return nothing because of an error</returns>
	std::optional<double> GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult = false);

	/// <summary>
	/// figures out how many divisions there are for the current time span
	/// </summary>
	/// <param name="div">the max length of any given division</param>
	/// <param name="forceResult">force a result to be retuned</param>
	/// <returns>an int repasenting the max amout of divisions foer this div length</returns>
	std::optional<unsigned int> GetDivisibleCount(double div, bool forceResult = false);
	
	/// <summary>
	/// finds out how long it has been since this timer was made
	/// </summary>
	/// <returns>how long it has been since this timer was made</returns>
	double GetTimeSinceTimerCreation();
};