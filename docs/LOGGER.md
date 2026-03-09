
# namespace: [Penguin]; [LogIntensity]; class(es): [Logger]<br>

| utility tool | not copyable | singleton | default constructor |
|--------------|--------------|-----------|---------------------|

## Contents (uses github MD parser)<br>
   o [Types](#Types)<br>
   o [Functions](#Functions)<br>
   o [Variables](#Variables)<br>
   o [How it works overview](#How-it-works-overview)<br>
   o [Usage examples](#Usage-examples)<br>
   o [Error handling](#Error-handling)<br>
   o [Testing check list](#Testing-check-list)<br>
   &#xa0;&#xa0;&#xa0;^ [! = very bad, ? = not good, + = good](#--very-bad---not-good---good)<br>
   &#xa0;&#xa0;&#xa0;^ [The code used to run the test can be found bellow:](#The-code-used-to-run-the-test-can-be-found-bellow)<br>
   o [Importance](#Importance)<br>
   o [Reflection 1.0.0](#Reflection-100)<br>
   o [Further reading](#Further-reading)<br>

<br>

## Types<br>
All types should be in PEngine if you needed to know.

| types                       | meaning                                                                                                                                                           |
|-----------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| *enum* LogIntensity                   | Enum containing all possible message types |
| *class* Logger                   | Class template containing logger methods and attributes |


## Functions<br>

| public Logger class definitions   | what it does                             
|-----------------------------------------------|---------------------------------------------|
| static bool init()                 | Initialises singleton and creates a log file. Should only be run once. Returns false if either setup fails.    |
| static bool getInstance()                 | Returns a reference to the current singleton instance. Creates a new instance if no current singleton exists.     |
| static bool logMessage(const LogIntensity messageSeverity, const std::string& message, const char* file = nullptr, const char* function = nullptr, size_t line = -1, bool omitFromFile = false)                 | Creates a formatted log message to output to terminals and to the current log file. Throws an exception if the given message is marked "CRITICAL". Users can choose if the logged message is written to the log file.    |
| static bool createLogFile()                 | Creates a new log file in the log folder. All logged messages will now be written to the created file. Logs a CRITICAL error if the file cannot be created.     |
| static bool getTime(bool returnDate = false)                 | Returns the current data time. Users can specify if the function should return date and time, or only time.      |
| static bool makeANSIColour()                 | Utility function that returns an ANSI colour string. Users can specificy text foreground and background colour.    |
| static bool destroy()                 | Nulls the singleton reference and logs a final shutdown message to the log file. Closes said file and shutting down the logger.     |
<br>

## Macros<br>

| Logger macro name  |     definition               | what it does                            |             
|--------------------|------------------------------|-----------------------------------------|
| LOG_SUCCESS(msg) | Logger::logMessage(Logger::SUCCESS, msg)   | Shortcut to log a success message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_WARNING(msg) | Logger::logMessage(Logger::WARNING, msg)   | Shortcut to log a warning error message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_ERROR(msg) | Logger::logMessage(Logger::ERROR, msg)   | Shortcut to log a standard error message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_CRITICAL(msg) | Logger::logMessage(Logger::CRITICAL, msg)   | Shortcut to log a critical message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
<br>

## How it works overview<br>
An overview of how it works and what it needs to work here

The logger uses std::filesystem to attach the message's file, line and function origin. The logger is guarenteed to be initalised and will throw an error if it fails to initalise. Messages are outputted to the terminals, and optionally to a log file. Log files are created per build. ANSI is used to colour the error in terminal logs for improved readability:

* SUCCESS - <span style='color: blue;'>**Blue**</span>: A non-error message confirming a proccess has completed.
* WARNING - <span style='color: yellow;'>**Yellow**</span>: An error message stating a minor bug has occured.
* ERROR - <span style='color: orange;'>**Orange**</span>: An error message stating an important error has occured and broken functionality. Error will not immediatly crash the program but requires attention.
* CRITICAL - <span style='color: red;'>**Red**</span>: An error message stating a major error has occured and is about to - or will - crash the program. Error should be investigated immediately.

All logs also include their time stamps. Log files are identified by the date and time the file was made. Log files can be found in '*...\out\build\x64-debug\engine\logs*'
<br>

## Usage examples<br>
### Logging a message<br>
Messages can be logged by calling a LOG macro of the desired severity. See '*How it works overview*' for message severity critera. Messages should be in string format.

```
bool var = true;

if (var == false)
{
   LOG_WARNING("Var is false."); //a warning error is now logged to the terminal and output log file
}
```

CRITICAL errors should be used spariningly as logging it will throw an exception and halt the program.
<br>

## Testing check list<br>
### ! = very bad, ? = not good, + = good<br>

The list of test your code passes

 <br>

### The code used to run the test can be found bellow:<br>
Code which can be used to test if your code functions

<br>

## Importance<br>

The logger provides a standardised way to output to terminals along with an offline record for 3rd party review. It enfources a common message format and clarifies the severity of issues based on unified aggrement of error severity. Use of a singleton allows the logger to be used by any class while in a guarenteed, consistent state.
<br>

## Version 1.0.0<br>

The basic logger was created and message severity can be specified as an enum argument. Logged messages output to the terminal.

### Version 1.0.1<br>

Logged messages can now be outputted to a log file. Messages are cashed and only written to a log file when *writeLog()* is called.

## Version 1.1.0<br>

LOG macros were introduced as shortcuts to log messages, improving accessibility. See '*MACROS*' for macro definitions. *writeLog()* was depriciated as messages are now written to log files in *logMessage()* (if requested). Log files are now created for every build. All logged messages are immediately written to the output log file (if log file output is desired). This ensures that logged messages can be viewed even if the program crashes. Previous implimentations only writing cached messages manually would produce an empty log if the program crashed or the logger recieved a CRITICAL error, which paused execution before *writeLog()* was called.

### Version 1.1.1<br>

In accordance with industry standard loggers used in companies such as Housing Plus Group (current workplace), logged error messages now have their file, line and function origin attatched to the outputted message. This makes errors easier to understand and recreate.

<br>

### Next steps<br>

Further features can be requested. There are no futures currently being developed as the logger's status as a utility singleton means it should be simple in nature.

<br>

## Further reading<br>
Bullet point list with links to external sources which can help with understanding for how your code works (ie ccprefrence links to what you standered libarys your useing or sigraph links to how certain things like phsics work)

<br>


>Class and document done by: Kal Ansah, a018073n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 05/03/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 05/03/2026.