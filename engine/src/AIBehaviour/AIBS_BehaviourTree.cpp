
#include <AIBehaviourSystem.h>

void PEngine::AI::BehaviourTreeAgent::Update(float deltatime)
{
	if (m_continueousProcessing == true)
	{
		m_treeDepth = std::stack<BehaviourTreeNode*>();
	}


	if (m_backPropagationProcessing == false)
	{
		ProcessTreeDownOnly(deltatime, m_treeRootNode.get(), &m_treeDepth);
	}
	else
	{
		ProcessTreeWithBackProagation(deltatime, m_treeRootNode.get(), &m_treeDepth);
	}
}

void PEngine::AI::BehaviourTreeAgent::SetTree(std::shared_ptr<BehaviourTreeNode> root)
{
	m_treeRootNode = root;
}


void PEngine::AI::BehaviourTreeAgent::ProcessTreeWithBackProagation(double delta, BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack)
{
	while ((treeStack->top()->GetState() == BehaviourTreeNodeState::BTNSSuccess || treeStack->top()->GetState() == BehaviourTreeNodeState::BTNSFailure) && treeStack->empty() == false) //propagate backwards
	{
		treeStack->top()->ResetNode();
		treeStack->pop();
	}

	if (treeStack->empty() == true) //so we have somthing to start from
	{
		treeStack->push(rootnode);
	}

	BehaviourTreeNode* newCurrentNode = nullptr;

	while (treeStack->top() != nullptr && treeStack->top() != newCurrentNode) //keep going down untill we hit nullpty or dead end
	{
		treeStack->top()->StartNode(this);
		treeStack->top()->UpdateNode(delta);

		newCurrentNode = treeStack->top()->SelectNextNode();

		if (newCurrentNode != nullptr) //we didnt hit null
		{
			if (treeStack->top() != newCurrentNode) //contine going deeper
			{
				newCurrentNode->EndNode();
				treeStack->push(newCurrentNode);

				newCurrentNode = nullptr; //se we can keep going deeper in the tree
			}
		}
		else //early fast one stage back propagation
		{
			treeStack->pop();
		}
	} 
}

void PEngine::AI::BehaviourTreeAgent::ProcessTreeDownOnly(double delta, BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack)
{
	if (treeStack->empty() == true)
	{
		treeStack->push(rootnode);
	}

	BehaviourTreeNode* newCurrentNode = nullptr;

	while (treeStack->top() != nullptr && treeStack->top() != newCurrentNode)
	{
		treeStack->top()->StartNode(this);
		treeStack->top()->UpdateNode(delta);
		
		BehaviourTreeNode* newCurrentNode = treeStack->top()->SelectNextNode();

		if (treeStack->top() != newCurrentNode)
		{
			treeStack->top()->EndNode();
			treeStack->push(newCurrentNode);
			newCurrentNode = nullptr;
		}
	}

	if (treeStack->top() == nullptr) //nullptr in this tree means go back to root
	{
		while (treeStack->empty() == false) //fast way back to root
		{
			treeStack->top()->ResetNode();
			treeStack->pop();
		}
	}
}



PEngine::AI::BehaviourTreeNode::BehaviourTreeNode()
{
}

PEngine::AI::BehaviourTreeNode::~BehaviourTreeNode()
{
}


void PEngine::AI::BehaviourTreeNode::StartNode(BehaviourTreeAgent* agent)
{
	m_agent = agent;

	SetState(BehaviourTreeNodeState::BTNSRunning);
	OnStart();
}

void PEngine::AI::BehaviourTreeNode::UpdateNode(double delta)
{
	SetState(OnUpdate(delta));
}

void PEngine::AI::BehaviourTreeNode::EndNode()
{
	OnEnd();

	m_agent = nullptr;
}


void PEngine::AI::BehaviourTreeNode::ResetNode()
{
	if (m_currentState != BehaviourTreeNodeState::BTNSPending)
	{
		OnReset();
		SetState(BehaviourTreeNodeState::BTNSPending);
	}
}


void PEngine::AI::BehaviourTreeNode::SetState(PEngine::AI::BehaviourTreeNodeState state)
{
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
		return nullptr; //nullptr = exit to a new node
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


void PEngine::AI::BehaviourTreeNode::OnStart()
{
}

void PEngine::AI::BehaviourTreeNode::OnEnd()
{
}

PEngine::AI::BehaviourTreeNodeState PEngine::AI::BehaviourTreeNode::OnUpdate(double delta)
{
	return BehaviourTreeNodeState::BTNSPending;
}

void PEngine::AI::BehaviourTreeNode::OnReset()
{
}



std::shared_ptr<PEngine::AI::BehaviourTreeNode> PEngine::AI::BehaviourTreeNodeChildBearing::GetChild(unsigned int index)
{
	return m_children[index];
}

unsigned int PEngine::AI::BehaviourTreeNodeChildBearing::GetChildCount()
{
	return m_children.size();
}


void PEngine::AI::BehaviourTreeNodeChildBearing::AddChild(std::shared_ptr<BehaviourTreeNode> child)
{
	m_children.push_back(child);
}

void PEngine::AI::BehaviourTreeNodeChildBearing::RemoveChild(std::shared_ptr<BehaviourTreeNode> child)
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

void PEngine::AI::BehaviourTreeNodeChildBearing::RemoveAllChild()
{
	m_children.clear();
}

PEngine::AI::BehaviourTreeNode* PEngine::AI::BehaviourTreeNodeChildBearing::SelectNextNode()
{
	switch (GetState())
	{
	case PEngine::AI::BTNSPending:
		return nullptr; //nullptr = exit to a new node
	case PEngine::AI::BTNSRunning:
		return GetChild(0).get(); //this will make it fubnction like a root node
	case PEngine::AI::BTNSSuccess:
		return nullptr;
	case PEngine::AI::BTNSFailure:
		return nullptr;
	default:
		return nullptr;
	}
}