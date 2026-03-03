#include <project-placeholder.h>

#include <iostream>

using namespace std;

int main()
{
	cout << "hello from the demo project" << endl;

	PEngine::RenderServer::init();

	while (true)
		PEngine::RenderServer::renderFrame();

	PEngine::RenderServer::destroy();

	return 0;
}

