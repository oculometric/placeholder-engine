
#pragma once

#include <entity.h>

#include <ai_behaviour_system.h>
#include <ai_base_behaviourtree_controlflow_nodes.h>

namespace game
{
	namespace AI
	{

		class BTN_cond_EntNearEnt : public virtual PEngine::AI::BehaviourTreeNode
		{
		private:
			unsigned int m_blackboardIdOfEntA = 0;
			unsigned int m_blackboardIdOfEntB = 0;

			PEngine::Entity* m_entCheckA = nullptr;
			PEngine::Entity* m_entCheckB = nullptr;

		public:
			float m_successDistance = 3.0f;

			virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
			{
				if (inputKeysAndBlackboardKeys.count("firstEnt") > 0)
				{
					m_blackboardIdOfEntA = inputKeysAndBlackboardKeys["firstEnt"];
				}
				else
				{
					m_blackboardIdOfEntA = -1;
				}

				m_blackboardIdOfEntB = inputKeysAndBlackboardKeys["secondEnt"];
			}

			virtual void OnInitialized() override
			{

				PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>();

				if (m_blackboardIdOfEntA != ((unsigned int)-1))
				{
					m_entCheckA = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEntA);
				}
				else
				{
					m_entCheckA = m_agent->GetEntity().get();
				}

				m_entCheckB = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEntB);

			}

			virtual PEngine::AI::BehaviourTreeNodeState OnUpdate(double delta) override
			{
				//m_entCheckA

				if (glm::distance(m_entCheckA->GetComponent<PEngine::Transform>()->GetWorldPosition(), m_entCheckB->GetComponent<PEngine::Transform>()->GetWorldPosition()) <= m_successDistance)
				{
					return PEngine::AI::BehaviourTreeNodeState::BTNSSuccess;
				}

				return PEngine::AI::BehaviourTreeNodeState::BTNSFailure;
			}

		};
	}
}