#include <PEngine.h>

#include <GLFW/glfw3.h>
#include <chrono>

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

	Penguin::Timer::SetProgramStartPoint();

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

std::shared_ptr<Scene> Engine::GetCurrentScene()
{
	return s_instance->m_currentScene;
}

void Engine::SetCurrentScene(std::shared_ptr<Scene> scene)
{
	s_instance->m_currentScene = scene;
}

void Engine::Quit()
{
	s_instance->m_running = false;
}

void Engine::Cleanup()
{
	// must be before render server, otherwise we end up with GPU resources hanging around too late
	RenderServer::WaitIdle();

	// Clean the scene pointer
	s_instance->m_currentScene.reset();

	Input::Destroy();

	RenderServer::Destroy();

	Filesystem::Destroy();

	Logger::Destroy(); // This last please

	if (s_instance) // The Engine Instance itself.
	{
		delete s_instance;
		s_instance = nullptr;
	}
}

void Engine::GeneralUpdate(std::function<void()> generalUpdateFunction)
{
	Input::Update();

	UpdateDeltaTime();

	if (m_currentScene)
		m_currentScene->Update(GetDeltaTime());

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

double Engine::GetDeltaTime()
{
	return s_instance->m_deltaTime;
}

void Engine::UpdateDeltaTime()
{
	static bool passedFirstIntaration = false;

	m_engineTimer.EndTimer(); //end counting it when we get back around to this function

	if (passedFirstIntaration == true)
	{
		Penguin::TimerReturnDouble elapsedTime = m_engineTimer.GetTimeBetweenStartAndEnd();

		if (std::holds_alternative<Penguin::ErrorCodesClassTimer>(elapsedTime) == false)
		{
			m_deltaTime = std::get<double>(elapsedTime);
			m_elapsedTime = m_engineTimer.GetTimeSinceProgramStartPoint();
		}
	}

	m_engineTimer.StartTimer(); //start counting time here gordon
	passedFirstIntaration = true;

	//std::cout << m_deltaTime << '\n';

}



