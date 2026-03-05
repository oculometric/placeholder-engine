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

	std::vector<std::string> messageVector; //holds all the messages current set to be writter to the log file

	std::ofstream LogFile;
	Logger() = default;
	static Logger* getInstance();
	static bool createLog();
	static std::string getTime(bool use_underscores = false);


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
	static bool logMessage(const LogIntensity messageSeverity, const std::string& message, const char* file = nullptr, const char* function = nullptr, size_t line = -1, bool omit_from_file = false);
	static void destroy();


};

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
