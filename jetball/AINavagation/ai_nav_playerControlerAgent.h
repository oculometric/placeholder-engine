#pragma once

#include <ai_navagation.h>

#include "../player.cpp"

namespace game
{
namespace AI
{

	class ai_nav_playerControlerAgent : public virtual PEngine::AI::NavigationAgent
	{
	public:
		PlayerSteering m_getStearing = PlayerSteering();


	protected:
		virtual glm::vec3 MoveTowardsTile(unsigned int currentTile, float delta)
		{
			glm::vec3 destanation = PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
			if (GetPath().size() == 1)  //gets us to the end location rathar than near to the end location
			{
				destanation = m_endTargetLocation;
			}


			destanation = GetEntity()->GetComponent<PEngine::Transform>()->GetPosition() - destanation;
			destanation = glm::normalize(destanation);

			glm::vec3 carForward = -GetEntity()->GetComponent<PEngine::Transform>()->GetWorldTransformMatrix()[1];

			PlayerSteering steering = PlayerSteering();
			steering.m_accelerator = 1;

			if (glm::dot(carForward, destanation) < 0.8f)
			{
				steering.m_leftRightSteer = 1;

				glm::vec3 pointA = GetEntity()->GetComponent<PEngine::Transform>()->GetPosition();
				glm::vec3 pointB = GetEntity()->GetComponent<PEngine::Transform>()->GetPosition() + (carForward * 100);

				if ((pointB.x - pointA.x) * (destanation.y - pointA.y) - (pointB.y - pointA.y) * (destanation.x - pointA.x) > 0)
				{
					steering.m_leftRightSteer = -1
				}
			}



			if (GetPath().size() == 1) //so it know we are locked on to the end location
			{
				return m_endTargetLocation;
			}

			return PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter();
		}

		virtual bool IsAtTile(unsigned int currentTile)
		{
			if (GetPath().size() == 1) //are we neer the end location
			{
				bool isAtEndEnd = (glm::length((GetEntity()->GetComponent<Transform>()->GetPosition() - GetEndingLocation())) <= 0.5f);

				if (isAtEndEnd == true)
				{
					m_getStearing = PlayerSteering();
				}

				return isAtEndEnd;
			}

			return  (glm::length((GetEntity()->GetComponent<Transform>()->GetPosition() - PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter())) <= 5.0f); //when returns true we move on to the next tile
		}
	};
}
}