#pragma once
#include "graphics.h"
#include "logger.h"
#include <iostream>

namespace PEngine
{
	class Engine
	{
	private:

		static bool running;

	public:
		static bool initEngineComponents();

		static void run();

		static void  generalUpdate();

		static void physicsUpdate();

		static void render();

		static void exit();


	};
}
