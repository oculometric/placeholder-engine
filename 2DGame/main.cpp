#include "game2D.h"
Game2D* Game2D::m_game;


int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	Engine::Run<Game2D>();
	Engine::Cleanup();
	//Networking.DisconnectAndStopServer();
	return EXIT_SUCCESS;
}