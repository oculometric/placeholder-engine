#include <Engine.h>
#include <iostream>

int main()
{
	if (!PEngine::Engine::initEngineComponents())
	{
		return EXIT_FAILURE;
	}

	PEngine::Engine::run(); // Main Engine Loop

	PEngine::Engine::exit(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}