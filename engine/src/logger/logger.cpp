#include "logger.h"



PEngine::Logger* PEngine::Logger::pInstance = nullptr;
 std::vector<std::string> PEngine::Logger::messageVector;

///<summary>
/// Returns the current singleton instance
///</summary>
///<return> Logger Singleton Pointer </return>
PEngine::Logger* PEngine::Logger::getInstance()
{
	if (pInstance == nullptr)
	{
		pInstance = new Logger();
	}
	return pInstance;
}

bool PEngine::Logger::init()
{
	if (getInstance() == nullptr) return false; //initalises singleton

	return true;
}

///<summary>
/// Log a basic error.
///</summary>
bool PEngine::Logger::logMessage(const LogIntensity messageSeverity, const std::string& message)
{
	std::string messageToOutput;

	//adds an error warning if needed
	switch (messageSeverity)
	{
	case SUCCESS:
		break;

	case LIGHT_ERROR:
		messageToOutput += "LIGHT ERROR: ";
		break;

	case MEDIUM_ERROR:
		messageToOutput += "MEDIUM ERROR: ";
		break;

	case HEAVY_ERROR:
		messageToOutput += "HEAVY ERROR: ";
		break;

	default:
		// Empty
		break;
	}

	messageToOutput += message + '\n'; //adds the main message to the output

	std::cout << messageToOutput << '\n';

	messageVector.emplace_back(messageToOutput); //adds the message to the output vector
	//WriteToLog(messageToOutput);

	if (messageSeverity == HEAVY_ERROR)
	{
		writeToLog();
		throw std::exception();
	}

	return true;
}

////<summary>
/// Writes a give message to the log file and outputs to console
///</summary>
void PEngine::Logger::writeToLog()
{
	//TODO: LOG NUMBERING, New log overwrites the previous logs, need to get a new log number and use that.
	std::filesystem::path filepath = std::string("engine/logs/Log.txt");

	if (!std::filesystem::is_directory(filepath.parent_path()))
	{
		std::filesystem::create_directory("engine/logs");
	}

	std::ofstream LogFile(filepath.string(), std::ios::out);

	//writes all messages to log file
	for (const auto& loggedMessage : messageVector)
	{
		LogFile << loggedMessage;
	}

	LogFile.close();
}

