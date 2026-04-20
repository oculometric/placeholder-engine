
# namespace: PEngine::AI; enums: BehaviourTreeNodeState; classes: BehaviourTreeNode, BTN_BehaviourTreeNodeChildBearing, BehaviourTreeAgent

## Overview
| class object | AI | copyable and moveable | instantiable |
|--------------|----|-----------------------|--------------|

These classes act as the base elements required for creating a behaviour tree with BehaviourTreeNode required for making leaf nodes AKA behaviour nodes and BTN_BehaviourTreeNodeChildBearing nodes being required for making nodes capable of supporting children for the use of logic/control flow lastly the BehaviourTreeAgent is responcible for exacuting the tree in the NPC.

## Types
All types should be in PEngine::AI

| Types                                                                      | Meaning                                                                                        |
|----------------------------------------------------------------------------|------------------------------------------------------------------------------------------------|
| enum BehaviourTreeNodeState                                                | An enum containing all the possible states of a behaviour tree node.                           |
| class BehaviourTreeNode                                                    | A behaviour tree node with start,end and update support but no child capablitites.             |
| class BTN_BehaviourTreeNodeChildBearing : public virtual BehaviourTreeNode | A child capable behaviour tree node.                                                           |
| class BehaviourTreeAgent : public virtual Component                        | Can exacute and process a behaviour tree and it can also be added as a Component to the entity |


<br>


## enum states
- BTNSPending: has yet to be exacuted and or has been reset to default. This isnt standered for behaviour trees as when a node is reset it useally gose to the success state and this is also the state it starts on but having this distinction makes it easy to understand what parts of the tree are active in debugging and inpratice there is no diffrance between pendding and success.
- BTNSRunning: The node is currently exacuting its logic.
- BTNSSuccess: The node has sucessfully exacuted all its logic and tasks.
- BTNSFailure: The node has failed in one of its tasks or logic.

<br>


## Variables
| public BehaviourTreeAgent Variables                              | Meaning                                                                                                                                                                             | default value |
|------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------|
| bool m_continueousProcessing                                     | if true it will always redo the tree from the root which will give the AI a faster reaction time but it will also increese demand on the CPU                                        | false         |
| bool m_backPropagationProcessing                                 | if true it will atttempt to get back to the root by going backwards down the path it took to the leaf node but if it encounts a ruuning node it will do the tree from there insted. | false         |

<br>


## Functions

| public BehaviourTreeAgent Functions                                                                                                                                                                    | Job                                                                                                                     |
|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------|
| void SetTree(std::shared_ptr\<BehaviourTreeNode\> root)                                                                                                                                                | Attaches a tree asset to the agent by the root of the tree.                                                             |
| void ProcessTreeWithBackProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack)                                                 | When a node is sucessul or failed it will walk the tree backwards looking for new task example: root < leefParent <leef |
| void ProcessTreeWithForwardProagation(double delta, BehaviourTreeNode* rootnode, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack, std::vector<BehaviourTreeNode*>* resetArray) | When a node is sucessul or failed it will look for a new task from the root. example root > rootChild > leef            |

<br>

| public BehaviourTreeNode Functions                                                               | Job                                                                                                                                                                                                                                                                                                                                                                           |
|--------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| void StartNode(BehaviourTreeAgent* agent)                                                        | An agent function that is meant to run the protected function OnStart and links it to the behaviour tree agent running it as well as set the nodes state to running.                                                                                                                                                                                                          |
| void UpdateNode(double delta)                                                                    | An agent function that is meant to run the protected funtion OnUpdate and provides it with a delta time.                                                                                                                                                                                                                                                                      |
| void EndNode()                                                                                   | An agent function that is meant to stop the node from being correctly exacuteable and runs the protected funtion on end.                                                                                                                                                                                                                                                      |                                                                                                                                                                                                              |
| void SetState(BehaviourTreeNodeState state)                                                      | Can be used to set the state of any behaviour tree node at anytime althougth it is recommend that the state is set thougth OnUpdate and the state can not be set to pending.                                                                                                                                                                                                  |
| BehaviourTreeNodeState GetState();                                                               | Used to get the state of a behaviour tree node and if the state equals pending then this means the node has yet to be exacuted or it has been reseted.                                                                                                                                                                                                                        |
| virtual BehaviourTreeNode* SelectNextNode()                                                      | Used to select the next node of the tree and if this is returned it dosent chage the node currently exacuting and if nullptr is returned it attempts to get back up to the root. This will return nullptr by default if the state dosent equal running and for the running state it will return this. If overrinden it should always work based on what the current state is. |
| virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys);  | Tells the node where useful blackboard data it might want access to is. The string is the node understandable name of where the data is and the int is the is the index of the var location in the blackboard using the unknown blackboard type var access functions.                                                                                                         |

| protected BehaviourTreeNode Functions                                                            | Job                                                                                                                                                                                                                                                                                                                                                                           |
|--------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| virtual void OnStart();                                                                          | A function that can be overriden for custom leaf nodes which gets exacuted when the node begins exacution, the nodes state at this point will be running.                                                                                                                                                                                                                     |
| virtual void OnEnd();                                                                            | A function that can be overriden for custom leaf nodes which is exacuted which is exacuted when the node stops exacution.                                                                                                                                                                                                                                                     |
| virtual BehaviourTreeNodeState OnUpdate(double delta);                                           | A function that can be overriden for custom leaf nodes which continuelessly gets exacuted on tick after on start has been exacuted as long as on end has not been exacuted this function also provides the delta time between frames and it can return a state which will end up becoming the new node state.                                                                 |                                                                                                                                                                                                              |
| virtual void OnInitialized();                                                                    | Gets exacuted when the node is first connected to a tree agent and it is very useful for setting up inital propities.                                                                                                                                                                                                                                                         |
| virtual void OnUninitialized();                                                                  | Gets exacuted when the node is disconnect from the tree agent for the last time. THE TREE AGENT WILL NOT BE VALID AT THIS POINT.                                                                                                                                                                                                                                              |
| virtual void OnReset();                                                                          | A function that can be overriden for custom parent nodes that gets exacted when the nodes state gose back to pending. should be used to reset things like the sequance index in a sequance node.                                                                                                                                                                              |

<br>


| public BTN_BehaviourTreeNodeChildBearing Functions                | Job                                                                                                                     |
|-------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------|
| std::shared_ptr\<BehaviourTreeNode\> GetChild(unsigned int index) | Gets a child that is connceted to it by its index.                                                                      |
| unsigned int GetChildCount()                                      | Gets the total amout of children and can be used with GetChild and a for loop to access all children.                   |
| void AddChild(std::shared_ptr\<BehaviourTreeNode\> child)         | Adds a child under this node.                                                                                           |
| void RemoveChild(std::shared_ptr\<BehaviourTreeNode\> child)      | Removes a child from under this node or dose nothing if the child in question can not be found.                         |
| void RemoveAllChild();                                            | Removes all children under this node.                                                                                   |

This class also contains all of BehaviourTreeNodes functions as well and if not used with anything it will act as a root node.

## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description % Rationale                                                                                                                                                                |
|-----------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 0.0.1                           | created base systems for behaviour tree logic which is important for the AI that will be needed in the demos. It however is not finshed as the control flow nodes have yet to be made. |


<br>

## Relevant Sources
- [Behaviour Trees: The Cornerstone of Modern Game AI \| AI 101](https://www.youtube.com/watch?v=6VBCXvfNlCM)
- [AI for Games, Third Edition, 3rd Edition](https://learning.oreilly.com/library/view/ai-for-games/9781351053280/)
- [What is a Behavior Tree and How do they work? (BT intro part 1)](https://www.youtube.com/watch?v=DCZJUvTQV5Q)


<br>

>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk | First Created: 13/3/2026 Last Updated: 15/3/2026.