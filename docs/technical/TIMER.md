
# namespace: PEngine; class: Timer<br>

## How it works overview<br>
| class object | basics | custom types | copyable and moveable | instantiable |
|--------------|--------|--------------|-----------------------|--------------|

The timer uses the std::chrono::time_point\<std::chrono::steady_clock\> for all timing calculations and std::chrono::system_clock and std::chrono::high_resolution_clock is not used at any point so there is no risk of invalid timing calculations should the user change there date or time mid play. The time between two points can be collected

The physics timing calculations are also done with the help of cmath to floor the returned data from GetDivisibleCount as it floating point is not needed. And the best way to understand how the physics timing functions work is to imagine a bunch of boxes of size div then we split up the timespan into segments of size div and put them in the boxes (we also don't care if the last segment is smaller) and after that the box with the the matching index is returned.

<br>

## Functions<br>
| public Timer class definitions                                            | what it dose                                                                                                                                                                                                                             |
|---------------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| static void SetProgramStartPoint()                                        | Sets the start point of the programs execution and it should only be executed once.                                                                                                                                                      |
| static double GetTimeSinceProgramStartPoint()                             | Should get the time since the program started in seconds.                                                                                                                                                                                |
| static TimerReturnDouble GetTimeSinceLastTimersCreation()                 | Get the time that has passed since the last timers creation.                                                                                                                                                                             |
| void StartTimer()                                                         | Sets the start point of the time being measured.                                                                                                                                                                                         |
| void EndTimer()                                                           | Sets the end point of the time being measured.                                                                                                                                                                                           |
| void FlipTimer()                                                          | On execution it sets the start point of the timer and when executed again if the start point is set it then sets the end point.                                                                                                          |
| double GetTimeBetweenStartAndEnd()                                        | Returns the time that has passed between the start and end points in second.                                                                                                                                                             |
| double GetTimeBetweenStartAndEndDivisible(unsigned int index, double div) | Used in physics simulations, this function is designed to figure out what the delta time should be for a given physics cycle in a given frame. It requires the given physics cycle as well as the desired delta time.                    |
| unsigned int GetDivisibleCount(double div)                                | Used in physics simulations, this function can tell you how many time you will have to run the simulation per frame (usually it will be one). It will require you to enter desired delta time into the value div to get back the result. |
| double GetTimeSinceTimerCreation()                                        | Returns the time that has passed between since the timers creation and now.                                                                                                                                                              |


<br>

>document done by: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 02/03/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 11/03/2026.