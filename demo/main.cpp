#include <project-placeholder.h>

#include <iostream>

using namespace std;

int main()
{
	cout << "hello from the demo project" << endl;

	PEngine::RenderServer::init();

	while (!PEngine::RenderServer::shouldWindowClose())
		PEngine::RenderServer::renderFrame();

	PEngine::RenderServer::destroy();

	return 0;
}

