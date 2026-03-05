#pragma once
#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <filesystem>

namespace PEngine
{

class Logger
{
private:
	std::ofstream LogFile;

public:
	enum LogIntensity : std::uint8_t
	{
		SUCCESS,
		WARNING,
		ERROR,
		CRITICAL
	};

	// Light Error -> Can Run with minor issues
	// Medium Error -> Can Run but is tweaking out
	// Heavy Error -> Crash
	//[TODO:MAKE SURE TO ADD THIS TO DOCUMENTATION]

	Logger(const Logger& obj) = delete; //deletes the copy constructor

	static bool init();

	/*!
	 * @summary Logs a message to a log file and to the terminal
  *      @param	messageSeverity type of message logged
  *      @param message message to log
  *      @param file origin file
  *      @param function origin function
  *      @param line origin line
  *      @param omitFromFile states wheither to not include message in log file
  *      @return bool stating if message was successfully logged
	 */
	static bool logMessage(const LogIntensity messageSeverity, const std::string& message, const char* file = nullptr, 
		const char* function = nullptr, size_t line = -1, bool omitFromFile = false); 

	static void destroy();
	
private:
	Logger() = default;
	static Logger* getInstance();

	/*!
	 * @summary Creates and opens a new log file to write to (new file is created per run)
  *      @return bool stating if a log file was successfully created
	 */
	static bool createLog();

	static std::string getTime(bool use_underscores = false);

};

//Logger Macors
#define LOG_SUCCESS(msg) Logger::logMessage(Logger::SUCCESS, msg)
#if defined(_WIN32)
#define LOG_WARNING(msg) Logger::logMessage(Logger::WARNING, msg, __FILE__, __FUNCSIG__, __LINE__)
#define LOG_ERROR(msg) Logger::logMessage(Logger::ERROR, msg, __FILE__, __FUNCSIG__, __LINE__)
#define LOG_CRITICAL(msg) Logger::logMessage(Logger::CRITICAL, msg, __FILE__, __FUNCSIG__, __LINE__)
#else
#define LOG_WARNING(msg) Logger::logMessage(Logger::WARNING, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#define LOG_ERROR(msg) Logger::logMessage(Logger::ERROR, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#define LOG_CRITICAL(msg) Logger::logMessage(Logger::CRITICAL, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#endif

}
