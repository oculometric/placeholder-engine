#include <engine.h>
#include <graphics.h>
#include <logger.h>

using namespace PEngine;

static Engine* engine = nullptr;

bool Engine::initEngineComponents()
{
	engine = new Engine();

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

void Engine::run()
{
	engine->running = true;

	while (engine->running)
	{
		engine->generalUpdate();

		engine->physicsUpdate();

		engine->render();
	}
}

void Engine::exit()
{
	RenderServer::destroy();


	if (Logger::getInstance() != nullptr)
	{
		Logger::writeToLog();
	}
}

void Engine::generalUpdate()
{
	// Put things that don't need to be in the physics loop here
}

void Engine::physicsUpdate()
{
	// Put things that need to be physics ticked here
}

void Engine::render()
{
	RenderServer::renderFrame();
	if (RenderServer::shouldWindowClose())
		running = false;
}



