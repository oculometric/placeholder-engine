#include <logger.h>

#include <format>
#include <ctime>
#include <algorithm>
#include <filesystem>

using namespace PEngine;

static Logger* s_Instance = nullptr;

Logger* PEngine::Logger::getInstance()
{
	if (s_Instance == nullptr)
	{
		s_Instance = new Logger();
	}
	return s_Instance;
}

bool Logger::init()
{
	if (getInstance() == nullptr)
	{
		std::cout << "Logger Failed to Init" << '\n';
		return false; //initalises singleton
	}

	if (!createLogFile()) return false;

	LOG_SUCCESS("Logger Init Success");
	return true;
}

static std::string makeANSIColour(const int fgcol, const int bgcol)
{
	return "\033[" + std::to_string(fgcol + 30) + ';' + std::to_string(bgcol + 40) + 'm';
}


bool Logger::logMessage(const LogIntensity messageSeverity, const std::string& message, const char* file, const char* function, size_t line, bool omitFromFile
)
{
	std::string time = getTime();
	std::string colour;
	std::string type;

	//adds an error warning if needed
	switch (messageSeverity)
	{
	case SUCCESS:
		colour = makeANSIColour(6, 0); //blue
		type = "    INFO";
		break;

	case WARNING:
		colour = makeANSIColour(63, 0); //yellow
		type = " WARNING";
		break;

	case ERROR:
		colour = makeANSIColour(61, 0); //orange
		type = "   ERROR";
		break;

	case CRITICAL:
		colour = makeANSIColour(1, 0); //red
		type = "CRITICAL";
		break;

	default:
		LOG_WARNING("invalid message severity enum");
		// Empty
		break;
	}

	std::cout << time << ':' << colour << type << "\033[0m: " << message << "\n";
	if (messageSeverity != SUCCESS)
	{
		std::filesystem::path p = file;
		std::cout << "        (at '" << p.filename() << ":" << line << " in \'" << function << "\')\n";
	}

	if (!omitFromFile && s_Instance->LogFile.is_open())
	{
		s_Instance->LogFile << time << ':' << type << ": " << message << '\n';

		s_Instance->LogFile.flush();
	}

	if (messageSeverity == CRITICAL)
	{
		throw std::exception();
	}

	return true;
}

bool Logger::createLogFile()
{
	try
	{
		if (!std::filesystem::is_directory("engine/logs"))
		{
			std::filesystem::create_directory("engine");
			std::filesystem::create_directory("engine/logs");
		}

		std::string filepath = "engine/logs/Log " + getTime(true) + ".log";

		s_Instance->LogFile.open(filepath);
	}
	catch (std::exception e)
	{
		LOG_ERROR("Logger File Could Not Be Made Or Opened, Exception: " + std::string(e.what()));
		return false;
	}
	return true;
}


void Logger::destroy()
{
	if (Logger::getInstance() == nullptr)
	{
		std::cout << "Logger has already been shutdown! Did you mean to call destroy?" << '\n';
		return;
	}

	LOG_SUCCESS("(Hoping That) Logger Has Been Shut Down!");
	LOG_SUCCESS("Engine Has Been Shut Down!");

	s_Instance->LogFile.close();

	delete s_Instance;
	s_Instance = nullptr;
}

std::string Logger::getTime(bool returnDate)
{
	auto time_now = std::time(nullptr);
	tm time;
#if defined(_WIN32)
	(void)localtime_s(&time, &time_now);
#else
	auto tmp = localtime(&time_now);
	time = *tmp;
#endif
	// generating a timestamp for the output
	if (returnDate)
		return std::format("{:0>2}_{:0>2}_{:0>2} {:0>2}.{:0>2}.{:0>2}", time.tm_mday, time.tm_mon, time.tm_year - 100, time.tm_hour, time.tm_min, time.tm_sec);
	else
		return std::format("[{:0>2}:{:0>2}:{:0>2}]", time.tm_hour, time.tm_min, time.tm_sec);
}

