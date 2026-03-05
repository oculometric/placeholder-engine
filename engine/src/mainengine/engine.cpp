#include <engine.h>
#include <graphics.h>
#include <logger.h>
#include <input.h>

#include "filesystem.h"
using namespace PEngine;

static Engine* engine = nullptr;

bool Engine::initEngineComponents()
{
	engine = new Engine();

	if (engine == nullptr)
	{
		std::cout << "Failed to create engine instance!" << '\n';
		return false;
	}

	if (!Logger::init())
	{
		return false;
	}

	if (!Filesystem::init())
	{
		return false;
	}

	if (!Filesystem::importDatabase("engine.pack"))
	{
		return false;
	}

	if (!RenderServer::init())
	{
		return false;
	}

	if (!Input::Init())
	{
		return false;
	}

	LOG_SUCCESS("Succeeded to Init Engine Components");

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
	Input::Destroy();

	RenderServer::destroy();

	Filesystem::destroy();

	Logger::destroy(); // This last please

	if (engine)
	{
		delete engine;
		engine = nullptr;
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
	{
		running = false;
		LOG_SUCCESS("Window Close Detected!");
	}
}



