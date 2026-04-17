#include <logger.h>

#include <format>
#include <ctime>
#include <algorithm>
#include <filesystem>

using namespace PEngine;

static Logger* s_instance = nullptr;

Logger* Logger::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Logger();
	}
	return s_instance;
}

bool Logger::Init(bool createLogFile)
{
	if (GetInstance() == nullptr)
	{
		std::cout << "Logger Failed to Init" << '\n';
		return false; //initalises singleton
	}

	s_instance->m_useLogFile = createLogFile;

	if (createLogFile)
	{
		if (!CreateLogFile()) return false;
	}

	LOG_SUCCESS("Logger Init Success");
	return true;
}

static std::string MakeANSIColour(const int fgcol, const int bgcol)
{
	return "\033[" + std::to_string(fgcol + 30) + ';' + std::to_string(bgcol + 40) + 'm';
}

bool Logger::LogMessage(const LogIntensity messageSeverity, const std::string& message, const char* file, const char* function, size_t line, bool omitFromFile)
{
	std::string time = GetTime();
	std::string colour;
	std::string type;

	//adds an error warning if needed
	switch (messageSeverity)
	{
	case SUCCESS:
		colour = MakeANSIColour(6, 0); //blue
		type = "    INFO";
		break;

	case WARNING:
		colour = MakeANSIColour(63, 0); //yellow
		type = " WARNING";
		break;

	case ERROR:
		colour = MakeANSIColour(61, 0); //orange
		type = "   ERROR";
		break;

	case CRITICAL:
		colour = MakeANSIColour(1, 0); //red
		type = "   FATAL";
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

	if (s_instance->m_useLogFile && !omitFromFile && s_instance->m_logFile.is_open())
	{
		s_instance->m_logFile << time << ':' << type << ": " << message << '\n';

		s_instance->m_logFile.flush();
	}

	if (messageSeverity == CRITICAL)
	{
		//closes the log file if there's one in use
		if (s_instance->m_useLogFile)
		{
			s_instance->m_logFile.close(); //explicitly closes the log file before program crash. Ensures log file is up to date
		}
		
		throw std::exception();
	}

	return true;
}

bool Logger::CreateLogFile()
{
	try
	{
		if (!std::filesystem::is_directory("engine/logs"))
		{
			std::filesystem::create_directory("engine");
			std::filesystem::create_directory("engine/logs");
		}

		std::string filepath = "engine/logs/Log " + GetTime(true) + ".log";

		s_instance->m_logFile.open(filepath);

	}
	catch (std::exception e)
	{
		LOG_ERROR("Logger File Could Not Be Made Or Opened, Exception: " + std::string(e.what()));
		return false;
	}
	return true;
}


void Logger::Destroy()
{
	if (Logger::GetInstance() == nullptr)
	{
		std::cout << "Logger has already been shutdown! Did you mean to call destroy?" << '\n';
		return;
	}

	LOG_SUCCESS("(Hoping That) Logger Has Been Shut Down!");
	LOG_SUCCESS("Engine Has Been Shut Down!");

	if (s_instance->m_useLogFile)
	{
		s_instance->m_logFile.close();
	}
	

	delete s_instance;
	s_instance = nullptr;
}

std::string Logger::GetTime(bool returnDate)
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

