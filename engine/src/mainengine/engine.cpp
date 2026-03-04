#include "engine.h"

bool PEngine::Engine::running = false;

bool PEngine::Engine::initEngineComponents()
{
	if (!Logger::init())
	{
		std::cout << "Logger Failed to Init" << '\n';
		throw std::exception();
	}

	Logger::logMessage(Logger::SUCCESS, "Logger Init Success");



	if (!RenderServer::init())
	{
		Logger::logMessage(Logger::HEAVY_ERROR, "Render Server Failed To Init");
		return false;
	}

	Logger::logMessage(Logger::SUCCESS, "Render Server Init Success");


	Logger::logMessage(Logger::SUCCESS, "Succeeded to Init Engine Components");

	return true;
}

void PEngine::Engine::run()
{
	running = true;

	while (running)
	{

		generalUpdate();

		physicsUpdate();

		render();
	}
}

void PEngine::Engine::exit()
{
	RenderServer::destroy();


	if (Logger::getInstance() != nullptr)
	{
		Logger::writeToLog();
	}
}

void PEngine::Engine::generalUpdate()
{
	// Put things that don't need to be in the physics loop here
}

void PEngine::Engine::physicsUpdate()
{
	// Put things that need to be physics ticked here
}

void PEngine::Engine::render()
{
	RenderServer::renderFrame();
}



