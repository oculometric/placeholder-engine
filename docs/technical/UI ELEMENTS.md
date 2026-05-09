
# namespace: [Penguin]; class(es): [UI ]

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
| *enum* Colour                   | Default RGB colour options |
| *enum* BoxAlignmentVertical      | Types of vertical alignments  |
| *enum* BoxAlignmentHorizontal      | Types of horizontal alignments  |
| *enum* ColourState               | Types of states UI elements can be in (to signal colour transitions)  |
| *enum* ButtonEventTypes      | Default button event types  |
| *enum* PositionTypes      | Types of position offsets  |
| *enum* AlignmentTypes      | Types of position alignments  |
| *enum* ColourState               | Types of states UI elements can be in (to signal colour transitions)  |
| *enum* ButtonEventTypes      | Default button event types  |
| *enum* PositionTypes      | Types of position offsets  |
| *class* Dispatcher                   | Default event dispatcher for buttons|
| *class* ButtonEvent                   | Default event for buttons|
| *class* BoxTransformComponent       | Stores and manages a 2D rect transform component and it's position data |
| *class* CanvasComponent                   | Manages a billboard used to encapsulate UI elements and provides a Cartesian coordinate-driven plane|
| *class* Dispatcher                   | Default event dispatcher for buttons|
| *class* UIElement                   | Virtual class to be inherited by UI components|
| *class* TextComponent       | Customises and manages text rendered to the screen |
| *class* ImagesComponent                   | Customises and manages images rendered to the screen|
| *class* IconComponent                   | Customises and manages icons rendered to the screen|
| *class* ButtonComponent                   | Customises and manages buttons rendered to the screen|
| *class* CheckboxComponent       | Customises and manages checkboxes rendered to the screen |
| *class* ImageTemplate                   | Contains parameters for a pre-made style given to deserialised images|
| *class* TextTemplate                   | Contains parameters for a pre-made style given to deserialised text|
| *class* IconTemplate                   | Contains parameters for a pre-made style given to deserialised icons|
| *class* FlowData                   | Contains parameters to auto-position and offset deserialised elements|
| *class* UILoader                   | Deserialises style templates and UI element component data from JSON files |
| *class* IconTranslator                   | Translates UI icons and input control schemes depending on the current platform |

## Functions<br>

| public Logger class definitions   | what it does                             
|-----------------------------------------------|---------------------------------------------|
| static bool init()                 | Initialises singleton and creates a log file. Should only be run once. Returns false if either setup fails.    |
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

## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [04.03.2026] Version 1.0.0      | The basic logger was created and message severity can be specified as an enum argument. Logged messages output to the terminal.	  |
| [04.03.2026] Version 1.0.1      | Logged messages can now be outputted to a log file. Messages are cashed and only written to a log file when *writeLog()* is called. In accordance with industry standards, log file names now include the date and time they were created.     			  |
| [04.03.2026] Version 1.1.0      | LOG macros were introduced as shortcuts to log messages, improving accessibility. See '*MACROS*' for macro definitions. *writeLog()* was depriciated as messages are now written to log files in *logMessage()* (if requested). Log files are now created for every build. All logged messages are immediately written to the output log file (if log file output is desired). This ensures that logged messages can be viewed even if the program crashes. Previous implimentations only writing cached messages manually would produce an empty log if the program crashed or the logger recieved a CRITICAL error, which paused execution before *writeLog()* was called.|
| [05.03.2026] Version 1.1.1      | In accordance with industry standard loggers used in companies such as Housing Plus Group (current workplace), logged error messages now have their file, line and function origin attatched to the outputted message. This makes errors easier to understand and recreate.        			  |
| [12.03.2026] Version 1.1.2      | Log files now close before an exception is thrown for a CRITICAL error. Ensures the final log file is saved and available for OSs such as Linux/SteamOS (which do not  not allow users to view an open log file).        			  |

## Relevant Sources
List of sources/materials used

>Class and document done by: Kal Ansah, a018073n@student.staffs.ac.uk | First created: 05/03/2026 Last updated: 12/03/2026.