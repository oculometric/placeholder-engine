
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

| public MEBManagerNode Functions                                                                  | Job                                                                                                                                                                                                                                                                                                                                                                           |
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

| protected MEBManagerNode Functions    | Job                                                       |
|---------------------------------------|-----------------------------------------------------------|
| virtual void OnInitialized()          | Gets exacuted when the manager is first loaded in.        |
| virtual void OnUninitialized()        | Gets exacuted when the manager is unloaded.               |
| virtual void OnStart()                | Gets exacuted when the manager is added to exacution.     |
| virtual void OnEnd()                  | Gets exacuted when the manager is removed from exacution. |

<br>


## Usage examples
### creating a behaviour node
To create a MEB node that is only for exacution (not for the evaluration of other nodes) you must first create a class that inherits from PEngine::AI::MEBManagerNode like so:

```
class MEB_ThingNode : public virtual PEngine::AI::MEBManagerNode, public virtual IntEvalInteface //it will become the ent
{
private:
    unsigned int m_blackboardIdOfEntToStealFrom = 0;
    PEngine::Entity* m_ent = nullptr;

protected:
    virtual void SetBlackboardData(std::map<std::string, unsigned int> inputKeysAndBlackboardKeys) override
    {
        m_blackboardIdOfEntToStealFrom = inputKeysAndBlackboardKeys["ent"];
    }
    
    virtual void OnInitialized() override //runs when the agent (MEBManagerAgent) can be accessed 
    {
        PEngine::AI::BlackbordBase* blackboard = m_agent->GetEntity()->GetComponent<PEngine::AI::BlackbordBase>(); //this is how you access blackboard

        m_ent = (PEngine::Entity*)blackboard->GetVar(m_blackboardIdOfEntToStealFrom); //this is how you get a var out without having to cast the blackboard
    }

    virtual void OnStart() override //will run when added to exacution
    {
        //do nothing
    }

    virtual void OnUpdate(float delta, unsigned int index) override //runs when exacuteing
    {
        m_agent->GetEntity()->SetEntityName(m_ent->GetEntityName());
        m_ent->Delete();
        m_ent = nullptr;

    }

    virtual void OnEnd() override //runs when exacution ends
    {
        
    }

    virtual int ReturnIntForEvaluration() override //for highest eval
    {
        if(m_ent == nullptr) { return -1; }

        if (glm::distance(m_agent->GetEntity()->GetComponent<PEngine::Transform>()->GetPosition(), m_ent->GetComponent<PEngine::Transform>()->GetPosition()) <= 0.25f)
        {
            return 10; //high chance of getting exacuted
        }

        return -1; //dosent get exacuted
    }

}

```

### using scopes
In MEB there are three types of scopes and the scopes are how you define what manager should be evalurated by what evalurators (and evalurators are just managers with some small changes).

```
void LoadMEBExamlpleBehaviourSet(MEBManagerAgent* agent, unsigned int spottedBoolBlackboardId)
{
    agent->AddEvaluationScopeStart(); //all manager added after this will be in this scope
    {
        AddEvaluationSubSectionScopeStart(0);
        {
            AddManager(std::make_shared<MEB_KillThem>());
        }
        AddEvaluationSubSectionScopeEnd(0);

        AddManager(std::make_shared<MEB_WanderUniqueForTime>());
        AddManager(std::make_shared<MEB_ThingNode>());
    }
    agent->AddEvaluationScopeEnd(); //end the scope

    std::shared_ptr<MEB_MN_BlackboardCondBlock> ifNode = std::make_shared<MEB_MN_BlackboardCondBlock>() //best to be orded in the order the scopes end
    ifNode.SetBlackboardData({["spotted"] = spottedBoolBlackboardId});
    agent->AddEvalManagerWithSubSec(ifNode, 0)

    agent->AddEvalManager(std::make_shared<MEB_MN_HighestEvalurator>()); //evaluration managers are added NOT inside of any scopes apart from chain scopes which makes organization and debugging and muiltythreading easier.
}

```

<br>


## Revisions/Updates
All updates, revisions and bug fixes to component go here

| Revision                                | Description % Rationale                                                                                                                                                   |
|-----------------------------------------|---------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| version 1.0.0                           | created base systems for MEB behaviour logic which is important for the AI that will be needed in the demos. It however is not finshed as the evalurators yet to be made. |
| version 1.0.1                           | fixed spelling issues.                                                                                                                                                    |


<br>


## Reflective writings <br>
### Reflection 1.0.0 <br>
#### What was developed <br>
All the base logic and classes needed for the managment evaluration behaviour sytem was created which is an AI system I designed my self to be fast and efficent. The base evlurators however still have yet to be made. 

<br>


#### How I feel about this <br>
I feel like this is a prety good start so far but I do also think more work a needs to be done to actaully make this behaviour system useable in games such as createing base evalurator node.

<br>


#### Evaluration of work <br>
This work adds a behaviour system I origanlly created within unity to our game engie the unity version was about 50 percent faster than unity behaviour trees and this speed diffrance is why it is being added to the project, because it is really fast.

The system dose have its issues when it comes to some parts, for example it can be very hard to understand how certain evalurators react with each other but it can also combine the behaviour of muitable states, such as crouching and healing, as well which a behaviour tree can not do, for a situration like this in a behavior tree you would have to create a new state which dose both of thoese and this can build up quickly leading to a lot of nodes that all do similer things.

<br>


#### Conclusion <br>
Adding this to the project is a worth while venture if we are making AIs which contain a lot of logic as it can reduse the amout of work that needs to be done thougth behaviour combanations but if complex AIs are not being done in the game demos it might end up not being used but that dosent mean its not useful.

<br>


#### Next steps <br>
Create evalurator nodes, which are like this systems version of behaviour tree control flow nodes.

<br>

>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First Created: 13/3/2026&#xa0;&#xa0;&#xa0;|&#xa0;&#xa0;&#xa0;Last Updated: 29/4/2026.