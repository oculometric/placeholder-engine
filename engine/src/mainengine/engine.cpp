#include <PEngine.h>
#include <glfw/glfw3.h>

using namespace PEngine;

static Engine* s_Engine = nullptr;

bool Engine::InitEngineComponents()
{
	s_Engine = new Engine();

	if (s_Engine == nullptr)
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

void Engine::Run(std::function<void()> generalUpdateFunction)
{
	s_Engine->running = true;

	while (s_Engine->running)
	{
		s_Engine->GeneralUpdate(generalUpdateFunction);

		s_Engine->PhysicsUpdate();

		s_Engine->Render();
	}
}

void Engine::Quit()
{
	s_Engine->running = false;
}

void Engine::Cleanup()
{
	Input::Destroy();

	RenderServer::destroy();

	Filesystem::destroy();

	Logger::destroy(); // This last please

	if (s_Engine)
	{
		delete s_Engine;
		s_Engine = nullptr;
	}
}

void Engine::GeneralUpdate(std::function<void()> generalUpdateFunction)
{
	glfwPollEvents();

	generalUpdateFunction();

	// Put things that don't need to be in the physics loop here
}

void Engine::PhysicsUpdate()
{
	// Put things that need to be physics ticked here
}

void Engine::Render()
{
	RenderServer::renderFrame();
	
	if (RenderServer::shouldWindowClose())
	{
		Quit();
		LOG_SUCCESS("Window Close Detected!");
	}
}



