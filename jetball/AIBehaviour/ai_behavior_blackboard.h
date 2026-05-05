#pragma once

#include <ai_behaviour_system.h>

namespace game
{
namespace AI
{

	class ai_behavior_blackboard : public virtual PEngine::AI::BlackbordBase
	{
	public:
		PEngine::Entity* m_ballEnt = nullptr; //0
		PEngine::Entity* m_goalEnt = nullptr; //1
		PEngine::Entity* m_baddieEnt = nullptr; //2

		virtual void SetVar(unsigned int key, void* value) override
		{
			switch (key)
			{
			case 0:
				m_ballEnt = (PEngine::Entity*)value;
				return;

			case 1:
				m_goalEnt = (PEngine::Entity*)value;
				return;

			case 2:
				m_baddieEnt = (PEngine::Entity*)value;
				return;

			default:
				//LOG_ERROR("Attempted to access out of bounds blackboard data");
				break;
			}
		}

		virtual void* GetVar(unsigned int key) override
		{
			switch (key)
			{
			case 0:
				return m_ballEnt;

			case 1:
				return m_goalEnt;

			case 2:
				return m_baddieEnt;

			default:
				//LOG_ERROR("Attempted to access out of bounds blackboard data");
				break;
			}
			return nullptr;
		}
	};

}
}