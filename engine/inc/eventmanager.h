#pragma once

#include <map>
#include <functional>
#include <algorithm>

namespace PEngine
{

	//Since it's just a tag, may replace with a non-class implimentation for simplicity (as the name identifier is never used(
	template<typename T>
	class Event
	{
	public:

		Event() = default; //empty constructor
		Event(T type, const std::string& name = "") : m_eventType(type), m_eventMessage(name) {}; //creates an event of a specific type with an identifier
		virtual ~Event() {} //virtual destructor to allow child events to be properly destroyed
		
		//Getters
		const T GetType() const { return m_eventType; }
		const std::string& GetMessage() const { return m_eventMessage; }
		void SetMessage(const std::string name = "") { m_eventMessage = name; }


	protected:
		T m_eventType; //event type (enum)
		std::string m_eventMessage = ""; //unique name for event
	};


	//manages events and provides an external way to call them
	template<typename T>
	class Dispatcher
	{
	public:
		//short hand for an event delegate
		//need to update as it assumes all functions will only return void
		using Observer = std::function<void(const Event<T>&)>;

		Dispatcher() = default; //empty constructor
		~Dispatcher() = default; //empty destructor

		/**
		 * Allows an observer to subscribe to a given event.
		 * @param type Type of event to listen for
		 * @param function Observer function (what should be called when event is triggered)
		 */
		void Subscribe(T eventType, const Observer& function)
		{
			//adds the observer to the event's list of functions to call (during trigger)
			m_events[eventType].push_back(function);
		}

		/**
		 * Calls all observers subscribed to the current event
		 * @param event Type of event to trigger
		 */
		void TriggerEvent(Event<T>& event)
		{
			//exits if there is no event with that type
			if (m_events.find(event.GetType()) == m_events.end())
			{
				return;
			}

			//loops through all events of the current type [at returns a vector of observers]
			//if event has not yet been handled, proccess it
			for (auto&& observer : m_events.at(event.GetType()))
			{
				observer(event); //trigger the current observer function because the event has been raised
			}
		}

		void TriggerEvent(Event<T>& event, const std::string& name)
		{
			//exits if there is no event with that type
			if (m_events.find(event.GetType()) == m_events.end())
			{
				return;
			}

			event.SetMessage(name); //updates the string value the event passes

			//loops through all events of the current type [at returns a vector of observers]
			//if event has not yet been handled, proccess it
			for (auto&& observer : m_events.at(event.GetType()))
			{
				observer(event); //trigger the current observer function because the event has been raised
			}
		}

	private:

		std::map<T, std::vector<Observer>> m_events = {}; //map of all event the dispatcher is managing
	};
}