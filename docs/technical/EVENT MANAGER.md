
# namespace: [Penguin]; [EventManager]; class(es): Event\<T>, Dispatcher\<T>

## Overview

| utility tool | not copyable | singleton | default constructor |

The logger uses std::filesystem to attach the message's file, line and function origin. The logger is guarenteed to be initalised and will throw an error if it fails to initalise. Messages are outputted to the terminals, and optionally to a log file. Log files are created per build. ANSI is used to colour the error in terminal logs for improved readability:

## Types
All types should be in PEngine.

| Types                      | meaning                                                                                                                                                           |
|-------|----------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| *class* template\<typename T>Event                   | Class template containing logger methods and attributes |
| *class* template\<typename T> Dispatcher              | Manages events and provides an external way to call them |
| *typedef* Observer      | Shorthand for an event delegate

# Event<br>

## Functions
| public Event class definitions   | what it does                                                                                                                                                            |
|-------|----------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| static Event()                 | Default Constructor
| static Event(T type, const std::string& name = "")          | Creates an event of a given type. Attached to the event is the given message |
| virtual ~Event()                 | Virtual destructor to allow child events to be properly destroyed
| const T GetType()          | Returns the event type |
| const std::string& GetMessage()                 | Returns the message attached to the event
| void SetMessage(const std::string name = "")          | Sets the message attached to the event |

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| T m_eventType        | Event type       |             |
| std::string m_eventMessage        | Message attached to event     | ""            |

<br>

# Dispatcher<br>

## Functions
| public Event class definitions   | what it does                                                                                                                                                            |
|-------|----------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| static Dispatcher()                 | Default Constructor
| void Subscribe(T eventType, const Observer& function)          | Allows an observer to subscribe to a given event |
| ~Dispatcher()                 | Default destructor
| void TriggerEvent(Event<T>& event)          | Calls all observers subscribed to the current event
| void TriggerEvent(Event<T>& event, const std::string& name)                 | Overload to send a message with the event

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::map<T, std::vector<Observer>> m_events        | map of all event the dispatcher is managing       |    \{}         |

<br>

## Samples<br>
To setup an event system, declare an enum category, dispatcher and event class.
```
//declare a enum type to assign an event and dispatcher too
 enum DemoEventCategories
 {
	EVENT_TYPE
 }

 //forward declare a dispatcher
 template class Dispatcher<DemoEventCategories>;

 //declare an event class used to instantiate event instances
 class DemoEvent : public Event<DemoEventCategories>
 {
 public:
	DemoEvent() : Event<DemoEventCategories>(DemoEvent::EVENT_TYPE, "") {};
	
	template<typename T>
	DemoEvent(T type = DemoEventCategories::EVENT_TYPE, const std::string& text = "") : Event<DemoEvent>(type, text) {};
		
	virtual ~DemoEvent() = default;
 };
 
 
```
Functions intending to be subscribed to an event must accept ONLY a reference event instance as an argument.
```
EventFunction(const Event<DemoEventCategories>& event){};
```
To subscribe to an event in the same namespace:
```
buttonComponent->GetDispatcher()->Subscribe(DemoEventCategories::EVENT_TYPE, EventFunction);
```
To subscribe to an event in a different class/namespace, use `std::bind`:
```
buttonComponent->GetDispatcher()->Subscribe(DemoEventCategories::EVENT_TYPE, std::bind(&ClassNamespace::EventFunction, this, std::placeholders::_1));
```
To trigger an event, call `TriggerEvent()` in the dispatcher and give it a reference to the event. The dispatcher will proceed to call all functions that subscribed to the event's type. Events can be premade at any time.
```
//triggering a event
DemoEventCategories event;
m_dispatcher->TriggerEvent(event);

//triggering a shared_ptr event
std::shared_ptr<DemoEventCategories> ptr_Event;
m_dispatcher->TriggerEvent(*ptr_Event.get());
```
## Revisions/Updates

| Revision								  | Description % Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [26.03.2026] Version 1.0.0      | Replaced event hooks - a Windows OS-specific feature[^4] -  with function callbacks[^3] in an attempt to create a Linux-compatible event system. `EventManager` was templated to handle the setup of the event and its dispatcher [^1]. New events, `Event` can be created, subscribed to and triggered with/without a message. It is standard for events of multiple types to be made. As a result, an event type is dictated by the enum group it is assigned to [^2]. To maintain exclusivity when triggering specific events, every event type needs its own dispatch and event child class [^5], [^6]. 
| [26.03.2026] Version 1.0.1      | A default type `ButtonEventTypes` has been supplied to specify the type of event being triggered, with a default `Dispatcher<ButtonEventTypes>` and `ButtonEvent` type to instantiate and trigger these events. This is accessible via any `ButtonComponent`, allowing `OnClick()` events to work out of the box. However, developers are free to inherit from the basic `Dispatcher<T>' and 'Event<T>' base classes if they wish to make their own event types.
|
## Reflective Writings
The event manager also needs to be simplified. Currently, there's a large amount of setup needed to create custom events (inheriting new classes and setting up enums). Additionally, the current setup encourages bloat as it means a new dispatcher and event class need to be made for every new event type. This can potentially be a non-issue if developers only make 1 enum type, and use the subtypes to manage event uniqueness (as is the expected use case). However, there is no guarantee this will happen. An alternative fix would be making a global dispatcher that can handle any event type. The dispatcher could instead identify events via (type) int IDs rather than enums. This reduces the need for new dispatcher types but can decrease code readability. Attempts to improve readability via enums just reintroduce the problem.

## Relevant Sources

[^1]: [https://bastian.rieck.me/blog/2015/event_system_cxx11/]
[^2]: [https://www.youtube.com/watch?v=MX2PNIzxXMc]
[^3]: [https://www.reddit.com/r/gameenginedevs/comments/1lhbgde/event_system_c/]
[^4]: [https://learn.microsoft.com/en-us/cpp/cpp/event-handling-in-native-cpp?view=msvc-170]
[^5]: [https://stackoverflow.com/questions/62393834/c-template-with-infinite-arguments]
[^6]: [https://techfortalk.co.uk/2023/02/05/beginners-guide-to-c-templates-2/]

>Class and document done by: Kal Ansah, a018073n@student.staffs.ac.uk | First created: 05/03/2026 Last updated: 12/05/2026.