
#pragma once

#include <physics.h>
#include <physics_components.h>
#include <entity.h>

#include <ai_behaviour_system.h>
#include <ai_base_behaviourtree_controlflow_nodes.h>

namespace game
{
	namespace AI
	{

		class BTN_cond_playerAttacking : public virtual PEngine::AI::BehaviourTreeNode
		{
		private:
			unsigned int m_blackboardIdOfEnt = 0;
			PEngine::Entity* m_entCheck = nullptr;

		public:
			float m_successDistance = 3.0f;
			float m_successAttackAngle = 0.1f;

			virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
			{
				m_blackboardIdOfEnt = inputKeysAndBlackboardKeys["ent"];
			}

			virtual void OnInitialized() override
			{

				PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>();

				if (m_blackboardIdOfEnt != ((unsigned int)-1))
				{
					m_entCheck = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEnt);
				}
				else
				{
					m_entCheck = m_agent->GetEntity().get();
				}

				m_entCheck = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEnt);

			}

			virtual PEngine::AI::BehaviourTreeNodeState OnUpdate(double delta) override
			{
				//m_entCheckA

				if (glm::distance(m_entCheck->GetComponent<PEngine::Transform>()->GetWorldPosition(), m_agent->GetEntity()->GetComponent<PEngine::Transform>()->GetWorldPosition()) <= m_successDistance)
				{
					glm::vec3 normal = m_entCheck->GetComponent<PEngine::Transform>()->GetWorldPosition() - m_entCheck->GetComponent<PEngine::Transform>()->GetWorldPosition();


					if (glm::distance(glm::normalize(normal), glm::normalize(m_agent->GetEntity()->GetComponent<PEngine::ParticleComponent>()->GetVelocity())) < m_successAttackAngle)
					{
						return PEngine::AI::BehaviourTreeNodeState::BTNSSuccess;
					}
				}

				return PEngine::AI::BehaviourTreeNodeState::BTNSFailure;
			}

		};
	}
}