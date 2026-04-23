
#include <ai_navagation.h>

std::vector<PEngine::AI::NavigationSpatialNode> PEngine::AI::NavigationSpatialContainer::m_nodes = std::vector<PEngine::AI::NavigationSpatialNode>();

unsigned int PEngine::AI::NavigationSpatialContainer::AddNode(NavigationSpatialNode node, float extent)
{
    glm::vec3 usMin = node.GetMin(extent);
    glm::vec3 usMax = node.GetMax(extent);

    for (size_t i = 0; i < m_nodes.size(); i++)
    {
        glm::vec3 nodeMin = m_nodes[i].GetMin(extent);
        glm::vec3 nodeMax = m_nodes[i].GetMax(extent);

        if (NodeOverlapCheck(usMin, usMax, nodeMin, nodeMax) == true) //we overlap another node
        {
            node.m_spatialContainerNeighbours.push_back((unsigned int)i); //add a link from us to that node
            m_nodes[i].m_spatialContainerNeighbours.push_back((unsigned int)m_nodes.size()); //add a link from that node to us
        }
    }

    node.m_spatialContainerIndex = (unsigned int)m_nodes.size();
	m_nodes.push_back(node);

    return (unsigned int)(m_nodes.size() - 1);
}

unsigned int PEngine::AI::NavigationSpatialContainer::AddNodeWithoutNeighbourChecks(NavigationSpatialNode node)
{
    node.m_spatialContainerIndex = (unsigned int)m_nodes.size();
    m_nodes.push_back(node);

    return (unsigned int)(m_nodes.size() - 1);
}

void PEngine::AI::NavigationSpatialContainer::RemoveNodeAtIndex(unsigned int index)
{
    for (size_t i = 0; i < m_nodes.size(); i++)
    {
        for (size_t o = 0; o < m_nodes[i].m_spatialContainerNeighbours.size(); o++)
        {
            if (m_nodes[i].m_spatialContainerNeighbours[o] == index)
            {
                m_nodes[i].m_spatialContainerNeighbours.erase(m_nodes[i].m_spatialContainerNeighbours.begin() + o);
                break;
            }
        }
    }

	m_nodes.erase(m_nodes.begin() +index);
}

void PEngine::AI::NavigationSpatialContainer::RemoveAllNodes()
{
    m_nodes.clear();
}


PEngine::AI::NavigationSpatialNode* PEngine::AI::NavigationSpatialContainer::GetNodeSpanningLocation(glm::vec3 vector, float upperYMul, float lowerYMul, float upperYAdd, float lowerYAdd)
{
    NavigationSpatialNode* returnResults = nullptr;
    float resultDistance = FLT_MAX;

    glm::vec3 vectorMin = vector - glm::vec3(0.01f, 0.01f, 0.01f);
    glm::vec3 vectorMax = vector + glm::vec3(0.01f, 0.01f, 0.01f);

    for (size_t i = 0; i < m_nodes.size(); i++)
    {
        glm::vec3 nodeMin = m_nodes[i].GetMin();
        glm::vec3 nodeMax = m_nodes[i].GetMax();

        nodeMin.y = nodeMin.y * lowerYMul;
        nodeMax.y = nodeMax.y * upperYMul;

        nodeMin.y = nodeMin.y + lowerYAdd;
        nodeMax.y = nodeMax.y + upperYAdd;

        if (NodeOverlapCheck(vectorMin, vectorMax, nodeMin, nodeMax) == true) //do we ovelap the location?
        {
            float currentLength = glm::length(vector - m_nodes[i].GetCenter());

            if (currentLength < resultDistance) //ensures we only get the closest
            {
                resultDistance = currentLength;
                returnResults = &m_nodes[i];
            }
        }
    }

    return returnResults;
}

PEngine::AI::NavigationSpatialNode* PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(unsigned int index)
{
	return &(m_nodes[index]);
}

bool PEngine::AI::NavigationSpatialContainer::NodeOverlapCheck(glm::vec3 aMin, glm::vec3 aMax, glm::vec3 bMin, glm::vec3 bMax)
{
    if ((aMax.x >= bMin.x && aMin.x <= bMax.x) || (bMax.x >= aMin.x && bMin.x <= aMax.x)) //fast overlap
    {
        if ((aMax.y >= bMin.y && aMin.y <= bMax.y) || (bMax.y >= aMin.y && bMin.y <= aMax.y))
        {
            if ((aMax.z >= bMin.z && aMin.z <= bMax.z) || (bMax.z >= aMin.z && bMin.z <= aMax.z))
            {
                return true;
            }
            return false;
        }
        return false;
    }
    return false;
}

PEngine::AI::NavigationSpatialContainer::NavigationSpatialContainer()
{
}

PEngine::AI::NavigationSpatialContainer::~NavigationSpatialContainer()
{
}
