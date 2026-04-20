#include <PEngine.h>

using namespace PEngine;

int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	RenderServer::SetWindowTitle("JETBALL");
	//Engine::Run(GameCode); // Main Engine Loop
	while (true);

	Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

