#pragma once

#include <string>
#include <vector>
#include <stack>
#include <map>

#include "component.h"

/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 9/3/2026. Last updated 06/5/2026.                                     *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

//I GOT SOMETING TO DO YESSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSSS

//create own verual table for searalization

namespace PEngine
{
namespace AI
{
	class MEBManagerAgent;
	class BehaviourTreeAgent;

	/**
	* @brief Contains all the blackboard data. 
	*/
	class BlackbordBase : public virtual Component
	{
	public:
		BlackbordBase();
		virtual ~BlackbordBase();

		/**
		* @brief A way to set infomation in the blackboard without the need of casting.
		*/
		virtual void SetVar(unsigned int key, void* value);

		/**
		* @brief A way to get infomation out of the blackboard without the need of casting.
		*/
		virtual void* GetVar(unsigned int key);
	};

	/**
	* @brief Used to say the order in which oparations should be exacuted for MEB 
	*/
	enum MEBManagerNodeChainState
	{
		MEBMNCSNone, ///Dose not rely on the order of managers around it.
		MEBMNCSChainStart, ///Relys on the managers after it but not the ones before it.
		MEBMNCSChainMiddle, ///Relys on the order of the managers around it.
		MEBMNCSChainEnd, ///Rely on the order of managers before it.
	};

	/**
	* @brief The MEB manager node.
	*/
	class MEBManagerNode 
	{
	public:
		MEBManagerNodeChainState m_chainState = MEBManagerNodeChainState::MEBMNCSNone;
		
		MEBManagerNode& operator=(const MEBManagerNode& t) = delete;

		MEBManagerNode();
		virtual ~MEBManagerNode();


		/**
		* @brief loads the manager.
		* 
		* @param[agent] agent: The agent this manager has been loaded into;
		*/
		void InitLoad(MEBManagerAgent* agent);


		/**
		* @brief stops node from being exacutable for a while
		*/
		void BlockMoveToExecutionForCycle();

		/**
		* @brief makes the node exacable again.
		*/
		void ResetMoveState();


		/**
		* @brief Finds out if on start or on end should run based on if we have been moved to exacuteion or not.
		*/
		void AssessMoveResponce();

		/**
		* @brief Finds out if we are allowed to exacute.
		* 
		* @return A bool that will be true if we can exacute.
		*/
		bool IsAllowedToExecute();


		/**
		* @brief loads in blackboard data.
		*
		* @param[inputKeysAndBlackboardKeys] inputKeysAndBlackboardKeys: the human readable keys and the blackboard keys.
		*/
		virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys);


		/**
		* @brief This function is designed to be mainly used by normal managers.
		*
		* @param[index] index: Our index in the agent.
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void EvaluationStart(unsigned int index, float delta);

		/**
		* @brief This function is designed to be mainly used by evalurator managers to decied if a manager needs to run.
		*
		* @param[index] index: Our index in the agent.
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void EvaluationEnd(unsigned int index, float delta);

		/**
		* @brief Sets the scope of data that the evaluration manager has to wokr with.
		*
		* @param[start] start: The start point of the scope.
		* @param[end] end: The end point of the scope.
		*/
		virtual void SetEvaluationScope(unsigned int start, unsigned int end);

		/**
		* @brief The update function that updates the nodes of MEB.
		*
		* @param[index] index: Our index in the agent.
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void OnUpdate(float delta, unsigned int index);

	protected:
		/**
		* @brief Gets exacuted when the node is loaded.
		*/
		virtual void OnInitialized();

		/**
		* @brief Gets exacuted when the node is unloaded.
		*/
		virtual void OnUninitialized();

		/**
		* @brief Gets exacuted when the node starts running.
		*/
		virtual void OnStart();

		/**
		* @brief Gets exacuted when the node stops running.
		*/
		virtual void OnEnd();


	protected:
		MEBManagerAgent* m_agent = nullptr;

	private:
		bool m_runInExecutionStage = true;
		bool m_lastAssessmentOfActiveness = false;
	};

	/**
	* @brief The processer responceible for dictating what current MEB behaviour should and shouldnt be active.
	*/
	class MEBManagerAgent : public virtual Component
	{
	public:
		bool m_canEval = true;
		bool m_canExec = true;

		/**
		* @brief Identifyies if a manager exsists in a agent.
		*
		* @param[manager] manager: A shared_ptr for the node we are looking for;
		*
		* @return true if the node was found false if it wasnt.
		*/
		bool IsManagerUnderAgent(std::shared_ptr<MEBManagerNode> manager);

		/**
		* @brief Gets a manager by its index.
		*
		* @param[index] index: The index of the manager we are looking for or nullptr.
		*
		* @return The manger or nullptr.
		*/
		std::shared_ptr<MEBManagerNode> GetManagerByIndex(unsigned int index);

		/**
		* @brief Gets a index of a manager
		*
		* @param[manager] manager: A shared_ptr for the node we are getting the index of.
		* 
		* @return The manager index or unsigned int limit if the manager could not be found.
		*/
		unsigned int GetIndexOfManager(std::shared_ptr<MEBManagerNode> manager);

		/**
		* @brief Gets the total number of managers
		* 
		* @return The total number of managers.
		*/
		unsigned int GetManagerCount();


		/**
		* @brief Starts a chain scope which supports children.
		*
		* @return Tree/scope depth with the section added.
		*/
		int AddChainScopeStart();

		/**
		* @brief Ends a chain scope.
		*
		* @return Tree/scope depth now that the scope ended.
		*/
		int AddChainScopeEnd();


		/**
		* @brief Starts an evaluration scope; THESE DO NOT SUPPORT CHILD SCOPES UNLESS THEY ARE EVAL SUBSECTION SCOPES.
		* 
		* @return Tree/scope depth with the section added.
		*/
		int AddEvaluationScopeStart();

		/**
		* @brief Ends an evaluration scope.
		* 
		* @return Tree/scope depth now that the scope ended.
		*/
		int AddEvaluationScopeEnd();

		/**
		* @brief Starts an evaluration scope; THESE SHOULD ONLY BE ADDED UNDER AN EVALURATION SCOPE
		* 
		* @return Tree/scope depth with the section added.
		*/
		int AddEvaluationSubSectionScopeStart(unsigned int subSecId);

		/**
		* @brief Ends an evaluration scope.
		* 
		* @return Tree/scope depth now that the scope ended.
		*/
		int AddEvaluationSubSectionScopeEnd(unsigned int subSecId);


		/**
		* @brief Adds a normal manager.
		* 
		* @param[node] node: A shared_ptr for the node being added.
		* 
		* @return manager index
		*/
		unsigned int AddManager(std::shared_ptr<MEBManagerNode> node);

		/**
		* @brief Adds a eval manager; THESE SHOULD ONLY BE ADDED OUTSIDE OF EVAL SCOPES THEY SHOULD ONLY BE ADDED NEXT TO THEM.
		* 
		* @param[node] node: A shared_ptr for the node being added.
		* 
		* @return manager index
		*/
		unsigned int AddEvalManager(std::shared_ptr<MEBManagerNode> node);

		/**
		* @brief Adds a eval manager with a desanated sub section for it to only evalurate; THESE SHOULD ONLY BE ADDED OUTSIDE OF EVAL SCOPES THEY SHOULD ONLY BE ADDED NEXT TO THEM.
		* 
		* @param[node] node: A shared_ptr for the node being added.
		* 
		* @return manager index
		*/
		unsigned int AddEvalManagerWithSubSec(std::shared_ptr<MEBManagerNode> node, unsigned int subSecId);
	protected:

		/**
		* @brief Evaluates a manager and decieds if it can be allowed to exacute.
		*
		* @param[index] index: The index of the manager we are evalurating;
		* @param[delta] delta: The time that passed between frames;
		*/
		void Evaluate(unsigned int index, float delta);

		/**
		* @brief Exacuts a manager if it can.
		*
		* @param[index] index: The index of the manager we are attempting to exacute;
		* @param[delta] delta: The time that passed between frames;
		*/
		void Execute(int index, float delta);


		/**
		* @brief The update function that updates the behaviour tree.
		*
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void Update(float deltatime) override;

	private:
		std::vector<std::shared_ptr<MEBManagerNode>> m_managers = std::vector<std::shared_ptr<MEBManagerNode>>();

		std::map<unsigned int,std::vector<unsigned int>> m_evalSubSectionScopes = std::map<unsigned int, std::vector<unsigned int>>();
		unsigned int m_evalScopeStartPoint = 0;
		unsigned int m_evalScopeEndPoint = 0;

		int m_chainScopeIndex = 0;
		bool m_startedChainScope = false;
		bool m_endedChainScope = false;
	};


	/**
	* @brief All the possible states of a behaviour node.
	*/
	enum BehaviourTreeNodeState
	{
		BTNSPending, ///waiting for exacuteion and is basiclly a copy of the sucess state apart from that
		BTNSRunning, ///is exacuting
		BTNSSuccess, ///is done exacuting and it worked
		BTNSFailure, ///is done exacuting and it failed
	};

	/**
	* @brief nodes for the behaviour tree that cant support children.
	*/
	class BehaviourTreeNode
	{
	public:
		BehaviourTreeNode();
		virtual ~BehaviourTreeNode();

		BehaviourTreeNode& operator=(const BehaviourTreeNode& t) = delete;

		/**
		* @starts the exacution of this node.
		* 
		* @param[agent] agent: The agent the BehaviourTreeNode is in.
		*/
		void StartNode(BehaviourTreeAgent* agent);

		/**
		* @brief updates the exacuteion of this node.
		* 
		* @param[delta] delta: The time that has passed between frames.
		*/
		void UpdateNode(double delta);

		/**
		* @brief stops node from being exacuteable.
		*/
		void EndNode();


		/**
		* @brief Resets the node.
		*/
		void ResetNode();

		/*
		* @brief makes it so that the state of the node before its last reset is delete the function GetStateFromLastReset will return pending after that
		*/
		void FlushStateFromLastReset();


		/**
		* @brief Set the nodes current state. Note state should not be set to pending, reset should be used for that.
		* 
		* @param[state] state: The new node state.
		*/
		void SetState(BehaviourTreeNodeState state);

		/**
		* @brief Obtain the state of the node.
		* 
		* @return Current state.
		*/
		BehaviourTreeNodeState GetState();


		/**
		* @brief Obtain the state of the node before its last reset.
		* 
		* @return Current state.
		*/
		BehaviourTreeNodeState GetStateFromLastReset();


		/**
		* @brief This function based on the current state will decide what node in the tree should be exacuted next.
		*
		* @return The next node to be exacuted or nullptr to go back or this to not change nodes.
		*/
		virtual BehaviourTreeNode* SelectNextNode();

		/**
		* @brief loads in blackboard data.
		*
		* @param[inputKeysAndBlackboardKeys] inputKeysAndBlackboardKeys: the human readable keys and the blackboard keys.
		*/
		virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys);

	protected:
		BehaviourTreeAgent* m_agent = nullptr;

		/**
		* @brief Runs when the node is first entered.
		*/
		virtual void OnStart();

		/**
		* @brief Runs when the node is exited.
		*/
		virtual void OnEnd();

		/**
		* @brief Runs when the behaviour tree component is updated.
		*/
		virtual BehaviourTreeNodeState OnUpdate(double delta); ///decide if we should cointine running or not and ai behaviour gose in here

		/**
		*@brief Runs when the node is first loaded and connected to the tree.
		*/
		virtual void OnInitialized();

		/**
		*@brief Runs when the node is disconnected from the agent for the last time.
		*/
		virtual void OnUninitialized() {};


		/**
		*@brief Runs when the node enters the pending state.
		*/
		virtual void OnReset(); ///if true and a node is capable of it the reseting oparation will be recursive

	private:
		BehaviourTreeNodeState m_stateFromLastReset = BehaviourTreeNodeState::BTNSPending;
		BehaviourTreeNodeState m_currentState = BehaviourTreeNodeState::BTNSPending;
		bool m_initialized = false;
	};

	/**
	* @brief A behaviour tree node capable of supporting children by its self it will act as a rrot node.
	*/
	class BTN_BehaviourTreeNodeChildBearing : public virtual BehaviourTreeNode
	{
	public:
		BTN_BehaviourTreeNodeChildBearing& operator=(const BTN_BehaviourTreeNodeChildBearing& t) = delete;


		/**
		* @brief The update function that updates the behaviour tree.
		* 
		* @param[index] index: The index of the child you want to get.
		* 
		* @return A shared ptr to the child.
		*/
		std::shared_ptr<BehaviourTreeNode> GetChild(unsigned int index);

		/**
		* @brief Gets all the children.
		* 
		* @return The count of all children.
		*/
		unsigned int GetChildCount();


		/**
		* @brief adds a child to this node.
		* 
		* @param[child] child: A shared_ptr of the child you want to add.
		*/
		void AddChild(std::shared_ptr<BehaviourTreeNode> child);

		/**
		* @brief removes a child from this node.
		*
		* @param[child] child: A shared_ptr of the child you want to remove.
		*/
		void RemoveChild(std::shared_ptr<BehaviourTreeNode> child);

		/**
		* @brief Removes all children
		*/
		void RemoveAllChildren();

		/**
		* @brief Reset all children
		*/
		void ResetAllChildren();

	protected:

		/**
		* @brief selects the next node the tree should go to.
		*/
		virtual BehaviourTreeNode* SelectNextNode() override;

		virtual void OnReset() override;

	private:
		std::vector<std::shared_ptr<BehaviourTreeNode>> m_children = std::vector<std::shared_ptr<BehaviourTreeNode>>();
	};

	/**
	* @brief The processor respocible for processing the behaviour tree.
	*/
	class BehaviourTreeAgent : public virtual Component
	{
	public:
		bool m_backPropagationProcessing = true; //if true when a task is done we go back up the tree till we reach a node that isnt finshed //if false we start at the top of the tree
		bool m_continueProccessing = true; //if starting at top of tree do we do so on every cycle (if true) or only when a leaf node is done (if false)

		/**
		* @brief The update function that updates the behaviour tree.
		* 
		* @param[root] root: The root of the tree this BehaviourTreeAgent is responcible for proceesing.
		*/
		void SetTree(std::shared_ptr<BehaviourTreeNode> root);

		/**
		* @brief dose one update of the behaviour tree and without anything else like back propagation the tree will get stuck
		*
		* @param[delta] delta: The time that passed between frames.
		* @param[lastNode] lastNode: The last node exacuted.
		* @param[treeStack] treeStack: A stack of all the nodes exacuted/the current branch of the tree that was followed.
		*/
		void ProcessTree(double delta, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack);


		/**
		* @brief moves the tree pointer as far back as it will go before it finds something else that needs processing
		* 
		* @param[rootnode] rootnode: The root of the tree.
		* @param[treeStack] treeStack: A stack of all the nodes exacuted/the current branch of the tree that was followed.
		*/
		void DoBackProagationOnTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack);


		/**
		* @brief moves the tree pointer to the start reguardless of anything blocking it (IN THIS ONLY MEMORY BASE NODES SHOULD BE USED)
		*
		* @param[rootnode] rootnode: The root of the tree.
		* @param[treeStack] treeStack: A stack of all the nodes exacuted/the current branch of the tree that was followed.
		*/
		void DoResetOfTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack, bool onlyResetIfDoneWithLastNode = true);
		
	protected:
		/**
		* @brief The update function that updates the behaviour tree.
		* 
		* @param[deltatime] deltatime: The time that passed between frames.
		*/
		virtual void Update(float deltatime) override;

	private:
		std::shared_ptr<BehaviourTreeNode> m_treeRootNode = nullptr;

		BehaviourTreeNode* m_lastNode = nullptr;
		std::stack<BehaviourTreeNode*> m_treeDepth = std::stack<BehaviourTreeNode*>();

	};

}
}