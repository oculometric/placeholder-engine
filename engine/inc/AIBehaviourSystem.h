
#include <stack>
#include <vector>

#include <component.h>

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 9/3/2026. Last updated 12/3/2026.                                     *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

//I GOT SOMETING TO DO YESSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS

namespace PEngine
{
namespace AI
{
	class BlackbordBase : public virtual Component
	{
	public:
		BlackbordBase();
		virtual ~BlackbordBase();

		virtual void SetVar(unsigned int key, void* value);
		virtual void* GetVar(unsigned int key);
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

		void SetTree(std::shared_ptr<BehaviourTreeNode> root);
		
		void ProcessTreeWithBackProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack);
		void ProcessTreeWithForwardProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack, std::vector<BehaviourTreeNode*>* resetArray);

	private:
		std::shared_ptr<BehaviourTreeNode> m_treeRootNode = nullptr;

		BehaviourTreeNode* m_lastNode = nullptr;
		std::stack<BehaviourTreeNode*> m_treeDepth = std::stack<BehaviourTreeNode*>();
		std::vector<BehaviourTreeNode*> m_resetBuffer = std::vector<BehaviourTreeNode*>();

	};

	class BehaviourTreeNode
	{
	public:
		BehaviourTreeNode();
		virtual ~BehaviourTreeNode();

		void StartNode(BehaviourTreeAgent* agent);
		void UpdateNode(double delta);
		void EndNode();

		void ResetNode();

		void SetState(BehaviourTreeNodeState state);
		BehaviourTreeNodeState GetState();

		virtual BehaviourTreeNode* SelectNextNode();

	protected:
		BehaviourTreeAgent* m_agent = nullptr;

		virtual void OnStart();
		virtual void OnEnd();
		virtual BehaviourTreeNodeState OnUpdate(double delta); ///decide if we should cointine running or not and ai behaviour gose in here

		virtual void OnReset(); ///if true and a node is capable of it the reseting oparation will be recursive

	private:
		BehaviourTreeNodeState m_currentState = BehaviourTreeNodeState::BTNSPending;
	};

	class BehaviourTreeNodeChildBearing : public virtual BehaviourTreeNode
	{
	public:
		std::shared_ptr<BehaviourTreeNode> GetChild(unsigned int index);
		unsigned int GetChildCount();

		void AddChild(std::shared_ptr<BehaviourTreeNode> child);
		void RemoveChild(std::shared_ptr<BehaviourTreeNode> child);
		void RemoveAllChild();
	protected:
		virtual BehaviourTreeNode* SelectNextNode() override;

	private:
		std::vector<std::shared_ptr<BehaviourTreeNode>> m_children = std::vector<std::shared_ptr<BehaviourTreeNode>>();
	};
}
}