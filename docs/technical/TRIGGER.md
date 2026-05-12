
# namespace: PEngine; enum TriggerIfType; struct TiggerEventData; classes: TriggerTransmitter, TriggerRecevier

| system | testing | moveable | instantiate | component |
|--------|---------|----------|-------------|-----------|

This system uses a lot of custom made logic in order work. However the domains work due to a stack buff and every time a domain is added a new index is added to the buff and this index also relates to a index in the UTSTree. the node at whos related index as previouselly at the top of the tree gets a child link index added to it and the new node also gets it parent index set to that of the last node index at the top of the stack

ConOutputTestResults renderers/outputs the results and it should work on all platforms apart from play station and UTSTreeConstructor/UTSListConstructor is how you actually put together the test structure.

Tests don't effect the stack as they can not have children but they do still link to there parent node who index will be at the top of the stack. Test functions also require no parameters and a UTSTestSeverityCode return there are no restrictions as to what can go in a test function beyond that. UTSTestSeverityCodes will override lower codeds in parent propagation if they have a higher value.

## Types

| types                                                             | meaning                                                                                                                 |
|-------------------------------------------------------------------|-------------------------------------------------------------------------------------------------------------------------|
| enum TriggerIfType : char                                         | Contains the diffrent conditions a trigger event can fire under                                                         |
| struct TiggerEventData                                            | Stores the function that should be exacuted on the event firing as well as well as the events delay and condition type. |
| class TriggerTransmitter : public virtual Component               | If added to an entity that entity can now activate triggers.                                                            |
| class TriggerRecevier : public virtual Component                  | The trigger class which can be activated by a TriggerTransmitter.                                                       |

<br>

## enum states
 - TISOnEntry: causes the trigger event to fire when an object enters the trigger.
 - TISOnTick: causes the trigger event to fire for each tick the object is in the trigger for.
 - TISOnExit: causes the trigger to fire when the object leaves the trigger.

## Variables
| public TiggerEventData variables                                                     | Meaning                                                                                                                                                                                | defaul value              |
|--------------------------------------------------------------------------------------|----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------------------------|
| TriggerIfType m_eventType                                                            | The type of condition the events fires under.                                                                                                                                          | TriggerIfType::TISOnEntry |
| void (*m_triggerEventFunction)(TriggerTransmitter*, TriggerRecevier*, TriggerIfType) | The function that gets exacuted when the event fires. This function also gets the transmitter (what set off the trigger), the reciver (the trigger), and the condition it fired under. | nullptr                   |
| double m_delay                                                                       | A delay between the moment condition of the event occored and the moment the event function gets exacuted.                                                                             | 0.0f                      |
| TriggerTransmitter* m_triggerTransmiterThatSetOffTriggerRecevier                     | Its best not to mess with this so DONT.                                                                                                                                                | nullptr                   |


| public TriggerTransmitter variables | Meaning                                                                                                                              | defaul value       |
|-------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------|--------------------|
| glm::vec3 m_transmitterOffset       | The offset of where the trigger bounding box is relative to its entites world location.                                              | glm::vec3()        |
| glm::vec3 m_transmitterBoundingBox  | The size of trigger as a half extent bounding box.                                                                                   | glm::vec3(1, 1, 1) |
| unsigned int m_flags                | A bitwise "and" well be done on this and TriggerRecevier flags value and if the "and" dosent equal false it will set of the reciver. | 0x000000ff         |

| public TriggerRecevier variables   | Meaning                                                                                                                                                                 | defaul value       |
|------------------------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------------|--------------------|
| glm::vec3 m_transmitterOffset      | The offset of where the trigger bounding box is relative to its entites world location.                                                                                 | glm::vec3()        |
| glm::vec3 m_transmitterBoundingBox | The size of trigger as a half extent bounding box.                                                                                                                      | glm::vec3(1, 1, 1) |
| unsigned int m_flags               | A bitwise "and" well be done on this and TriggerTransmitter flags value and if the "and" dosent equal false it will set of the events in the reciver on the trasmitter. | 0x000000ff         |

<br>


## Functions

| public TriggerTransmitter class definitions                  | what it dose                                                                                   |
|--------------------------------------------------------------|------------------------------------------------------------------------------------------------|
| static std::vector<TriggerTransmitter*> GetAllTransmitters() | gets all the tansmitters as raw pointers  DO NOT DELETE THEM IT WILL HANDLE THAT AUTOMATTICLY. |

| public TriggerRecevier class definitions                                                | what it dose                                                                                                                                                                                                                               |
|-----------------------------------------------------------------------------------------|--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| unsigned int AddTriggerEvent(TiggerEventData newEvent)                                  | Adds an event to the trigger that will be fired once the condition is met and the delay has passed. It will also return the Id of that event                                                                                               |
| void RemoveTriggerEvent(unsigned int eventId)                                           | Removes a trigger event from the reciver by that events Id. All ids for events after that will also be subtracted by one.                                                                                                                  |
| void RemoveAllTriggerEvents()                                                           | Removes all trigger events.                                                                                                                                                                                                                |
| void FlushActiveEvents()                                                                | Active events are copies of the events added to the trigger in which we can subtract from the delay untill it hits zero. exacuting this fuction will remove all these copyied events and thus stop the fuctions there were gonner exacute. |
| bool IsTriggerTransmitterInsideUs(TriggerTransmitter* isInside)                         | Returns true if the provided transmitter is inside of us.                                                                                                                                                                                  |
| static void DisconnectTriggerTransmitterFromReceviers(TriggerTransmitter* transmittier) | Use to tell the reciver all active events with this transmitter should be flushed. this is useful for peventing bugs althougth it is not recommened to be use by others.                                                                   |

<br>


## Usage examples
### how make a trigger
To make a trigger you must first have an entity to put the trigger on the trigger can be posistioned and scaled around this entity and lastly you will also need a function or two that can be used to make something happen when the trigger is triggred.

```
void TriggerEvent_Test(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
    Game::Quit();
}

void Game::SceneLoad(PEngine::Scene* main)
{
    auto triggerEnt = main->AddEntity();
	triggerEnt->GetComponent<PEngine::Transform>()->SetPosition({-37,0,0});

	auto triggerSys	= triggerEnt->AddComponent<PEngine::TriggerRecevier>();
    triggerSys->m_transmitterOffset = glm::vec3(); //thes is how you add an offset relative to its transform posistion
	triggerSys->m_transmitterBoundingBox = glm::vec3(2, 2, 2); //this is how you scale it

	triggerSys->AddTriggerEvent({PEngine::TriggerIfType::TISOnEntry, TriggerEvent_Test, 0}); //this is how you make the function fire on something entering it
    triggerSys->AddTriggerEvent({PEngine::TriggerIfType::TISOnExit, TriggerEvent_Test, 0}); //this is how you make the function fire on something exiting it
}

```

<br>

### how make a trigger fire upon a collision with an object
Triggers will not automaticlly fire when any physics object passes thougth them it will only work with objects whch have been made to activate triggers and this example teaches you how to do that.

```
void Game::SceneLoad(PEngine::Scene* main)
{
	auto trigger = physicsObject->AddComponent<PEngine::TriggerTransmitter>(); 
	trigger->m_transmitterBoundingBox = glm::vec3(0.05f); //scale this to be the size of the object

    trigger->m_flags = 0x000000ff; //this can also be changed to make it so that certain transmitter only work with certain recivers however you should look int bitwise AND befire using it.
}

```

<br>

## Revisions/Updates
| Revision                            | Description                 |
|-------------------------------------|-----------------------------|
| 1.0.0 created basic trigger system  | Created the trigger system. |

<br>


## Reflective writings
### Reflection 1.0.0

#### What was developed
The primary elements that were developed are the trigger trasnmitter class and the trigger reciver class. A struct and an enum that was devloped but these were made to better encapulate the data of trigger events.

<br>


#### How I feel about this
I love how functional it is and how easy it is to use out of the box althougth the remove transmitter code dose look a bit concering to me but as far as I can tell it dose indeed work witout causing memory leak.

<br>


#### Evaluation of work
The trigger reciver class is more that sufficient enougth for what it needs to do however there is no implementation of it that can work with lambdas, which can introduce complcations under certain scenarios however given how slow lambdas are to exacute, this is the best option if the game we are making require a high fps. The reciver class is also capable of firing event functions on exit and it can also incoparate a delay into them which is more then useful and it is also something most trigger systems in game dont do.

The trigger system, reciver and trasmitter, is also indepent from the physics system which is not the standered in most game engines. However doing it this minimizes the amount of trigger tests that need to be done to only objects which we want interracting with trigger which dose save us on unessary computation however it dose also introduce the possiblity that object can go thougth a trigger witout actavating it if they are fast enougth. This can be fixed if there is a fixed updata system and then I can do the trigger testing in that but as of present there isnt one and I dont want to mess with others code.

The trigger also only come in AABB box stype shapes and the approch I have taken to make this work is fast but sphere checks world also be faster.

<br>


#### Conclusion
The trigger class is fast at what it dose but it could also be made faster if sphere colliders were also introduced.

<br>


#### Next steps
I dont think there is enougth time for anything else to be added and tested in evey possibe way but I would like to add some basic flag types.

<br>


>Section Owner: Kyle Edwards, e017770n@student.staffs.ac.uk&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;First created: 1/6/2026&#xa0;&#xa0;&#xa0;\|&#xa0;&#xa0;&#xa0;Last updated: 11/5/2026