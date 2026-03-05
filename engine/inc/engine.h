#pragma once

#include <iostream>

namespace PEngine
{

class Engine
{
private:
	bool running;

public:
	static bool initEngineComponents();

	static void run();

	static void exit();

private:
	void generalUpdate();

	void physicsUpdate();

	void render();

};

}
