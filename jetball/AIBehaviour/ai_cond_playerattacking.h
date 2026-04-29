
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
			m_blackboardIdOfEntB = inputKeysAndBlackboardKeys["ent"];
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
				m_entCheckA = m_agent->GetEntity();
			}

			m_entCheckB = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEntB);

		}

		virtual PEngine::AI::BehaviourTreeNodeState OnUpdate(double delta) override
		{
			//m_entCheckA

			if(glm::distance(m_entCheck->GetComponent<PEngine::Transform>()->GetPosition(), m_agent->GetEntity()->GetComponent<PEngine::Transform>()->GetPosition()) <= m_successDistance)
			{
				glm::vec3 normal = m_entCheck->GetComponent<PEngine::Transform>()->GetPosition() - m_entCheckB->GetComponent<PEngine::Transform>()->GetPosition();


				if (glm::distance(glm::normalize(normal), glm::normalize(m_agent->GetEntity()->GetComponent<PEngine::ParticleComponent>()->GetVelocity())) < m_successAttackAngle)
				{
					return PEngine::AI::BehaviourTreeNodeState::BTNSSuccess;
				}
			}

			return PEngine::AI::BehaviourTreeNodeState::BTNSFailure;
		}

	}

}
}