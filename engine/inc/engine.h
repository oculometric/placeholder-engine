#pragma once
#include <common.h>

namespace PEngine
{

class Engine
{
private:
	bool running;

public:
	DELETE_COPY_AND_MOVE(Engine);

	static bool InitEngineComponents();

	static void Run(std::function<void()> generalUpdateFunction);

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
