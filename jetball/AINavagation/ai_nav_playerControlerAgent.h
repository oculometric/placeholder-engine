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


			destanation = GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() - destanation;
			destanation = glm::normalize(destanation);

			glm::vec3 carForward = -GetEntity()->GetComponent<PEngine::Transform>()->GetWorldTransformMatrix()[1];

			ai_nav_steering steering = ai_nav_steering();
			steering.m_accelerator = 1;

			if (glm::dot(carForward, destanation) < 0.8f)
			{
				steering.m_leftRightSteer = 1;

				glm::vec3 pointA = GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition();
				glm::vec3 pointB = GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() + (carForward * 100.0f);

				if ((pointB.x - pointA.x) * (destanation.y - pointA.y) - (pointB.y - pointA.y) * (destanation.x - pointA.x) > 0)
				{
					steering.m_leftRightSteer = -1;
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
				bool isAtEndEnd = (glm::length((GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() - GetEndingLocation())) <= 12.0f);

				if (isAtEndEnd == true)
				{
					m_getStearing = ai_nav_steering();
					m_getStearing.m_brake = 0.95f;
				}

				return isAtEndEnd;
			}

			return  (glm::length((GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition() - PEngine::AI::NavigationSpatialContainer::GetNodeByIndex(currentTile)->GetCenter())) <= 50.0f); //when returns true we move on to the next tile
		}
	};
}
}