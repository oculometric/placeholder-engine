#include <PEngine.h>
#include "game.h"

using namespace PEngine;

int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	Engine::Run<JetballGame>();
	Engine::Cleanup();

	return EXIT_SUCCESS;
}

