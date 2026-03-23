
#include <ai_navagation.h>

PEngine::AI::NavigationSpatialNode::NavigationSpatialNode()
{
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMax()
{
	return glm::vec3();
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMin()
{
	return glm::vec3();
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetCenter()
{
	return glm::vec3();
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMinMaxCenter()
{
	return glm::vec3();
}

std::array<NavigationSpatialNode, 8> PEngine::AI::NavigationSpatialNode::CubedSubdivied()
{
	return std::array<NavigationSpatialNode, 8>();
}
