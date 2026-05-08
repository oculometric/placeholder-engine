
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
	BehaviourTreeNodeState resetState = BehaviourTreeNodeState::BTNSPending;

	if (newState == resetState) { return; }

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
		OnReset();
		SetState(resetState);
	}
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

void PEngine::AI::BTN_BehaviourTreeNodeChildBearing::RemoveAllChild()
{
	m_children.clear();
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



void PEngine::AI::BehaviourTreeAgent::SetTree(std::shared_ptr<BehaviourTreeNode> root)
{
	m_treeRootNode = root;
}


void PEngine::AI::BehaviourTreeAgent::ProcessTreeWithBackProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack)
{
	while (treeStack->empty() == false && treeStack->top()->SelectNextNode() == nullptr) //propagate backwards
	{ //SelectNextNode be able to work without start or update being exacuted before it because of this but that dosent mean it cant be effected by thoese functions
		treeStack->top()->ResetNode();
		treeStack->pop();
	}

	if (treeStack->empty() == true) //so we have somthing to start from
	{
		treeStack->push(rootnode);
	}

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

			if (newCurrentNode != nullptr)
			{
				if ((*lastNode) != newCurrentNode) //if the next node is NOT the current node end selection of the current node and select the new current node
				{
					treeStack->top()->EndNode();
					treeStack->push(newCurrentNode);
				}
			}
			else
			{
				(*lastNode) = nullptr;
				treeStack->top()->EndNode(); //ends the node
			}
		}
	} while (treeStack->top() != nullptr && treeStack->top() != (*lastNode));
}

void PEngine::AI::BehaviourTreeAgent::ProcessTreeWithForwardProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack, std::vector<BehaviourTreeNode*>* resetArray)
{
	if (treeStack->empty() == true) //so we have somthing to start from
	{
		treeStack->push(rootnode);
	}

	do
	{
		if (resetArray->empty() == false && (treeStack->size() < resetArray->size() && treeStack->top() != (*resetArray)[treeStack->size() - 1])) //reset old branch of tree if it isnt exacuting anymore
		{
			for (size_t i = treeStack->size() - 1; i < resetArray->size(); i++) //gose thougth all the parts that need to be reseted
			{
				(*resetArray)[i]->ResetNode();
			}
			resetArray->clear();
		}

		if (treeStack->top() != nullptr)
		{
			if ((*lastNode) != treeStack->top()) //last node is used to make sure we dont run start node more then once
			{
				BehaviourTreeAgent* agentCaller = this;
				treeStack->top()->StartNode(agentCaller);
			}

			treeStack->top()->UpdateNode(delta);

			BehaviourTreeNode* nextNode = treeStack->top()->SelectNextNode(); //select next node
			(*lastNode) = treeStack->top(); //set last node to current node

			if ((*lastNode) != nextNode) //if the next node is NOT the current node end selection of the current node and select the next node/new current node
			{
				treeStack->top()->EndNode();
				treeStack->push(nextNode);
			}
		}
	} while (treeStack->top() != nullptr && treeStack->top() != (*lastNode)); //if we are forced to go back to the root or we are no longer navagating down the tree, end the loop

	if (treeStack->top() == nullptr) //nullptr in this tree means go back to root
	{
		(*lastNode) = nullptr;
		resetArray->resize(treeStack->size());

		while (treeStack->empty() == false) //fast way back to root
		{
			(*resetArray)[treeStack->size() - 1] = treeStack->top(); //load active section of tree into reset array
			treeStack->pop();
		}
	}
}


void PEngine::AI::BehaviourTreeAgent::Update(float deltatime)
{
	if (m_continueousProcessing == true) //dont use this with back proagation because it will just be the same as Forward but it will be more demanding for the cpu
	{
		m_treeDepth.top()->EndNode();
		m_treeDepth = std::stack<BehaviourTreeNode*>();
		m_lastNode = nullptr;
	}


	if (m_backPropagationProcessing == false)
	{
		ProcessTreeWithForwardProagation(deltatime, m_treeRootNode.get(), &m_lastNode, &m_treeDepth, &m_resetBuffer);
	}
	else
	{
		ProcessTreeWithBackProagation(deltatime, m_treeRootNode.get(), &m_lastNode, &m_treeDepth);
	}
}