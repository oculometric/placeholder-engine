
#include <ai_behaviour_system.h>

PEngine::AI::BehaviourTreeNode::BehaviourTreeNode()
{
}

PEngine::AI::BehaviourTreeNode::~BehaviourTreeNode()
{
	OnUninitialized();
}


void PEngine::AI::BehaviourTreeNode::StartNode(BehaviourTreeAgent* agent)
{
	m_agent = agent;

	BehaviourTreeNodeState startingState = BehaviourTreeNodeState::BTNSRunning;

	SetState(startingState);

	if (m_initialized == false)
	{
		OnInitialized();
		m_initialized = true;
	}

	OnStart();
}

void PEngine::AI::BehaviourTreeNode::UpdateNode(double delta)
{
	BehaviourTreeNodeState newState = OnUpdate(delta);
	SetState(newState);
}

void PEngine::AI::BehaviourTreeNode::EndNode()
{
	OnEnd();

	m_agent = nullptr;
}


void PEngine::AI::BehaviourTreeNode::ResetNode()
{
	BehaviourTreeNodeState resetState = BehaviourTreeNodeState::BTNSPending;

	if (m_currentState != resetState)
	{
		m_stateFromLastReset = m_currentState;
		m_currentState = resetState;

		OnReset();
		SetState(resetState);
	}
}

void PEngine::AI::BehaviourTreeNode::FlushStateFromLastReset()
{
	BehaviourTreeNodeState resetState = BehaviourTreeNodeState::BTNSPending;

	m_stateFromLastReset = resetState;
}


void PEngine::AI::BehaviourTreeNode::SetState(PEngine::AI::BehaviourTreeNodeState state)
{
	BehaviourTreeNodeState resetState = BehaviourTreeNodeState::BTNSPending;

	if (state == resetState) { return; }
	m_currentState = state;
}

PEngine::AI::BehaviourTreeNodeState PEngine::AI::BehaviourTreeNode::GetState()
{
	return m_currentState;
}

PEngine::AI::BehaviourTreeNodeState PEngine::AI::BehaviourTreeNode::GetStateFromLastReset()
{
	return m_stateFromLastReset;
}


PEngine::AI::BehaviourTreeNode* PEngine::AI::BehaviourTreeNode::SelectNextNode()
{
	switch (m_currentState)
	{
	case PEngine::AI::BTNSPending:
		return nullptr; //nullptr = exit to parent or root node
	case PEngine::AI::BTNSRunning:
		return this; //this continue exacuting this mode
	case PEngine::AI::BTNSSuccess:
		return nullptr;
	case PEngine::AI::BTNSFailure:
		return nullptr;
	default:
		return nullptr;
	}
}

void PEngine::AI::BehaviourTreeNode::SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys)
{
}


void PEngine::AI::BehaviourTreeNode::OnStart()
{
}

void PEngine::AI::BehaviourTreeNode::OnEnd()
{
}

PEngine::AI::BehaviourTreeNodeState PEngine::AI::BehaviourTreeNode::OnUpdate(double delta)
{
	return BehaviourTreeNodeState::BTNSRunning;
}

void PEngine::AI::BehaviourTreeNode::OnReset()
{
}

void PEngine::AI::BehaviourTreeNode::OnInitialized()
{
}



std::shared_ptr<PEngine::AI::BehaviourTreeNode> PEngine::AI::BTN_BehaviourTreeNodeChildBearing::GetChild(unsigned int index)
{
	return m_children[index];
}

unsigned int PEngine::AI::BTN_BehaviourTreeNodeChildBearing::GetChildCount()
{
	return static_cast<unsigned int>(m_children.size());
}


void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::AddChild(std::shared_ptr<BehaviourTreeNode> child)
{
	m_children.push_back(child);
}

void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::RemoveChild(std::shared_ptr<BehaviourTreeNode> child)
{
	for (size_t i = 0; i < m_children.size(); i++)
	{
		if (m_children[i].get() == child.get())
		{
			m_children.erase(m_children.begin() + i);
			
			i--;
			if (i < 0) { i = 0; }
			if (i > m_children.size()) { return; }
		}
	}
}

void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::RemoveAllChildren()
{
	m_children.clear();
}

void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::ResetAllChildren()
{
	for (size_t i = 0; i < m_children.size(); i++)
	{
		m_children[i]->ResetNode();
	}
}

PEngine::AI::BehaviourTreeNode* PEngine::AI::BTN_BehaviourTreeNodeChildBearing::SelectNextNode()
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

void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::OnReset()
{
	//ResetAllChildren();
}


void PEngine::AI::BehaviourTreeAgent::SetTree(std::shared_ptr<BehaviourTreeNode> root)
{
	m_treeRootNode = root;
}


void PEngine::AI::BehaviourTreeAgent::ProcessTree(double delta, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack)
{
	do
	{
		if (treeStack->top() != nullptr)
		{
			if ((*lastNode) != treeStack->top()) //last node is used to make sure we dont run start node more then once
			{
				BehaviourTreeAgent* agentCaller = this;
				treeStack->top()->StartNode(agentCaller);
			}

			treeStack->top()->UpdateNode(delta);

			BehaviourTreeNode* newCurrentNode = treeStack->top()->SelectNextNode(); //select next node
			(*lastNode) = treeStack->top(); //set last node to current node

			if ((*lastNode) != newCurrentNode) //if the next node is NOT the current node end selection of the current node and select the new current node
			{
				treeStack->top()->EndNode();
				treeStack->push(newCurrentNode);
			}
		}
	} while (treeStack->top() != nullptr && treeStack->top() != (*lastNode));
}

void PEngine::AI::BehaviourTreeAgent::DoBackProagationOnTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack)
{
	while (treeStack->empty() == false && (treeStack->top() == nullptr || treeStack->top()->SelectNextNode() == nullptr)) //propagate backwards
	{ //SelectNextNode be able to work without start or update being exacuted before it because of this but that dosent mean it cant be effected by thoese functions
		if (treeStack->top() != nullptr)
		{
			treeStack->top()->ResetNode();
		}

		treeStack->pop();
	}

	if (treeStack->empty() == true) //so we have somthing to start from
	{
		treeStack->push(rootnode);
	}
}

void PEngine::AI::BehaviourTreeAgent::DoResetOfTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack, bool onlyResetIfDoneWithLastNode)
{
	bool canGo = (treeStack->top() == nullptr) || (onlyResetIfDoneWithLastNode == false);

	while (treeStack->empty() == false && canGo == true) //propagate backwards
	{ //SelectNextNode be able to work without start or update being exacuted before it because of this but that dosent mean it cant be effected by thoese functions
		if (treeStack->top() != nullptr)
		{
			treeStack->top()->ResetNode();
		}

		treeStack->pop();
	}
}


void PEngine::AI::BehaviourTreeAgent::Update(float deltatime)
{
	if (m_backPropagationProcessing == true)
	{
		DoBackProagationOnTree(m_treeRootNode.get(), &m_treeDepth);
		ProcessTree(deltatime, &m_lastNode, &m_treeDepth);
	}
	else
	{
		DoResetOfTree(m_treeRootNode.get(), &m_treeDepth, !m_continueProccessing);
		ProcessTree(deltatime, &m_lastNode, &m_treeDepth);
	}
}