#include <map>
#include <functional>
#include <algorithm>

namespace PEngine
{

	template<typename T>
	class Event
	{
	public:

		Event() = default; //empty constructor
		Event(T type, const std::string& name = "") : m_eventType(type), m_eventName(name) {};

		const T GetType() const { return m_eventType; }
		const std::string& GetName() const { return m_eventName; }
		virtual bool IsHandled() { return m_eventHandled; }

		virtual~Event(); //virtual destructor to allow child events to be properly destroyed


	protected:
		T m_eventType; //return type of event
		std::string m_eventName; //unique name for event
		bool m_eventHandled = false; //states if event has be proccessed
	};


	//manages events and provides an external way to call them
	template<typename T>
	class Dispatcher
	{
	public:
		using SlotType = std::function<void(const Event<T>&)>; //short hand for an event delegate

		Dispatcher() = default; //empty constructor
		~Dispatcher() = default; //empty destructor

		/**
		 * Allows an observer to subscribe to a given event.
		 * @param type Return type of function to listen to
		 * @param function Observer function (what should be called when event is triggered)
		 */
		void Subscribe(T type, const SlotType& function)
		{
			m_observers[type].push_back(function);
		}

		void TriggerEvent(Event<T>& event)
		{
			//exits if there is no event with that type
			if (m_observers.find(event.GetType()) == m_observers.end())
			{
				return;
			}

			//loops through all events of the current type
			//if event has not yet been handled, proccess it
			for (auto&& observer : m_observers.at(event.GetType()))
			{
				if (!event.IsHandled())
				{
					observer(event);
				}
			}
		}

	private:

		std::map<T, std::vector<SlotType>> m_observers;
	};
}