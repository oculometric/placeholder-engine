
#pragma once

#include "entity.h"
#include "logger.h"
#include "ai_behaviour_system.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 26/3/2026. Last updated 12/4/2026.                                    *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

namespace PEngine
{
namespace AI
{
	/* //node example really useful
	class BTN_BTNCB_NAMEHERE : public virtual BTN_BehaviourTreeNodeChildBearing 
	{
	protected:
		virtual BehaviourTreeNode* SelectNextNode() override
		{
			switch (GetState())
			{
			case PEngine::AI::BTNSPending:
				return nullptr; //nullptr = exit toparent or root node
			case PEngine::AI::BTNSRunning:
				return GetChild(0).get(); //this will make it function like a root node
			case PEngine::AI::BTNSSuccess:
				return nullptr;
			case PEngine::AI::BTNSFailure:
				return nullptr;
			default:
				return nullptr;
			}
		}

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
		}

		virtual void OnStart() override
		{
		}

		virtual void OnEnd() override
		{
		}

		virtual void OnInitialized() override
		{

		}
	
		virtual void OnUninitialized() override
		{
		}

		virtual void OnReset() override
		{
		}

	};
	*/

	/**
	* @brief loops thougth all the nodes but if one returns failure this node will also return failure and no more child nodes will be processed
	*/
	class BTN_BTNCB_Sequance : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNode* SelectNextNode() override
		{
			switch (GetState())
			{
			case PEngine::AI::BTNSPending:
				return nullptr;
			case PEngine::AI::BTNSRunning:
				if (m_currentNodeIndex >= GetChildCount()) { return nullptr; }
				return GetChild(m_currentNodeIndex).get(); //exit to current node in the sequance
			case PEngine::AI::BTNSSuccess:
				return nullptr;
			case PEngine::AI::BTNSFailure:
				return nullptr;
			default:
				return nullptr;
			}
		}

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (GetChildCount() > m_currentNodeIndex && GetChild(m_currentNodeIndex)->GetState() != BehaviourTreeNodeState::BTNSPending) //so we only get the state after a node has been exacuted
			{
				if (GetChild(m_currentNodeIndex)->GetState() == BehaviourTreeNodeState::BTNSFailure) //if a child node fails we fail
				{
					return BehaviourTreeNodeState::BTNSFailure;
				}

				if (GetChild(m_currentNodeIndex)->GetState() == BehaviourTreeNodeState::BTNSSuccess)
				{
					m_currentNodeIndex++; //moves us to the next node
					GetChild(m_currentNodeIndex)->ResetNode(); //resets that node just incase

					if (m_currentNodeIndex >= GetChildCount())
					{
						return BehaviourTreeNodeState::BTNSSuccess;
					}
				}
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}

		virtual void OnStart() override
		{
			if (m_currentNodeIndex == 0) { GetChild(m_currentNodeIndex)->ResetNode(); }
		}

		virtual void OnReset() override
		{
			m_currentNodeIndex = 0;
			ResetAllChildren();
		}

	private:
		unsigned int m_currentNodeIndex = 0;
	};

	/**
	* @brief loops thougth all the nodes but if one returns success this node will also return success and no more child nodes will be processed
	*/
	class BTN_BTNCB_Fallback : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNode* SelectNextNode() override
		{
			switch (GetState())
			{
			case PEngine::AI::BTNSPending:
				return nullptr;
			case PEngine::AI::BTNSRunning:
				if (m_currentNodeIndex >= GetChildCount()) { return nullptr; }
				return GetChild(m_currentNodeIndex).get(); //exit to current node in the sequance
			case PEngine::AI::BTNSSuccess:
				return nullptr;
			case PEngine::AI::BTNSFailure:
				return nullptr;
			default:
				return nullptr;
			}
		}

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (GetChildCount() > 0 && GetChild(m_currentNodeIndex)->GetState() != BehaviourTreeNodeState::BTNSPending) //so we only get the state after a node has been exacuted
			{
				if (GetChild(m_currentNodeIndex)->GetState() == BehaviourTreeNodeState::BTNSSuccess) //if a child node fails we fail
				{
					return BehaviourTreeNodeState::BTNSSuccess;
				}

				if (GetChild(m_currentNodeIndex)->GetState() == BehaviourTreeNodeState::BTNSFailure)
				{
					m_currentNodeIndex++; //moves us to the next node
					GetChild(m_currentNodeIndex)->ResetNode();

					if (m_currentNodeIndex >= GetChildCount()) //if we 
					{
						return BehaviourTreeNodeState::BTNSFailure;
					}
				}
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}

		virtual void OnStart() override
		{
			if (m_currentNodeIndex == 0) { GetChild(m_currentNodeIndex)->ResetNode(); }
		}

		virtual void OnReset() override
		{
			m_currentNodeIndex = 0;
			ResetAllChildren();
		}

	private:
		unsigned int m_currentNodeIndex = 0;
	};

	/**
	* @brief if provided with a set of blackboard conditions and if one of them returns false it will exit to the second child added to it otherwise it will exit to the first one
	*/
	class BTN_BTNCB_BlackboardConditional : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	public:
		virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
		{
			for (const auto& pair : inputKeysAndBlackboardKeys)
			{
				m_blackboardIndexes.push_back(pair.second);
			}
		}

	protected:
		virtual BehaviourTreeNode* SelectNextNode() override
		{
			switch (GetState())
			{
			case PEngine::AI::BTNSPending:
				return nullptr; //nullptr = exit toparent or root node
			case PEngine::AI::BTNSRunning:
				if (m_LastConditionNode >= GetChildCount()) { return nullptr; }
				return GetChild(m_LastConditionNode).get(); //this will make it function like a root node
			case PEngine::AI::BTNSSuccess:
				return nullptr;
			case PEngine::AI::BTNSFailure:
				return nullptr;
			default:
				return nullptr;
			}
		}

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (m_LastConditionNode >= 0) //a valid selection has been made
			{
				return BehaviourTreeNodeState::BTNSSuccess;
			}
			else
			{
				m_LastConditionNode = 0; //in this example 0 == true
				PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>();

				for (size_t i = 0; i < m_blackboardIndexes.size(); i++)
				{
					if((bool)blackboard->GetVar(i) == false)
					{
						m_LastConditionNode = 1; //in this example 1 == false
					}
				}
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}

		virtual void OnReset() override
		{
			m_LastConditionNode = -1;
			ResetAllChildren();
		}

	private:
		int m_LastConditionNode = -1; //if -1 no bool selection has beed done, if 0 true child has been selected, if 1 false child has beed selected.
		std::vector<unsigned int> m_blackboardIndexes = std::vector<unsigned int>();
	};

	/**
	* @brief exacutes the first child and if it returns sucess it will exacute the second otherwise it will exacute the third
	*/
	class BTN_BTNCB_ChildConditional : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNode* SelectNextNode() override
		{
			switch (GetState())
			{
			case PEngine::AI::BTNSPending:
				return nullptr; //nullptr = exit toparent or root node
			case PEngine::AI::BTNSRunning:
				if (m_LastConditionNode >= GetChildCount()) { return nullptr; }
				return GetChild(m_LastConditionNode).get(); //this will make it function like a root node
			case PEngine::AI::BTNSSuccess:
				return nullptr;
			case PEngine::AI::BTNSFailure:
				return nullptr;
			default:
				return nullptr;
			}
		}

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (GetChildCount() > m_LastConditionNode)
			{
				if (m_LastConditionNode == 0) //we are still waiting on child 0 to provide us our awnser
				{
					if (GetChild(m_LastConditionNode)->GetState() == BehaviourTreeNodeState::BTNSSuccess)
					{
						m_LastConditionNode = 1; //good
					}

					if (GetChild(m_LastConditionNode)->GetState() == BehaviourTreeNodeState::BTNSFailure)
					{
						m_LastConditionNode = 2; //bad
					}

					return BehaviourTreeNodeState::BTNSRunning;
				}
				else
				{
					return GetChild(m_LastConditionNode)->GetState();
				}
			}
			else
			{
				return BehaviourTreeNodeState::BTNSFailure;
			}


			return BehaviourTreeNodeState::BTNSRunning;
		}

		virtual void OnReset() override
		{
			m_LastConditionNode = 0;
			ResetAllChildren();
		}

	private:
		unsigned int m_LastConditionNode = 0; //if -1 no bool selection has beed done, if 0 true child has been selected, if 1 false child has beed selected.
	};


	/**
	* @brief forces the tree to wait till the time has passed
	*/
	class BTN_Wait : public virtual BehaviourTreeNode
	{
	public:
		float m_delay = 1.0f;

	protected:
		float m_currentElapseedTime = 0;

		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			m_currentElapseedTime += delta;

			if (m_currentElapseedTime >= m_delay)
			{
				m_currentElapseedTime = 0;
				return BehaviourTreeNodeState::BTNSSuccess;
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}

		virtual void OnReset() override
		{
			m_currentElapseedTime = 0;
		}
	};


	/**
	* @brief failure = success, success = failure
	*/
	class BTN_BTNCB_DecoratorInvert : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (GetChild(0)->GetStateFromLastReset() == BehaviourTreeNodeState::BTNSSuccess)
			{
				return BehaviourTreeNodeState::BTNSFailure;
			}

			if (GetChild(0)->GetStateFromLastReset() == BehaviourTreeNodeState::BTNSFailure)
			{
				return BehaviourTreeNodeState::BTNSSuccess;
			}


			return BehaviourTreeNodeState::BTNSRunning;
		}
	};

	/**
	* @brief success = failure
	*/
	class BTN_BTNCB_DecoratorAlwaysFail : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			if (GetChild(0)->GetStateFromLastReset() == BehaviourTreeNodeState::BTNSSuccess)
			{
				return BehaviourTreeNodeState::BTNSFailure;
			}

			if (GetChild(0)->GetStateFromLastReset() != BehaviourTreeNodeState::BTNSPending)
			{
				return GetChild(0)->GetStateFromLastReset();
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}
	};


	/**
	* @brief failure = success
	*/
	class BTN_BTNCB_DecoratorAlwaysSuccess : public virtual BTN_BehaviourTreeNodeChildBearing
	{
	protected:
		virtual BehaviourTreeNodeState OnUpdate(double delta) override
		{
			std::shared_ptr<BehaviourTreeNode> childInQuestion = GetChild(0);

			if (childInQuestion->GetStateFromLastReset() == BehaviourTreeNodeState::BTNSFailure)
			{
				return BehaviourTreeNodeState::BTNSSuccess;
			}

			if (childInQuestion->GetStateFromLastReset() != BehaviourTreeNodeState::BTNSPending)
			{
				return GetChild(0)->GetStateFromLastReset();
			}

			return BehaviourTreeNodeState::BTNSRunning;
		}
	};

}
}