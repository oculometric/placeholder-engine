#pragma once

#include <string>
#include <fstream>
#include <vector>
#include <iostream>
#include <filesystem>
#include <common.h>

namespace PEngine
{

class Logger
{

public:
	enum LogIntensity : uint8_t
	{
		SUCCESS,
		WARNING,
		ERROR,
		CRITICAL
	};

	DELETE_COPY_AND_MOVE(Logger);

	static bool Init(bool createLogFile = true);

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
	static bool LogMessage(const LogIntensity messageSeverity, const std::string& message, const char* file = nullptr, 
		const char* function = nullptr, size_t line = -1, bool omitFromFile = false); 

	static void Destroy();
	
private:
	Logger() = default;
	static Logger* GetInstance();

	/*!
	 * @summary Creates and opens a new log file to write to (new file is created per run)
	 * @return bool stating if a log file was successfully created
	 */
	static bool CreateLogFile();

	/*!
	 * @summary Generates a string containing the current date and/or time
	 * @param returnDate states if the returned string should include the date (formatted with _ instead of :)
	 * @return the formatted datetime string
	 */
	static std::string GetTime(bool returnDate = false);

	bool m_useLogFile; //states if there should be a log file
	std::ofstream m_logFile;

};

//Logger Macors
#define LOG_SUCCESS(msg) Logger::LogMessage(Logger::SUCCESS, msg)
#if defined(_WIN32)
#define LOG_WARNING(msg) Logger::LogMessage(Logger::WARNING, msg, __FILE__, __FUNCSIG__, __LINE__)
#define LOG_ERROR(msg) Logger::LogMessage(Logger::ERROR, msg, __FILE__, __FUNCSIG__, __LINE__)
#define LOG_CRITICAL(msg) Logger::LogMessage(Logger::CRITICAL, msg, __FILE__, __FUNCSIG__, __LINE__)
#else
#define LOG_WARNING(msg) Logger::LogMessage(Logger::WARNING, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#define LOG_ERROR(msg) Logger::LogMessage(Logger::ERROR, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#define LOG_CRITICAL(msg) Logger::LogMessage(Logger::CRITICAL, msg, __FILE__, __PRETTY_FUNCTION__, __LINE__)
#endif

}
