#pragma once

#include <common.h>


namespace PEngine
{

class Scene;
class Timer;

class Engine
{

	friend class Input;
private:
	bool m_running = false;
	std::shared_ptr<Scene> m_currentScene;
	double m_deltaTime = 0.0f;
	double m_elapsedTime = 0.0f;
	double m_lastFrameTime = 0.0f;
	bool m_needsReinitInput = false;

public:

	DELETE_COPY_AND_MOVE(Engine);

	static Engine* GetInstance();

	static bool InitEngineComponents();

	static void Run(const std::function<void()>& generalUpdateFunction, const std::function<void()>& imGuiDrawFunction);

	static std::shared_ptr<Scene> GetCurrentScene();
	static void SetCurrentScene(std::shared_ptr<Scene> scene);

	static void Cleanup();

	static void Quit();

	static double GetDeltaTime();


private:
	Engine() = default;
	~Engine() = default;

	void GeneralUpdate();

	void PhysicsUpdate();

	void Render();

	void UpdateDeltaTime();

	void FullscreenToggle();

	std::unique_ptr<Timer> m_engineTimer;

	std::function<void()> m_gameUpdateFunction;
	std::function<void()> m_imGuiDrawFunction;
};

}
