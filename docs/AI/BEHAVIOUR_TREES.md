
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


## Enum states
- BTNSPending: has yet to be exacuted and or has been reset to default. This isnt standered for behaviour trees as when a node is reset it useally gose to the success state and this is also the state it starts on but having this distinction makes it easy to understand what parts of the tree are active in debugging and inpratice there is no diffrance between pendding and success.
- BTNSRunning: The node is currently exacuting its logic.
- BTNSSuccess: The node has sucessfully exacuted all its logic and tasks.
- BTNSFailure: The node has failed in one of its tasks or logic.

<br>


## Variables
| public BehaviourTreeAgent Variables                              | Meaning                                                                                                                                                                                                                                                    | default value |
|------------------------------------------------------------------|------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------|
| bool m_continueousProcessing                                     | If true and if m_backPropagationProcessing is false then it will always exacute the tree from the root but if both are false it will exacute from the root till it hits a runing leaf node. Once that node is no loger runnig it will go back to the root. | true          |
| bool m_backPropagationProcessing                                 | If true it will atttempt to get back to the root by going backwards down the path it took to the leaf node but if it encounts a running node it will do the tree from there insted.                                                                        | true          |

<br>


## Functions

| public BehaviourTreeAgent Functions                                                                                                 | Job                                                                                                                                                                                                                                                |
|-------------------------------------------------------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| void SetTree(std::shared_ptr\<BehaviourTreeNode\> root)                                                                             | Attaches a tree asset to the agent by the root of the tree.                                                                                                                                                                                        |
| void ProcessTree(double delta, BehaviourTreeNode** lastNode, std::stack<BehaviourTreeNode*>* treeStack)                             | Walks the tree down, and exacute nodes along the way, until it hits a dead end at which point the tree can no longer be processed at all unless back propagated.                                                                                   |
| void DoBackProagationOnTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack)                                 | Walks the tree up travleing towards the root, without exacution, as far as possible untill we find a node we can continue exacution from at which point we dont exacute it but we do stop                                                          |
| void DoResetOfTree(BehaviourTreeNode* rootnode, std::stack<BehaviourTreeNode*>* treeStack, bool onlyResetIfDoneWithLastNode = true) | Walks the tree all the way back to the root, without exacution, reguardless of any obsticals or points lower down that are more suitable to end on. Generally this is bad and should only be used on trees that do not lose memory on node resets. |


<br>


| public BehaviourTreeNode Functions                                                               | Job                                                                                                                                                                                                                                                                                                                                                                           |
|--------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| void StartNode(BehaviourTreeAgent* agent)                                                        | An agent function that is meant to run the protected function OnStart and links it to the behaviour tree agent running it as well as set the nodes state to running.                                                                                                                                                                                                          |
| void UpdateNode(double delta)                                                                    | An agent function that is meant to run the protected funtion OnUpdate and provides it with a delta time.                                                                                                                                                                                                                                                                      |
| void EndNode()                                                                                   | An agent function that is meant to stop the node from being correctly exacuteable and runs the protected funtion on end.                                                                                                                                                                                                                                                      |                                                                                                                                                                                                              |
| void SetState(BehaviourTreeNodeState state)                                                      | Can be used to set the state of any behaviour tree node at anytime althougth it is recommend that the state is set thougth OnUpdate and the state can not be set to pending.                                                                                                                                                                                                  |
| BehaviourTreeNodeState GetStateFromLastReset()                                                   | Can be used to obtain the state of a node before its last reset which is very useful for back propagating behavior trees.                                                                                                                                                                                                                                                     |
| BehaviourTreeNodeState GetState()                                                                | Used to get the state of a behaviour tree node and if the state equals pending then this means the node has yet to be exacuted or it has been reseted.                                                                                                                                                                                                                        |
| void FlushStateFromLastReset()                                                                   | Erases the infomation tha can be returend from GetStateFromLastReset so the next thime that is runned it will return pending.                                                                                                                                                                                                                                                 |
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

## Usage examples
### creating a behavior node
This cover how you would create a basic behavior tree node which can then exacute things on the npc.
```
#include <ai_behaviour_system.h>

class BTN_KillPlayerWAHAHAHAAAA : public virtual PEngine::AI::BehaviourTreeNode //give it a diffrent name
{
private:
    unsigned int m_blackboardIdOfEnt = 0;
    PEngine::Entity* m_entToKill = nullptr;

public:
    virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
    {
        m_blackboardIdOfEnt = inputKeysAndBlackboardKeys["playerToKill"]; //we dont assign m_entToKill because we can bot actually access the blackboard within this function
    }

    virtual void OnInitialized() override //we can access the blackboard in this function tho
    {
        PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>(); //this is how you access blackboard

        m_entToKill = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEnt); //this is how you get a var out without having to cast the blackboard
    }

    virtual PEngine::AI::BehaviourTreeNodeState OnUpdate(double delta) override
    {
        m_agent->GetEntity()->GetComponent<PEngine::AI::NavigationAgent>()->MoveTo(m_entToKill->GetComponent<PEngine::Transform>()->GetPosition());

        if (glm::distance(m_agent->GetEntity()->GetComponent<PEngine::Transform>()->GetPosition(), m_entToKill->GetComponent<PEngine::Transform>()->GetPosition()) <= 0.25f) //close enougth to kill
        {
            m_entToKill->Delete(); //KILLLLLL
            return PEngine::AI::BehaviourTreeNodeState::BTNSSuccess; //the job was done
        }

        return PEngine::AI::BehaviourTreeNodeState::BTNSRunning; //the job is in progress
    }

}
```

### creating a behavior tree
To create a behavior tree you must create a header file in your project. This file will contain the code for the tree within a function.

If the behaviour tree bellow is applyed to an npc it will result in an npc that will first heal the player before stabing them in the back and killing them,

```
std::shared_ptr<PEngine::AI::BehaviourTreeNode> GetExampleBehaviourTree(unsigned int playerBloackboardId) //the function will return the root node and the tree can be added only using that node
{
	std::shared_ptr<PEngine::AI::BTN_BehaviourTreeNodeChildBearing> rootNode = std::make_shared<PEngine::AI::BTN_BehaviourTreeNodeChildBearing>(); //root //yes this is the root node
    {
        std::shared_ptr<game::AI::BTN_BTNCB_Sequance> mainSequance = std::make_shared<game::AI::BTN_BTNCB_Sequance>(); //root -> sequance
        rootNode->AddChild(mainSequance);
        {

            std::shared_ptr<game::AI::BTN_HealThePlayer> healPly = std::make_shared<game::AI::BTN_HealThePlayer>(); //sequance -> heal player
            healPly->SetBlackboardData({["playerToHeal"] = playerBloackboardId, });
            mainSequance->AddChild(healPly);

            std::shared_ptr<game::AI::BTN_KillPlayerWAHAHAHAAAA> killPly = std::make_shared<game::AI::BTN_KillPlayerWAHAHAHAAAA>(); //sequance -> kill player
            killPly->SetBlackboardData({["playerToKill"] = playerBloackboardId, });
            mainSequance->AddChild(killPly);
        }
    }


    return root
}
```

### adding a behavior tree to an entity
To add a behavior tree to an entity you must first have an entity preferably with some sort of navigation agent.

```
std::shared_ptr<PEngine::AI::BehaviourTreeAgent> treeAgent = m_scene->AddEntity()->AddComponent<PEngine::AI::BehaviourTreeAgent>(); //this is not the navigation agent it is the BehaviourTreeAgent which dose not do navigation
std::shared_ptr<game::AI::AiTargetBlackboard> blackboard = m_scene->AddEntity()->AddComponent<game::AI::AiTargetBlackboard>(); //inherits from BlackbordBase

    unsigned int playerObjectIndex = 0;

blackboard.SetVar(playerObjectIndex, playerObject)

treeAgent.SetTree(GetExampleBehaviourTree(playerObjectIndex)); //yes this is how you add a behavior tree to the agent

//setting you can mess with to cater it to your needs
treeAgent.m_backPropagationProcessing = false; //if true: if true the bahavior tree will work its way back up the tree after exacuting a behavior node. This can greatly add to reaction time
treeAgent.m_continueousProcessing = false; //if true: faster reaction times for AI and slowe game over all 

```


<br>

## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description                                                                                                                                                                                                                            |
|-----------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 1.0.0                           | created base systems for behaviour tree logic which is important for the AI that will be needed in the demos. It however is not finshed as the control flow nodes have yet to be made.                                                 |
| version 1.1.0                           | Fixed massive bugs which hindered normal tree progression by adding means to get the state of a node before it was reseted and by segmenting the process tree function into smaller parts, i.e made back propagation its own function. |

<br>


## Reflective writings <br>
### Reflection 1.0.0 <br>
#### What was developed <br>
The base nodes for a behaviour tree system was one of the more primary features developed within this inital version and there are currtly two types of these nodes, one that can have child nodes and one that can not. There is also an agent which is capable of processing a tree of these nodes in two diffrent ways and this can be used to better meet the prefrences of the game developers.

The nodes arew also cabable of being in one of four states, which is a tipical for behavior trees as they useally have three which are running,success and failure [^1], with the fourth state being a pending state which was added to aid with any debugging issues that could come up by making a clear distension between what nodes are active and what ones are not. 

<br>


#### How I feel about this <br>
I feel like a lot of good work was done here in terms of creating the base AI systems however I can not currently test this work because the unit testing system still has yet to be added and there currently is no game so I am a little worried about how well it well work in pratice.

<br>


#### Evaluration of work <br>
A lot of the function in the tree nodes, such as start and end, are not ones you can find in tipical behaviour tree implentations [^2] but they are useful for creating tasks like getting entities around an NPC and then walking to all the entities, a task like this would only need to get the entites once till its completed and the on start function helps ferclitate that functionality and so dose the on end and on reset funtions which can be use to rest counter with the definative knowlage they ned to be reseted.

The tree agents them selfs however function a lot like many behaviour tree systems and it also has a level of flexablity that a lot of other behaviour tree agents dosent making it more capable at meeting a game developers needs.

<br>


#### Conclusion <br>
The behaviour tree system has an array of many features that many other implmentations dont have these may end up casing a slight slow down since it is more logic that needs to be exacuted but it is more user friendly. A lot of other work was also put into making it user friendly, such as the extra node state, as well.

Theres also a solid destination between child capable nodes and nodes which are ment to contain behaviour only which will help in limiting confusion.

<br>


#### Next steps <br>
Next I would like to make the control flow nodes but I left this as an open task for other AI developers to do should they wish to do but if I ennd up with no other tasks next week I will end up doing this reguardless.

<br>


## Relevant Sources
- [Behaviour Trees: The Cornerstone of Modern Game AI \| AI 101](https://www.youtube.com/watch?v=6VBCXvfNlCM)
- [AI for Games, Third Edition, 3rd Edition](https://learning.oreilly.com/library/view/ai-for-games/9781351053280/)

<br>

[^1] Ögren, P. (2019). What is a Behavior Tree and How do they work? (BT intro part 1). [online] YouTube. Available at: https://www.youtube.com/watch?v=DCZJUvTQV5Q [Accessed 20 Apr. 2026].
[^2] Epic games (2026). Behavior Tree in Unreal Engine - Quick Start Guide | Unreal Engine 5.7 Documentation | Epic Developer Community. [online] Epic Games Developer. Available at: https://dev.epicgames.com/documentation/unreal-engine/behavior-tree-in-unreal-engine---quick-start-guide [Accessed 20 Apr. 2026].

<br>


>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First Created: 13/3/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last Updated: 6/5/2026.