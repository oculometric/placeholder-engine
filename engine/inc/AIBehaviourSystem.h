
#include <stack>
#include <vector>

#include "Component"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 9/3/2026. Last updated 11/3/2026.                                     *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

//I GOT SOMETING TO DO YESSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS

namespace Penguin
{
namespace AI
{
	class BlackbordBase : public virtual Component
	{
	public:
		BlackbordBase();
		virtual ~BlackbordBase();

		virtual void SetVar(unsigned int key, void* value);
		virtual void void* GetVar(unsigned int key);
	};


	class MEBManagerNode : public virtual Component
	{
		
	};

	class MEBManagerAgent
	{

	};

	enum BehaviourTreeNodeState
	{
		BTNSPending, //wainthing for exacuteion
		BTNSRunning,
		BTNSSuccess,
		BTNSFailure,
	};

	class BehaviourTreeAgent : public virtual Component
	{
	public:
		bool m_continueousProcessing = false;
		bool m_backPropagationProcessing = false; //if false when a task is done we go back up the tree till we reach a node that isnt finshed

	protected:
		virtual void Update(float deltatime) override;

		void SetTree(BehaviourTreeNode* root);
		
		void ProcessTreeWithBackProagation(BehaviourTreeAgent* rootnode, std::stack<BehaviourTreeAgent*>* treeStack);
		void ProcessTreeDownOnly(BehaviourTreeAgent* currentNode, BehaviourTreeAgent* lastNode);

	private:
		BehaviourTreeNode* m_treeRootNode = nullptr;
		BehaviourTreeNode* m_currentNode = nullptr;
		BehaviourTreeNode* m_lastNode = nullptr;
		std::stack<BehaviourTreeAgent*> m_treeDepth = std::stack<BehaviourTreeAgent*>();


	};

	class BehaviourTreeNode
	{
	public:
		void BeginNode();
		void ContineNode(double delta);

		BehaviourTreeNodeState GetState();

	protected:
		virtual void OnStart();
		virtual void OnEnd(double delta);
		virtual void OnUpdate();

		BehaviourTreeNode* SelectNode(BehaviourTreeNodeState);

	private:
		BehaviourTreeNodeState m_currentState = BehaviourTreeNodeState::BTNSPending;
	};

	class BehaviourTreeNodeChildBearing : public virtual BehaviourTreeNode
	{
	public:
		void AddChild(BehaviourTreeNode* child);
		void RemoveChild(BehaviourTreeNode* child);
		void RemoveAllChild();
		BehaviourTreeNode* GetChild();

	private:
		std::vector<BehaviourTreeNodeChildBearing*> m_children std::vector<BehaviourTreeNodeChildBearing*>();
	};
}
}