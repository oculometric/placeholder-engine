
#pragma once

#include <entity.h>

#include <ai_behaviour_system.h>
#include <ai_base_behaviourtree_controlflow_nodes.h>
#include <ai_navagation.h>

namespace game
{
	namespace AI
	{

		class BTN_leaf_MoveToEnt : public virtual PEngine::AI::BehaviourTreeNode
		{
		private:
			unsigned int m_blackboardIdOfEnt = 0;

			PEngine::Entity* m_entCheck = nullptr;

		public:
			float m_successDistance = 3.0f;

			virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
			{
				m_blackboardIdOfEnt = inputKeysAndBlackboardKeys["ent"];
			}

			virtual void OnInitialized() override
			{

				PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>();

				m_entCheck = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEnt);

			}

			virtual PEngine::AI::BehaviourTreeNodeState OnUpdate(double delta) override
			{
				m_agent->GetEntity()->GetComponent<PEngine::AI::NavigationAgent>()->MoveTo(m_entCheck->GetComponent<PEngine::Transform>()->GetPosition());



				if (glm::distance(m_entCheck->GetComponent<PEngine::Transform>()->GetPosition(), m_entCheck->GetComponent<PEngine::Transform>()->GetPosition()) <= 0.25f)
				{
					return PEngine::AI::BehaviourTreeNodeState::BTNSSuccess;
				}

				return PEngine::AI::BehaviourTreeNodeState::BTNSRunning;
			}

		};
	}
}