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

		static std::vector<std::string> messageVector; //holds all the messages current set to be writter to the log file
		static Logger* pInstance;

		Logger() = default;

	public:

		enum LogIntensity : std::uint8_t
		{
			SUCCESS,
			LIGHT_ERROR,
			MEDIUM_ERROR,
			HEAVY_ERROR
		};

		// Light Error -> Can Run with minor issues
		// Medium Error -> Can Run but is tweaking out
		// Heavy Error -> Crash
		//[TODO:MAKE SURE TO ADD THIS TO DOCUMENTATION]

		Logger(const Logger& obj) = delete; //deletes the copy constructor

		static Logger* getInstance();
		static bool init();
		static bool logMessage(const LogIntensity messageSeverity, const std::string& message);
		static void writeToLog();
	};
}
