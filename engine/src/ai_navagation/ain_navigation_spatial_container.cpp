
#include <ai_navagation.h>

unsigned int PEngine::AI::NavigationSpatialContainer::AddNode(NavigationSpatialNode node)
{
	return 0;
}

unsigned int PEngine::AI::NavigationSpatialContainer::AddNodeWithoutNeighbourChecks(NavigationSpatialNode node)
{
	return 0;
}

unsigned int PEngine::AI::NavigationSpatialContainer::RemoveNodeAtIndex()
{
	return 0;
}

NavigationSpatialNode* PEngine::AI::NavigationSpatialContainer::GetNodeSpanningLocation(glm::vec3 vector)
{
	return nullptr;
}

NavigationSpatialNode* PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(unsigned int index)
{
	return nullptr;
}

PEngine::AI::NavigationSpatialContainer::NavigationSpatialContainer()
{
}

PEngine::AI::NavigationSpatialContainer::~NavigationSpatialContainer()
{
}
