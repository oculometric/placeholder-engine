#pragma once

#include <common.h>

namespace PEngine
{

class Scene;

class Engine
{
private:
	bool m_running;
	std::shared_ptr<Scene> m_currentScene;

public:
	DELETE_COPY_AND_MOVE(Engine);

	static bool InitEngineComponents();

	static void Run(std::function<void()> generalUpdateFunction);

	static std::shared_ptr<Scene> GetCurrentScene();
	static void SetCurrentScene(std::shared_ptr<Scene> scene);

	static void Cleanup();

	static void Quit();

private:
	Engine() = default;
	~Engine() = default;

	void GeneralUpdate(std::function<void()> generalUpdateFunction);

	void PhysicsUpdate();

	void Render();
};

}
