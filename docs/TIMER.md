
# namespace: Penguin; errorCodes: ErrorCodes_Class_Timer; class: Timer<br>

| class object | instantiable | basics | variant error handling | custom types |
|--------------|--------------|--------|------------------------|--------------|

## Contents (uses github MD parser)<br>
   o [Types](#Types)<br>
   o [Functions](#Functions)<br>
   o [How it works overview](#How-it-works-overview)<br>
   o [Usage examples](#Usage-examples)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create an update loop delta time](#How-to-create-an-update-loop-delta-time)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create an physics updater](#How-to-create-an-physics-updater)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create Timed Events](#How-to-create-Timed-Events)<br>
   o [Error handling](#Error-handling)<br>
   &#xa0;&#xa0;&#xa0;^ [Error codes](#error-codes)<br>
   &#xa0;&#xa0;&#xa0;^ [How to check for errors](#How-to-check-for-errors)<br>
   o [Testing check list](#Testing-check-list)<br>
   &#xa0;&#xa0;&#xa0;^ [! = very bad, ? = not good, + = good](#--very-bad---not-good---good)<br>
   &#xa0;&#xa0;&#xa0;^ [The code used to run the test can be found bellow:](#The-code-used-to-run-the-test-can-be-found-bellow)<br>
   o [Importance](#Importance)<br>
   o [Reflection 1.0.0](#Reflection-100)<br>
   o [Further reading](#Further-reading)<br>

<br>

## Types<br>
All types should be in Penguin if you needed to know.

| types                       | meaning                                                                                                                                                           |
|-----------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| enum ErrorCodes_Class_Timer | and enum contains all the possible errors the class Timer can have.                                                                                               |
| TimerReturnDouble           | A std::variant<double, ErrorCodes_Class_Timer>. which is a variant meaning it can carry data for the first template type or the second.                           |
| TimerReturnUnsignedInt      | A typedef wrapper for std::variant<unsigned int, ErrorCodes_Class_Timer>. which is a variant meaning it can carry data for the first template type or the second. |
| class Timer                 | The class object that contains all the time measurement logic you should need.                                                                                    |

## Functions<br>
| public Timer class definitions                                                                                 | what it dose                                                                                                                                                                                                                             |
|----------------------------------------------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| static void SetProgramStartPoint()                                                                             | Sets the start point of the programs execution and it should only be executed once.                                                                                                                                                      |
| static double GetTimeSinceProgramStartPoint()                                                                  | Should get the time since the program started in seconds.                                                                                                                                                                                |
| static TimerReturnDouble GetTimeSinceLastTimersCreation()                                                      | Get the time that has passed since the last timers creation.                                                                                                                                                                             |
| void StartTimer()                                                                                              | Sets the start point of the time being measured.                                                                                                                                                                                         |
| void EndTimer()                                                                                                | Sets the end point of the time being measured.                                                                                                                                                                                           |
| void FlipTimer()                                                                                               | On execution it sets the start point of the timer and when executed again if the start point is set it then sets the end point.                                                                                                          |
| TimerReturnDouble GetTimeBetweenStartAndEnd(bool forceResult = false)                                          | Returns the time that has passed between the start and end points in second or returns nothing if start and end time points have not been called.                                                                                        |
| TimerReturnDouble GetTimeBetweenStartAndEndDivisible(unsigned int index, double div, bool forceResult = false) | Used in physics simulations, this function is designed to figure out what the delta time should be for a given physics cycle in a given frame. It requires the given physics cycle as well as the desired delta time.                    |
| TimerReturnUnsignedInt GetDivisibleCount(double div, bool forceResult = false)                                 | Used in physics simulations, this function can tell you how many time you will have to run the simulation per frame (usually it will be one). It will require you to enter desired delta time into the value div to get back the result. |
| double GetTimeSinceTimerCreation()                                                                             | Returns the time that has passed between since the timers creation and now.                                                                                                                                                              |


<br>

## How it works overview<br>
The timer uses the std::chrono::time_point\<std::chrono::steady_clock\> for all timing calculations and std::chrono::system_clock and std::chrono::high_resolution_clock is not used at any point so there is no risk of invalid timing calculations should the user change there date or time mid play. The time between two points can be collected

The physics timing calculations are also done with the help of cmath to floor the returned data from GetDivisibleCount as it floating point is not needed. And the best way to understand how the physics timing functions work is to imagine a bunch of boxes of size div then we split up the timespan into segments of size div and put them in the boxes (we also don't care if the last segment is smaller) and after that the box with the the matching index is returned.

The variant utility is also included to handle providing an error code in the advent of an error and you can use std::get<double>() to get out the data you want from a variant if there is no error.


<br>

## Usage examples<br>
### How to create an update loop with delta time<br>
There are many methods to this and I'm sure you could create your own but if not this will only cover a very easy to implement one. The method bellow allows for time between frames and the time to finish and update to be tracked as one whole and it also tracks the FPS of the frames as well.

```
Timer masterTimer = Timer()
float fps = 0

while(true)
{
	masterTimer.EndTimer();
    PEngine::TimerReturnDouble delta = masterTimer.GetTimeBetweenStartAndEnd();
	masterTimer.StartTimer();

	if (std::holds_alternative<ErrorCodes_Class_Timer>(masterTimer) == false)
	{
		fps = 1000.0f/std::get<double>(delta);
		Update(&masterTimer, std::get<double>(delta));
	}
}
```


<br>

### How to create an physics updater<br>
The code bellow shows how a very basic physics update loop can be made. This loop dose not use threading or RK4 which ideally would be used for a professional physics system. Also in this example the function is the same update function as the one that gets called in the example above.

```
void Update(Timer* masterTimer, double delta)
{
	//some other stuff to update here

	PhysicsUpdate(masterTimer)

	//some other stuff to update here
}

void PhysicsUpdate(Timer* masterTimer)
{
	double maxDelta = 0.16;
	bool forceValueReturn = true;
	
	if (std::holds_alternative<ErrorCodes_Class_Timer>(masterTimer) == false)
	{
		for(unsigned int i = 0; i < std::get<unsigned int>(masterTimer->GetDivisibleCount(maxDelta, forceValueReturn)); i++)
		{
			PEngine::TimerReturnUnsignedInt delta = masterTimer->GetTimeBetweenStartAndEndDivisible(i, maxDelta, forceValueReturn);

			Physics::UpdateAllPhysicsObjects( std::get<double>(delta) );

		}
	}
}

```


<br>

### How to create Timed Events<br>
The code bellow is a very simplistic example of how to create a timed event, which is something that happens after a certain amount of time has elapsed. It is also worth noting that in engine you would ideally want triggerTime and TriggerEvent to be apart of some sort of class. Also in this example the function is the same update function as the one that gets called in the example at the top.

```
	double triggerTime = masterTimer.GetTimeSinceTimerCreation() +1.5

void Update(Timer* masterTimer, double delta)
{
	//some other stuff to update here

	if(masterTimer->GetTimeSinceTimerCreation() >= triggerTime && triggerTime > 0)
	{
		triggerTime = -1;

		TriggerEvent();
	}

	//some other stuff to update here
}
```


<br>

## Error handling<br>
### Error codes<br>
If an a function could experience an error a it will have a variant return type allowing it select between what it would ideally want to return and an error code supplied by ErrorCodes_Class_Timer. The error codes that exist for the timer can be found bellow.

| code                                         | meaning                                                                                                                                |
|----------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------|
| ErrorCodes_Class_Timer_Unknown               | you should not normally get this error but if you do it may be a debugging issue.                                                      |
| ErrorCodes_Class_Timer_TimeSpanInvalid       | Either the start point or end point were not set or the start point was set before the endpoint with force result being turned off.    |
| ErrorCodes_Class_Timer_DivisibleIndexInvalid | you used GetTimeBetweenStartAndEndDivisible(index, div) and provided it with an invalid index that goes beyond GetDivisibleCount(div). |
| ErrorCodes_Class_Timer_UnableToFindTimer     | attempted to use GetTimeSinceLastTimersCreation with no timer created or with the last timer created being destroyed                   |

### How to check for errors<br>
If the if statement bellow is equal to true when used in conjunction with TimerReturnDouble or TimerReturnUnsignedInt then that means there was no error likwise if it is false then there was an error.
To get the error that occurred use: std::get\<ErrorCodes_Class_Timer\>([VarNameHere]) on TimerReturnDouble or TimerReturnUnsignedInt.

```
if (std::holds_alternative<ErrorCodes_Class_Timer>([VarNameHere]) == false)
```


<br>

## Testing check list<br>
### ! = very bad, ? = not good, + = good<br>

 &#xa0;&#xa0;&#xa0;\? meets style guid standards; reason: some lines are over 80 charters long.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time between two points be measured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time points being measured be set.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time from the start of the program be measured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time from the start of the timers creation be measured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the results from the time measurement between two points be accessed in a way that is suitable for physics.<br>

 <br>

### The code used to run the test can be found bellow:<br>
```
#include <iostream>
#include <windows.h>

#include "timer.h"

int main()
{
    std::cout << "Hello World!\n";

    PEngine::Timer timerTest = PEngine::Timer();

    timerTest.StartTimer();

    Sleep(2000);

    timerTest.EndTimer();

    std::cout << std::get<double>(timerTest.GetTimeBetweenStartAndEnd()) << ", " << std::get<double>(PEngine::Timer::GetTimeSinceLastTimersCreation()) << ", " << PEngine::Timer::GetTimeSinceProgramStartPoint() << ", " << timerTest.GetTimeSinceTimerCreation() << "\n";
    std::cout << "\n";

    for (size_t i = 0; i < std::get<unsigned int>(timerTest.GetDivisibleCount(0.1f)); i++)
    {
        std::cout << i << ": " << std::get<double>(timerTest.GetTimeBetweenStartAndEndDivisible(i, 0.1f)) << "\n";
    }


    for (size_t i = 0; i < std::get<unsigned int>(timerTest.GetDivisibleCount(0.1f)) +1; i++)
    {
        PEngine::TimerReturnDouble returnedData = timerTest.GetTimeBetweenStartAndEndDivisible(i, 0.1f);

        if (std::holds_alternative<PEngine::ErrorCodes_Class_Timer>(returnedData) == false)
        {
            std::cout << i << ": " << std::get<double>(returnedData) << "\n";
        }
        else
        {
            std::cout << i << ": error: " << std::get<PEngine::ErrorCodes_Class_Timer>(returnedData) << "\n";
        }
    }

    timerTest.EndTimer();
    timerTest.StartTimer();

    PEngine::TimerReturnDouble returnedData = timerTest.GetTimeBetweenStartAndEnd();

    if (std::holds_alternative<PEngine::ErrorCodes_Class_Timer>(returnedData) == false)
    {
        std::cout << "err test" << ": " << std::get<double>(returnedData) << "\n";
    }
    else
    {
        std::cout << "err test" << ": error:" << std::get<PEngine::ErrorCodes_Class_Timer>(returnedData) << "\n";
    }

}
```


<br>

## Importance<br>
This object is important to the project because it can be easily refactored to work many different platforms beyond the scope of a PC such as a PlayStation for example. It is designed to be used in the main game loop to get the delta time between cycles but it can be used for other objectives as well such as getting the total time which is the time between the initialization point of the time and the current point.

<br>

## Reflection 1.0.0<br>
### What was developed<br>
The items that were developed and described in the bounds of this document where the timer class which is responsible for being able to measure the time between two points as well as measuring the time between the start point of the program and the present. And the error codes enum which is responsible for storing a human readable representation of all the errors that could occur in the timer class.


<br>

### How I feel about this<br>
I believe the timer class has accomplish its objectives very well as it has currently ticked off everything in the check list.


<br>

### Evaluration of work<br>
The timer class is full of comments in the header file explaining all these functions should a team member not bother reading this documentation, which is also clearly laid out and contains many example of usage, and the error codes are also human readable even in debugging and there is an error code for every possible error that can occur. There is also usage of typedef to avoid people having to type out long chains of charters. All of this provides great user experience and provides the user with the necessary tools to understand what went wrong if something did indeed go wrong.

The timer class also meets all the requirements of its check list and is able to return an accurate representation of the time that passed between two points however and it also capable of also returning that time in a way that will also be of use to the physics work. The documentation also shows everything other users should have access to with ease thanks to the contents section at the top and there examples as well as links to further reading making this document really useful to other users. 

The Timer class sadly can be hard to debug because of its usage of std::variant and it also the methods for checking if there is an error and getting the necessary data out if there isn't also isn't the cleanest. ForceResult can also be misused in a way that will lead to bad time measurement but it may be necessary for certain time based operations.


<br>

### Conclusion<br>
In Conclusion a lot of the work meets what is required of it but a lot of the logic related to issues could do with further improvement.


<br>

### Next steps<br>
Next I will ask the team if they are satisfied with this work and then I will ask if I can make a better class for handling errors or if there is something else they would like me to do because it is also a pain to get the error details out of a variant.


<br>

## Further reading<br>
   - [std::variant in C++ 17](https://www.geeksforgeeks.org/cpp/std-variant-in-cpp-17/)
   - [std::variant](https://en.cppreference.com/w/cpp/utility/variant.html) 
   - [\<chrono\>](https://cplusplus.com/reference/chrono/)
   - [Date and time library](https://en.cppreference.com/w/cpp/chrono.html)
   - [Fixing Your Timestep Slides](https://staffsuniversity.sharepoint.com/:p:/s/TheVault/EQbBV4IpwSRGt_GizK4Z1z4BuLTcCD3G8l7Wyn8KKOKmQw?e=3JcJ2V)
   - [Lecture 10 - Numerical Integration](https://staffsuniversity.sharepoint.com/:p:/s/TheVault/EV8bLdTJroZMsgfyvTjkK80BNgk5FcBmENYJnro3Rjg6zQ?e=6ZP0aA)
   - [Runge-Kutta Algorithm](https://www.myphysicslab.com/explain/runge-kutta-en.html)

<br>


>Class and document done by: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 02/03/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 05/03/2026.
