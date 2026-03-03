
# class: Timer<br>

| class object | instantiable | basics | optional error handling |
|--------------|--------------|--------|-------------------------|

## Contents<br>
   o [Functions](#Functions)<br>
   o [Importance](#Importance)<br>
   o [How it works overview](#How-it-works-overview)<br>
   o [How to use it](#How-to-use-it)<br>
   o [Error handling](#Error-handling)<br>
   o [Reflection](#Reflection)<br>
   o [Refrences](#Refrences)<br>

## Functions<br>
| definition                                                                                                           | what it dose                                                                                                                                                                                                                             |
|----------------------------------------------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| void StartTimer()                                                                                                    | Sets the start point of the time being mesured.                                                                                                                                                                                          |
| void EndTimer()                                                                                                      | Sets the end point of the time being mesured.                                                                                                                                                                                            |
| void FlipTimer()                                                                                                     | On exacution it sets the start point of the timer and when exacuted again if the start poit is set it then sets the end point.                                                                                                           |
| static void SetProgramStartPoint()                                                                                   | Sets the start point of the programs exacution and it sould only be exacuted once.                                                                                                                                                       |
| static double GetTimeSinceProgramStartPoint()                                                                        | Should get the time since the program started in seconds.                                                                                                                                                                                |
| static double GetTimeSinceLastTimersCreation()                                                                       | Get the time that has passed since the last timers creation.                                                                                                                                                                             |
| std::optional\<double\> GetTimeBetweenStartAndEnd(bool forceResult = false)                                          | Returns the time that has passed between the start and end points in sceond or returns nothing if start and end time points have not been called.                                                                                        |
| std::optional\<double\> GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult = false) | Used in physics simulations, this function is designed to figure out what the delta time should be for a given physics cycle in a given frame. It requires the given physics cycle as well as the desired delta time.                    |
| std::optional\<unsigned int\> GetDivisibleCount(double div, bool forceResult = false)                                | Used in physics simulations, this function can tell you how many time you will have to run the simulation per frame (useally it will be one). It will require you to enter desired delta time into the value div to get back the result. |
| double GetTimeSinceTimerCreation()                                                                                   | Returns the time that has passed between since the timers creation and now.                                                                                                                                                              |


<br>

## How it works overview<br>
The timer uses the std::chrono::time_point\<std::chrono::steady_clock\> for all timing calulation and std::chrono::system_clock and std::chrono::high_resolution_clock is not used at anypoint so there is no risk of invalid timing calulations should the user change there date or time mid play. The time between two points can be collected

The physics timeing calulations are also done with the help of cmath to floor the returned data from GetDivisibleCount as it floating point is not needed. And the best way to understand how the physics timing functions work is to imagine a buch of boxes of size div then we split up the timespan into sequments of size div and put them in the boxes (we also dont care if the last sequment is smaller) and after that the box with the the matching index is returned.

The optional utlity is also included to handle providing a result in the advent of an error.

<br>

## How to use it<br>
### How to create an update loop delta time <br>
There are may methord to this so this will only cover a very easy to implment one. 

	Timer masterTimer = Timer()
	float fps = 0

	while(true)
	{
		masterTimer.EndTimer();
		std::optional<double> delta = GetTimeBetweenStartAndEnd();
		masterTimer.StartTimer();

		if(delta.has_value() == true)
		{
			fps = 1000.0f/delta.value();
			Update(delta.value());
		}
	}

<br>

## Error handling<br>
If an a function could experience an error a optional will be used as the return type. optionals could contain no data so has_value should always be used on the optional to make sure it has a value and if it dosent then it is safe to say an error occoured.


<br>

## Importance<br>
This object is important to the project because it can be easilly refactored to work mutible diffrent platforms beyond the scope of a PC such as a playstation for example. It is desinged to be used in the main game loop to get the delta time between cycles but it can be used for other objectives as well such as getting the total time which is the time between the initialization point of the time and the current point.


<br>

## Reflection<br>
hh


<br>

## Refrences<br>
hh


<br>

>Class and document done by: kyle edwards, e017770n@student.staffs.ac.uk