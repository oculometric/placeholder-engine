
#include <ai_navagation.h>

PEngine::AI::NavigationSpatialNode::NavigationSpatialNode()
{
}

PEngine::AI::NavigationSpatialNode::~NavigationSpatialNode()
{
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMax(float extent)
{
	glm::vec3 returnVec = glm::vec3(FLT_MIN, FLT_MIN, FLT_MIN);

	for (size_t i = 0; i < m_fixures.size(); i++)
	{
		if (m_fixures[i].x > returnVec.x)
		{
			returnVec.x = m_fixures[i].x;
		}

		if (m_fixures[i].y > returnVec.y)
		{
			returnVec.y = m_fixures[i].y;
		}

		if (m_fixures[i].z > returnVec.z)
		{
			returnVec.z = m_fixures[i].z;
		}
	}

	return returnVec + glm::vec3(extent, extent, extent);
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMin(float extent)
{
	glm::vec3 returnVec = glm::vec3(FLT_MAX, FLT_MAX, FLT_MAX);

	for (size_t i = 0; i < m_fixures.size(); i++)
	{
		if (m_fixures[i].x < returnVec.x)
		{
			returnVec.x = m_fixures[i].x;
		}

		if (m_fixures[i].y < returnVec.y)
		{
			returnVec.y = m_fixures[i].y;
		}

		if (m_fixures[i].z < returnVec.z)
		{
			returnVec.z = m_fixures[i].z;
		}
	}

	return returnVec - glm::vec3(extent, extent, extent);
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetCenter()
{
	glm::vec3 returnVec = glm::vec3();

	for (size_t i = 0; i < m_fixures.size(); i++)
	{
		returnVec = returnVec + m_fixures[i];
	}

	returnVec = returnVec / (float)(m_fixures.size());
	return returnVec;
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMinMaxCenter(float extent)
{
	return (GetMin(extent) + GetMax(extent)) /2.0f;
}

glm::vec3 PEngine::AI::NavigationSpatialNode::GetMinMaxHalfExtent(float extent)
{
	glm::vec3 returnPos = GetMax(extent);
	returnPos = returnPos - GetMin(extent);
	returnPos /= 2.0f;

	return returnPos;
}


std::array<PEngine::AI::NavigationSpatialNode, 8> PEngine::AI::NavigationSpatialNode::MinMaxSubdivied(float extent)
{
	std::array<PEngine::AI::NavigationSpatialNode, 8> returnBoxs = std::array<PEngine::AI::NavigationSpatialNode, 8>();
	glm::vec3 center = GetMinMaxCenter(extent);
	glm::vec3 halfExtent = GetMinMaxHalfExtent(extent);

	halfExtent.x /= 2.0f;
	halfExtent.y /= 2.0f;
	halfExtent.z /= 2.0f;

	//floor 1
	returnBoxs[0] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[0].m_fixures.push_back(center + glm::vec3(-halfExtent.x, -halfExtent.y, -halfExtent.z) + halfExtent);
	returnBoxs[0].m_fixures.push_back(center + glm::vec3(-halfExtent.x, -halfExtent.y, -halfExtent.z) - halfExtent);

	returnBoxs[1] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[1].m_fixures.push_back(center + glm::vec3(halfExtent.x, -halfExtent.y, -halfExtent.z) + halfExtent);
	returnBoxs[1].m_fixures.push_back(center + glm::vec3(halfExtent.x, -halfExtent.y, -halfExtent.z) - halfExtent);

	returnBoxs[2] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[2].m_fixures.push_back(center + glm::vec3(-halfExtent.x, -halfExtent.y, halfExtent.z) + halfExtent);
	returnBoxs[2].m_fixures.push_back(center + glm::vec3(-halfExtent.x, -halfExtent.y, halfExtent.z) - halfExtent);

	returnBoxs[3] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[3].m_fixures.push_back(center + glm::vec3(halfExtent.x, -halfExtent.y, halfExtent.z) + halfExtent);
	returnBoxs[3].m_fixures.push_back(center + glm::vec3(halfExtent.x, -halfExtent.y, halfExtent.z) - halfExtent);


	//floor 2
	returnBoxs[4] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[4].m_fixures.push_back(center + glm::vec3(-halfExtent.x, halfExtent.y, -halfExtent.z) + halfExtent);
	returnBoxs[4].m_fixures.push_back(center + glm::vec3(-halfExtent.x, halfExtent.y, -halfExtent.z) - halfExtent);

	returnBoxs[5] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[5].m_fixures.push_back(center + glm::vec3(halfExtent.x, halfExtent.y, -halfExtent.z) + halfExtent);
	returnBoxs[5].m_fixures.push_back(center + glm::vec3(halfExtent.x, halfExtent.y, -halfExtent.z) - halfExtent);

	returnBoxs[6] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[6].m_fixures.push_back(center + glm::vec3(-halfExtent.x, halfExtent.y, halfExtent.z) + halfExtent);
	returnBoxs[6].m_fixures.push_back(center + glm::vec3(-halfExtent.x, halfExtent.y, halfExtent.z) - halfExtent);

	returnBoxs[7] = PEngine::AI::NavigationSpatialNode();
	returnBoxs[7].m_fixures.push_back(center + glm::vec3(halfExtent.x, halfExtent.y, halfExtent.z) + halfExtent);
	returnBoxs[7].m_fixures.push_back(center + glm::vec3(halfExtent.x, halfExtent.y, halfExtent.z) - halfExtent);

	return returnBoxs;
}
