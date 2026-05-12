
# namespace: [Penguin]; [LogIntensity]; class(es): [Logger]

## Overview

| utility tool | not copyable | singleton | default constructor |

The logger uses std::filesystem to attach the message's file, line and function origin. The logger is guarenteed to be initalised and will throw an error if it fails to initalise. Messages are outputted to the terminals, and optionally to a log file. Log files are created per build. ANSI is used to colour the error in terminal logs for improved readability:

* SUCCESS - <span style='color: blue;'>**Blue**</span>: A non-error message confirming a proccess has completed.
* WARNING - <span style='color: yellow;'>**Yellow**</span>: An error message stating a minor bug has occured.
* ERROR - <span style='color: orange;'>**Orange**</span>: An error message stating an important error has occured and broken functionality. Error will not immediatly crash the program but requires attention.
* CRITICAL - <span style='color: red;'>**Red**</span>: An error message stating a major error has occured and is about to - or will - crash the program. Error should be investigated immediately.

All logs also include their time stamps. Log files are identified by the date and time the file was made. Log files can be found in '*...\out\build\x64-debug\engine\logs*'

## Types
All types should be in PEngine.

| Types                      | meaning                                                                                                                                                           |
|-----------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| *enum* LogIntensity                   | Enum containing all possible message types |
| *class* Logger                   | Class template containing logger methods and attributes |

## Functions<br>

| public Logger class definitions   | what it does                             
|-----------------------------------------------|---------------------------------------------|
| static bool Init(bool createLogFile = true)                | Initialises singleton and creates a log file. Should only be run once. Returns false if either setup fails. `createLogFile` states if a log file should be supplied and written to by the logger.   |
| static bool getInstance()                 | Returns a reference to the current singleton instance. Creates a new instance if no current singleton exists.     |
| static bool logMessage(const LogIntensity messageSeverity, const std::string& message, const char* file = nullptr, const char* function = nullptr, size_t line = -1, bool omitFromFile = false)                 | Creates a formatted log message to output to terminals and to the current log file. Throws an exception if the given message is marked "CRITICAL". Users can choose if the logged message is written to the log file.    |
| static bool createLogFile()                 | Creates a new log file in the log folder. All logged messages will now be written to the created file. Logs a CRITICAL error if the file cannot be created.     |
| static bool getTime(bool returnDate = false)                 | Returns the current datetime. Users can specify if the function should return date and time, or only time.      |
| static bool makeANSIColour()                 | Utility function that returns an ANSI colour string. Users can specificy text foreground and background colour.    |
| static bool destroy()                 | Nulls the singleton reference and logs a final shutdown message to the log file. Closes said file and shutting down the logger.     |
<br>

| private Logger class definitions   | what it does                             
|-----------------------------------------------|---------------------------------------------|
| static bool getInstance()                 | Returns a reference to the current singleton instance. Creates a new instance if no current singleton exists.     |
| static bool createLogFile()                 | Creates a new log file in the log folder. All logged messages will now be written to the created file. Logs a CRITICAL error if the file cannot be created.     |
| static bool getTime(bool returnDate = false)                 | Returns the current datetime. Users can specify if the function should return date and time, or only time.      |
<br>

## Macros

| Logger macro name  |     definition               | what it does                            |             
|--------------------|------------------------------|-----------------------------------------|
| LOG_SUCCESS(msg) | Logger::logMessage(Logger::SUCCESS, msg)   | Shortcut to log a success message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_WARNING(msg) | Logger::logMessage(Logger::WARNING, msg)   | Shortcut to log a warning error message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_ERROR(msg) | Logger::logMessage(Logger::ERROR, msg)   | Shortcut to log a standard error message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |
| LOG_CRITICAL(msg) | Logger::logMessage(Logger::CRITICAL, msg)   | Shortcut to log a critical message. Non Win32 platforms use \_\_PRETTY_FUNCTION__ instead of \_\_FUNCSIG__.  |

## Samples

To log a message, call the log macro of the desired intensity.
```
LOG_SUCCESS("Message has been logged");
```

## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [04.03.2026] Version 1.0.0      | The basic logger was created and message severity can be specified as an enum argument. Logged messages output to the terminal.	  |
| [04.03.2026] Version 1.1.0      | Logged messages can now be outputted to a log file. Messages are cashed and only written to a log file when *writeLog()* is called. In accordance with industry standards [^1], log file names now include the date and time they were created.     			  |
| [04.03.2026] Version 1.2.0      | LOG macros were introduced as shortcuts to log messages, improving accessibility. See '*MACROS*' for macro definitions. *writeLog()* was depriciated as messages are now written to log files in *logMessage()* (if requested). Log files are now created for every build. All logged messages are immediately written to the output log file (if log file output is desired). This ensures that logged messages can be viewed even if the program crashes. Previous implimentations only writing cached messages manually would produce an empty log if the program crashed or the logger recieved a CRITICAL error, which paused execution before *writeLog()* was called.|
| [05.03.2026] Version 1.3.0      | In accordance with industry standard loggers used in companies such as Housing Plus Group (current workplace), logged error messages now have their file, line and function origin attatched to the outputted message. This makes errors easier to understand and recreate.        			  |
| [12.03.2026] Version 1.3.1      | Log files now close before an exception is thrown for a CRITICAL error. Ensures the final log file is saved and available for OSs such as Linux/SteamOS (which do not allow users to view a log file that has been left open by an application).        			  |
| [12.03.2026] Version 1.3.2      | At the request of Cassette, a toggle was added to specify if a log file should be created by the logger. `Init()` has been refactored to `Init(bool createLogFile = true)`, which also populates `m_useLogFile`. `m_useLogFile` specifies if log file operations (such as opening and storing a reference to a new log file, or attempting to write to one) should be run.

## Reflective Writing

Being a simple utility function, there may not be much to improve upon. Further developements could include increasing the amount of user customisation. This includes allowing them to toggle if error locations should be added to the log message. Additionally, it may be helpful to allow developers to specify the naming scheme used for log files.

## Relevant Sources

[^1]: Housing Plus Group (2025)
>Class and document done by: Kal Ansah, a018073n@student.staffs.ac.uk | First created: 05/03/2026 Last updated: 12/03/2026.