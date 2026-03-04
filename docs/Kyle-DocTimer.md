
# namespace: PEngine; errorCodes: ErrorCodes_Class_Timer; class: Timer<br>

| class object | instantiable | basics | variant error handling |
|--------------|--------------|--------|------------------------|

## Contents (uses github MD parser)<br>
   o [Functions](#Functions)<br>
   o [How it works overview](#How-it-works-overview)<br>
   o [Usage examples](#Usage-examples)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create an update loop delta time](#How-to-create-an-update-loop-delta-time)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create an physics updater](#How-to-create-an-physics-updater)<br>
   &#xa0;&#xa0;&#xa0;^ [How to create Timed Events](#How-to-create-Timed-Events)<br>
   o [Error handling](#Error-handling)<br>
   o [Testing check list](#Testing-check-list)<br>
   &#xa0;&#xa0;&#xa0;^ [! = very bad, ? = not good, + = good](#!-=-very-bad,-?-=-not-good,-+-=-good)<br>
   &#xa0;&#xa0;&#xa0;^ [The code used to run the test can be found bellow:](#The-code-used-to-run-the-test-can-be-found-bellow:)<br>
   o [Importance](#Importance)<br>
   o [Reflection](#Reflection)<br>
   &#xa0;&#xa0;&#xa0;^ [What was developed](#What-was-developed)<br>
   &#xa0;&#xa0;&#xa0;^ [How I feel about this](#How-I-feel-about-this)<br>
   &#xa0;&#xa0;&#xa0;^ [Evaluration of work](#Evaluration-of-work)<br>
   &#xa0;&#xa0;&#xa0;^ [Analysis of work](#Analysis-of-work)<br>
   &#xa0;&#xa0;&#xa0;^ [Conclusion](#Conclusion)<br>
   &#xa0;&#xa0;&#xa0;^ [Improvment plan](#Improvment-plan)<br>
   o [Further reading](#Further-reading)<br>

## Functions<br>
| public definitions                                                                                                   | what it dose                                                                                                                                                                                                                             |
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

## Usage examples<br>
### How to create an update loop with delta time<br>
There are may methord to this and im sure you could create your own burt if not this will only cover a very easy to implment one. The method bellow allows for time between frames and the time to finish and update to be tracked as one whole and it also tracks the FPS of the frames as well.

```
Timer masterTimer = Timer()
float fps = 0

while(true)
{
	masterTimer.EndTimer();
	std::optional<double> delta = masterTimer.GetTimeBetweenStartAndEnd();
	masterTimer.StartTimer();

	if(delta.has_value() == true)
	{
		fps = 1000.0f/delta.value();
		Update(&masterTimer, delta.value());
	}
}
```


<br>

### How to create an physics updater<br>
The code bellow shows how a very basic physics update loop can be made. This loop dose not use threading or RK4 which idealy would be used for a professional physics system. Also in this example the function is the same update function as the one that gets called in the example above.

```
void Update(Timer* masterTimer, double delta)
{
	//some other stuff to update here

	PhysicsUpdate(masterTimer)

	//some other stuff to update here
}

void PhysicsUpdate(Timer* masterTimer)
{
	std::optional<double> isValid = masterTimer->GetTimeBetweenStartAndEnd();
	double maxDelta = 0.16;
	bool forceValueReturn = true;
	
	if(isValid.value() == true)
	{
		for(unsigned int i = 0; i < masterTimer->GetDivisibleCount(maxDelta, forceValueReturn).value(); i++)
		{
			std::optional<double> delta = masterTimer->GetTimeBetweenStartAndEndDivisible(i, maxDelta, forceValueReturn);

			Physics::UpdateAllPhysicsObjects( delta.value() );

		}
	}
}

```


<br>

### How to create Timed Events<br>
The code bellow is a very simplistic example of how to create a timed event, which is something that happens after a certain amount of time has elapsed. It is also woth noting that in engine you would idearly want triggerTime and TriggerEvent to be apart of some sort of class. Also in this example the function is the same update function as the one that gets called in the example at the top.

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
If an a function could experience an error a it will have a variant return type allowing it select between what it would idearly want to return and an error code supplyed by ErrorCodes_Class_Timer. The error codes that exist for the timer can be found bellow.


ErrorCodes_Class_Timer_Unknown
ErrorCodes_Class_Timer_TimeSpanInvalid
ErrorCodes_Class_Timer_DivisibleIndexInvalid
ErrorCodes_Class_Timer_UnableToFindTimer, 

<br>

## Testing check list<br>
### ! = very bad, ? = not good, + = good<br>

 &#xa0;&#xa0;&#xa0;\? meets style guid standards; reason: some lines are over 80 charters long.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time between two points be mesured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time points being mesured be set.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time from the start of the program be mesured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the time from the start of the timers creation be mesured.<br>
 &#xa0;&#xa0;&#xa0;\+ can the results from the time mesurement between two points be accessed in a way that is suitable for physics.<br>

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
}
```

<br>

## Importance<br>
This object is important to the project because it can be easilly refactored to work mutible diffrent platforms beyond the scope of a PC such as a playstation for example. It is desinged to be used in the main game loop to get the delta time between cycles but it can be used for other objectives as well such as getting the total time which is the time between the initialization point of the time and the current point.


<br>

## Reflection<br>
### What was developed<br>
The items that were developed and described in the bounds of this document 

### How I feel about this<br>

### Evaluration of work<br>

### Analysis of work<br>

### Conclusion<br>

### Improvment plan<br>


<br>

## Further reading<br>
   - [std\:\:optional](https://en.cppreference.com/w/cpp/utility/optional.html)
   - [\<chrono\>](https://cplusplus.com/reference/chrono/)
   - [Date and time library](https://en.cppreference.com/w/cpp/chrono.html)
   - [Fixing Your Timestep Slides](https://staffsuniversity.sharepoint.com/:p:/s/TheVault/EQbBV4IpwSRGt_GizK4Z1z4BuLTcCD3G8l7Wyn8KKOKmQw?e=3JcJ2V)
   - [Lecture 10 - Numerical Integration](https://staffsuniversity.sharepoint.com/:p:/s/TheVault/EV8bLdTJroZMsgfyvTjkK80BNgk5FcBmENYJnro3Rjg6zQ?e=6ZP0aA)
   - [Runge-Kutta Algorithm](https://www.myphysicslab.com/explain/runge-kutta-en.html)

<br>

>Class and document done by: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 02/03/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 04/03/2026.