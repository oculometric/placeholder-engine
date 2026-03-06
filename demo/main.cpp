#include <PEngine.h>

void TestGameUpdateLoop()
{
	if (PEngine::Input::IsKeyPressed(PEngine::Input::KEY_ESCAPE))
	{
		PEngine::Engine::Quit();
	}

	if (PEngine::Input::IsMousePressed(PEngine::Input::MOUSE_LEFT))
	{
		// Mouse Left Click
	}
}

int main()
{
	if (!PEngine::Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	PEngine::Engine::Run(TestGameUpdateLoop); // Main Engine Loop

	PEngine::Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

