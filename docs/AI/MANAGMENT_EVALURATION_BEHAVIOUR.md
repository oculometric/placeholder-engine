
# namespace: PEngine::AI; enums: MEBManagerNodeChainState; classes: MEBManagerNode, MEBManagerAgent

## Overview
| class object | AI | copyable and moveable | instantiable |
|--------------|----|-----------------------|--------------|

These classes act as the base elements required for creating a managment evaluration behaviour AI which is a fast lightweight AI behavior system I created. MEBManagerNode are not the behavior states of the system instead they contain small simple tasks like in GOAP and these tasks are combind thougth a process know as evaluration in a way that will lead to the current behaviour. This dose have its weaknesses such as debuging being a pain due to behaviour not really being a fully tangiable thing anymore butit is also really fast and somewhat easy to pick up. 

## Types
All types should be in PEngine::AI

| Types                                                                      | Meaning                                                                                        |
|----------------------------------------------------------------------------|------------------------------------------------------------------------------------------------|
| enum MEBManagerNodeChainState                                              | An enum containing data about the scopes.                                                      |
| class MEBManagerNode                                                       | A MEB node with start,end and update support.                                                  |
| class MEBManagerAgent : public virtual Component                           | A agent capable of evalurating and exacuting the MEB nodes.                                    |

<br>


## enum states
- MEBMNCSNone: Is not linked to any other mangers in a scope.
- MEBMNCSChainStart: The start of a scope.
- MEBMNCSChainMiddle: Points inbetween a the start and end of a scope
- MEBMNCSChainEnd: The end of a scope.

<br>


## Variables
| public MEBManagerAgent Variables     | Meaning                                                                                                                         | defaul value |
|--------------------------------------|---------------------------------------------------------------------------------------------------------------------------------|--------------|
| bool m_canEval                       | if true managers can be evalurated and the current behaviour can be changed, if false the current behaviour can not be change.  | true         |
| bool m_canExec                       | if true the current behaviour can not be exacuted effectivly frezzeing the AI.                                                  | true         |

<br>


## Functions

| public MEBManagerAgent Functions                                                                     | Job                                                                                                                                                                                                                                                   |
|------------------------------------------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| bool IsManagerUnderAgent(std::shared_ptr\<MEBManagerNode\> manager)                                  | If a manager contains this agent it will return true otherwise it will return false.                                                                                                                                                                  |
| std::shared_ptr\<MEBManagerNode\> GetManagerByIndex(unsigned int index)                              | Gets a manager under the agent by its index. If index is not valid nullptr will be returned.                                                                                                                                                          |
| unsigned int GetIndexOfManager(std::shared_ptr\<MEBManagerNode\> manager)                            | Gets the index of a manager but if the manager is not under the agent it will return unsigned int max.                                                                                                                                                |
| unsigned int GetManagerCount()                                                                       | Gets the total number of managers under the agent.                                                                                                                                                                                                    |
| int AddChainScopeStart()                                                                             | Chain scopes are useful for muiltythreading MEB AIs and for ensuring valid evaluration althougth muiltythreaded AI support is not currently implmented it is still a nice feature to have, incase it is added down the line and it is simple to make. |
| int AddChainScopeEnd()                                                                               | Ends a chain scope.                                                                                                                                                                                                                                   |
| int AddEvaluationScopeStart()                                                                        | Starts an evaluration scope which is not ment to contain any scopes apart from EvaluationSubSectionScopes. Evaluration managers can access the last of these scopes created before thay were added and evalurate the managers in these scopes.        |
| int AddEvaluationScopeEnd()                                                                          | Ends an evaluration scope.                                                                                                                                                                                                                            |
| int AddEvaluationSubSectionScopeStart(unsigned int subSecId)                                         | Should only be created in EvaluationScopes theses allow managers to evalurate only a sub section of a scope and the result of that sub section evlauration will be the only part visible to the evalration scope its in.                              |
| int AddEvaluationSubSectionScopeEnd(unsigned int subSecId)                                           | Ends a EvaluationSubSectionScope and also sothing worth noting a EvaluationSubSectionScope dosent have to end befor anater begins and they can overlap.                                                                                               |
| unsigned int AddManager(std::shared_ptr\<MEBManagerNode\> node)                                      | Adds a manager to the agent.                                                                                                                                                                                                                          |
| unsigned int AddEvalManager(std::shared_ptr\<MEBManagerNode\> node)                                  | Adds a evaluration manager to the agent which will evalurate the managers in the last evaluration scope. SHOULD ONLY BE MADE IN NO SCOPE OR A CHAIN SCOPE.                                                                                            |
| unsigned int AddEvalManagerWintSubSec(std::shared_ptr\<MEBManagerNode\> node, unsigned int subSecId) | Adds a evaluration manager to the agent which will evalurate the managers in a sub section the last evaluration scope. SHOULD ONLY BE MADE IN NO SCOPE OR A CHAIN SCOPE AND IT SHOULD BE ADDED BEFORE EVALURATION MANAGERS .                          |

<br>

| public BehaviourTreeNode Functions                                                               | Job                                                                                                                                                                                                                                                                                                                                                                           |
|--------------------------------------------------------------------------------------------------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| void InitLoad(MEBManagerAgent* agent)                                                            | A function made for agent use that links the manager to the agent.                                                                                                                                                                                                    |
| void BlockMoveToExecutionForCycle()                                                              | A function made to be used in evaluration to block a manager from being exacutable untill the next update cycle.                                                                                                                                                      |
| void ResetMoveState()                                                                            | A function made for agent use that makes a manager re-exacutable.                                                                                                                                                                                                     |
| void AssessMoveResponce()                                                                        | A function made for agent use that runs the stat or end functions based on if the manager has been moved to or from exacution.                                                                                                                                        |
| bool IsAllowedToExecute()                                                                        | Tells you if a manager can be exacuted or not.                                                                                                                                                                                                                        |
| virtual void SetBlackboardData(std::map\<std::string, unsigned int\> inputKeysAndBlackboardKeys) | Tells the node where useful blackboard data it might want access to is. The string is the node understandable name of where the data is and the int is the is the index of the var location in the blackboard using the unknown blackboard type var access functions. |
| virtual void EvaluationStart(unsigned int index, float delta)                                    | Should be overriden by custom made managers to ethier self evalurate and exacute BlockMoveToExecutionForCycle if said self evaluration fails, or to evalureate external managers.                                                                                     |
| virtual void EvaluationEnd(unsigned int index, float delta)                                      | If a manager is evalurating other managers BlockMoveToExecutionForCycle should be put in here.                                                                                                                                                                        |
| virtual void SetEvaluationScope(unsigned int start, unsigned int end)                            | A funstion made to be used by evalurational managers that provides the manager with the scope of other managers it will be working with.                                                                                                                              |
| virtual void OnUpdate(float delta, unsigned int index)                                           | Updates the manager if it was able to make it to or if it was able to stay in exacution.                                                                                                                                                                              |

| protected BehaviourTreeNode Functions | Job                                                       |
|---------------------------------------|-----------------------------------------------------------|
| virtual void OnInitialized()          | Gets exacuted when the manager is first loaded in.        |
| virtual void OnUninitialized()        | Gets exacuted when the manager is unloaded.               |
| virtual void OnStart()                | Gets exacuted when the manager is added to exacution.     |
| virtual void OnEnd()                  | Gets exacuted when the manager is removed from exacution. |

<br>

## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description % Rationale                                                                                                                                                   |
|-----------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 0.0.1                           | created base systems for MEB behaviour logic which is important for the AI that will be needed in the demos. It however is not finshed as the evalurators yet to be made. |


<br>

## Relevant Sources
- [Behaviour Trees: The Cornerstone of Modern Game AI \| AI 101](https://www.youtube.com/watch?v=6VBCXvfNlCM)
- [AI for Games, Third Edition, 3rd Edition](https://learning.oreilly.com/library/view/ai-for-games/9781351053280/)
- [What is a Behavior Tree and How do they work? (BT intro part 1)](https://www.youtube.com/watch?v=DCZJUvTQV5Q)


<br>

>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk | First Created: 13/3/2026 Last Updated: 16/3/2026.