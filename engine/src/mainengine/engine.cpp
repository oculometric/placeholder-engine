#include <PEngine.h>
#include <glfw/glfw3.h>

using namespace PEngine;

static Engine* s_instance = nullptr;

bool Engine::InitEngineComponents()
{
	s_instance = new Engine();

	if (s_instance == nullptr)
	{
		std::cout << "Failed to create engine instance!" << '\n';
		return false;
	}

	if (!Logger::Init())
	{
		return false;
	}

	if (!Filesystem::Init())
	{
		return false;
	}

	if (!Filesystem::ImportDatabase("engine.pack"))
	{
		return false;
	}

	if (!RenderServer::Init())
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
	s_instance->m_running = true;

	while (s_instance->m_running)
	{
		s_instance->GeneralUpdate(generalUpdateFunction);

		s_instance->PhysicsUpdate();

		s_instance->Render();
	}
}

void Engine::Quit()
{
	s_instance->m_running = false;
}

void Engine::Cleanup()
{
	Input::Destroy();

	RenderServer::Destroy();

	Filesystem::Destroy();

	Logger::Destroy(); // This last please

	if (s_instance)
	{
		delete s_instance;
		s_instance = nullptr;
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
	RenderServer::RenderFrame();
	
	if (RenderServer::ShouldWindowClose())
	{
		Quit();
		LOG_SUCCESS("Window Close Detected!");
	}
}



