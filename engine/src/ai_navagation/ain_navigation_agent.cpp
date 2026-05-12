
#include <ai_navagation.h>


PEngine::AI::NavigationAgent::NavigationAgent()
{
}

PEngine::AI::NavigationAgent::~NavigationAgent()
{
}

bool PEngine::AI::NavigationAgent::ReachedEndOfPath()
{
	return (m_currentPath.empty() == true);
}

bool PEngine::AI::NavigationAgent::PathIsValid()
{
	return m_finishedMakingPath;
}


std::stack<unsigned int> PEngine::AI::NavigationAgent::GetPath()
{
	return m_currentPath;
}

std::stack<unsigned int>* PEngine::AI::NavigationAgent::GetPathPtr()
{
	return &m_currentPath;
}


glm::vec3 PEngine::AI::NavigationAgent::GetEndingLocation()
{
	return m_endTargetLocation;
}

glm::vec3 PEngine::AI::NavigationAgent::GetCurrentTileTargetLoation()
{
	return m_currentTileTargetLoation;
}

glm::vec3 PEngine::AI::NavigationAgent::GetStartingLocation()
{
	return m_startTargetLocation;
}



void PEngine::AI::NavigationAgent::MoveTo(glm::vec3 location)
{
	std::vector<unsigned int> openNodes = std::vector<unsigned int>();
	std::vector<unsigned int> closedNodes = std::vector<unsigned int>();

	m_finishedMakingPath = false;
	m_startTargetLocation = GetEntity()->GetComponent<Transform>()->GetWorldPosition();
	m_endTargetLocation = location;


	NavigationSpatialNode* startNode = NavigationSpatialContainer::GetNodeSpanningLocation(m_startTargetLocation);
	NavigationSpatialNode* endNode = NavigationSpatialContainer::GetNodeSpanningLocation(location);

	if (startNode == nullptr)
	{
		MovementFailure(0, &m_currentPath, &m_currentTileTargetLoation, &m_startTargetLocation, &m_endTargetLocation);
		return;
	}

	if (endNode == nullptr)
	{
		MovementFailure(1, &m_currentPath, &m_currentTileTargetLoation, &m_startTargetLocation, &m_endTargetLocation);
		return;
	}

	openNodes.push_back(startNode->m_spatialContainerIndex);
	unsigned int currentNode = openNodes[0];
	unsigned int currentNodeOpenIndex = 0;
	unsigned int currentNodeGCost = 0;


	unsigned int endNodeIndex = endNode->m_spatialContainerIndex;

	do
	{
		if (currentNode == endNodeIndex)
		{
			m_finishedMakingPath = true;
		}

		std::vector<unsigned int> nebigours = NavigationSpatialContainer::GetNodeByIndex(currentNode)->m_spatialContainerNeighbours;
		for (size_t i = 0; i < nebigours.size(); i++) //adds all nebigours to the open list
		{
			NavigationSpatialNode* currentNebigour = NavigationSpatialContainer::GetNodeByIndex(nebigours[i]);
			bool stopNodeFromBeingAdded = false;

			if (currentNebigour->m_walkable == false) //we can not walk on water or lava or death or air or acid
			{
				stopNodeFromBeingAdded = true;
			}

			if (stopNodeFromBeingAdded == false)
			{
				for (size_t o = 0; o < closedNodes.size(); o++) //we can not go back on our selfs
				{
					if (closedNodes[o] == nebigours[i])
					{
						stopNodeFromBeingAdded = true;
						break;
					}
				}
			}

			if (stopNodeFromBeingAdded == false) //if its walkable
			{
				openNodes.push_back(nebigours[i]);
			}
		}

		closedNodes.push_back(openNodes[currentNodeOpenIndex]); //move current to closed
		openNodes.erase(openNodes.begin() + currentNodeOpenIndex);

		if (openNodes.size() > 0)
		{
			float lowestCost = FLT_MAX;
			unsigned int lowestCostOpenIndex = 0;

			for (size_t i = 0; i < openNodes.size(); i++) //finds next best node
			{
				float gCost = Heuristic(currentNode, openNodes[i]) + currentNodeGCost + NavigationSpatialContainer::GetNodeByIndex(openNodes[i])->m_cost;
				float hCost = Heuristic(openNodes[i], endNodeIndex);
				hCost = hCost * m_hCostWeight;
				gCost = gCost * m_gCostWeight;

				if (gCost + hCost < lowestCost)
				{
					lowestCost = gCost + hCost;
					lowestCostOpenIndex = (unsigned int)i;
				}
			}

			currentNodeOpenIndex = lowestCostOpenIndex; //replace current node with next best node
			currentNode = openNodes[lowestCostOpenIndex];

			for (size_t i = 0; i < openNodes.size(); i++)
			{
				if (currentNode == openNodes[i] && i != currentNodeOpenIndex) //remove duplcate entries of best node to incresse faster processing
				{
					openNodes.erase(openNodes.begin() + i);
					if (i > 0) { i--; }
					if (i >= openNodes.size()) { break; }
				}
			}
		}

	} while (openNodes.size() > 0 && m_finishedMakingPath == false);

	if (m_finishedMakingPath == false)
	{
		MovementFailure(2, &m_currentPath, &m_currentTileTargetLoation, &m_startTargetLocation, &m_endTargetLocation);
	}

	std::stack<unsigned int> pathStack = std::stack<unsigned int>();

	for (size_t i = 0; i < closedNodes.size(); i++)
	{
		pathStack.push(closedNodes[i]);
	}

	m_currentPath = pathStack;
}


void PEngine::AI::NavigationAgent::Update(float deltatime)
{
	if (m_currentPath.empty() == false)
	{
		unsigned int currentTargetTile = m_currentPath.top();

		m_currentTileTargetLoation = MoveTowardsTile(currentTargetTile, deltatime);
		glm::vec3 debugCurrentLocation = GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition();

		if (IsAtTile(currentTargetTile) == true)
		{
			m_currentPath.pop();
		}
	}
	else
	{
		NoMovmentUpdate(deltatime);
	}
}

void PEngine::AI::NavigationAgent::NoMovmentUpdate(float delta)
{
}

inline void PEngine::AI::NavigationAgent::MovementFailure(unsigned int failureType, std::stack<unsigned int>* path, glm::vec3* currentNode, glm::vec3* startNode, glm::vec3* endNode)
{
	LOG_WARNING("failed to build path: error code: " + std::to_string(failureType));
}


glm::vec3 PEngine::AI::NavigationAgent::MoveTowardsTile(unsigned int currentTile, float delta)
{
	glm::vec3 destanation = NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
	if (GetPath().size() == 1)  //gets us to the end location rathar than near to the end location
	{
		destanation = m_endTargetLocation;
	}


	destanation = GetEntity()->GetComponent<Transform>()->GetWorldPosition() - destanation;

	destanation = glm::normalize(destanation) * m_speed * delta;

	GetEntity()->GetComponent<ParticleComponent>()->SetVelocity(destanation);



	if (GetPath().size() == 1) //so it know we are locked on to the end location
	{
		return m_endTargetLocation;
	}

	return NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
}

bool PEngine::AI::NavigationAgent::IsAtTile(unsigned int currentTile)
{
	if (GetPath().size() == 1) //are we neer the end location
	{
		return  (glm::length((GetEntity()->GetComponent<Transform>()->GetWorldPosition() - m_endTargetLocation)) <= 0.5f);
	}

	return  (glm::length((GetEntity()->GetComponent<Transform>()->GetWorldPosition() -NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter())) <= 0.5f); //when returns true we move on to the next tile
}

float PEngine::AI::NavigationAgent::Heuristic(unsigned int node, unsigned int othernode)
{
	glm::vec3 A = NavigationSpatialContainer::GetNodeByIndex(node)->GetCenter();
	glm::vec3 B = NavigationSpatialContainer::GetNodeByIndex(othernode)->GetCenter();


	return std::abs(A.x - B.x) + std::abs(A.y - B.y) + std::abs(A.z - B.z); //maths yes
}
