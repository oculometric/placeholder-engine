#pragma once

#include <common.h>
#include <iostream>

namespace PEngine
{

class Engine
{
private:
	bool running;

public:
	DELETE_COPY_AND_MOVE(Engine);

	static bool initEngineComponents();

	static void run();

	static void exit();

private:
	Engine() = default;
	~Engine() = default;

	void generalUpdate();

	void physicsUpdate();

	void render();

};

}
