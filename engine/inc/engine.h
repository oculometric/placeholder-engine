#pragma once

#include "timer.h"

#include <common.h>

namespace PEngine
{

class Scene;

class Engine
{
private:
	bool m_running = false;
	std::shared_ptr<Scene> m_currentScene;
	double m_deltaTime = 0.0f;
	double m_elapsedTime = 0.0f;
	double m_lastFrameTime = 0.0f;

public:
	Penguin::Timer m_engineTimer = Penguin::Timer();

	DELETE_COPY_AND_MOVE(Engine);

	static bool InitEngineComponents();

	static void Run(std::function<void()> generalUpdateFunction);

	static std::shared_ptr<Scene> GetCurrentScene();
	static void SetCurrentScene(std::shared_ptr<Scene> scene);

	static void Cleanup();

	static void Quit();

	static double GetDeltaTime();


private:
	Engine() = default;
	~Engine() = default;

	void GeneralUpdate(std::function<void()> generalUpdateFunction);

	void PhysicsUpdate();

	void Render();

	void UpdateDeltaTime();
};

}
