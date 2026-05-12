#pragma once

#include <ai_navagation.h>

namespace game
{
namespace AI
{

	struct ai_nav_steering
	{
		float m_leftRightSteer = 0;
		float m_accelerator = 0;
		float m_brake = 0;
	};

	class ai_nav_playerControlerAgent : public virtual PEngine::AI::NavigationAgent
	{
	public:
		ai_nav_steering m_getStearing = ai_nav_steering();


	protected:
		virtual glm::vec3 MoveTowardsTile(unsigned int currentTile, float delta) override
		{
			glm::vec3 destanation = PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
			if (GetPath().size() == 1)  //gets us to the end location rathar than near to the end location
			{
				destanation = GetEndingLocation();
			}


			destanation = destanation -GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition();
			destanation = glm::normalize(destanation);

			glm::vec3 carForward = glm::normalize(-((glm::vec3)GetEntity()->GetComponent<PEngine::Transform>()->GetWorldTransformMatrix()[1]));

			ai_nav_steering steering = ai_nav_steering();
			steering.m_accelerator = 0.45f;

			//GetEntity()->GetComponent<PEngine::Transform>()->SetPosition(GetEntity()->GetComponent<PEngine::Transform>()->GetPosition() + destanation);

			float aligmentToLocation = glm::dot(carForward, destanation)
			if (aligmentToLocation < 0.8f)
			{
				steering.m_leftRightSteer = 0.25f;

				float result = glm::dot(glm::cross(carForward, glm::vec3(0, 0, 1)), destanation);

				if (result < 0)
				{
					steering.m_leftRightSteer = -0.25f;
				}
			}

			m_getStearing = steering;

			if (GetPath().size() == 1) //so it know we are locked on to the end location
			{
				return GetEndingLocation();
			}

			return PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
		}

		virtual bool IsAtTile(unsigned int currentTile) override
		{
			if (GetPath().size() == 1) //are we neer the end location
			{
				return (glm::length((GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() - GetEndingLocation())) <= 4.0f);
			}

			return  (glm::length((GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() - PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter())) <= 50.0f); //when returns true we move on to the next tile
		}

		virtual void MovementFailure(unsigned int failureType, std::stack<unsigned int>* path, glm::vec3* currentNode, glm::vec3* startNode, glm::vec3* endNode) override
		{
			while (path->empty() == false)
			{
				path->pop();
			}

			PEngine::AI::NavigationSpatialNode* endNodeObject = PEngine::AI::NavigationSpatialContainer::GetNodeSpanningLocation((*endNode));
			(*currentNode) = (*endNode);

			if (endNodeObject != nullptr)
			{
				path->push(endNodeObject->m_spatialContainerIndex);
			}
			else
			{
				//LOG_WARNING("failed to build path even with forced to end movement: error code: " + std::to_string(failureType));
			}
		}

		virtual void NoMovmentUpdate(float delta) override
		{
			m_getStearing = ai_nav_steering();
			m_getStearing.m_brake = 0.95f;
		}
	};
}
}