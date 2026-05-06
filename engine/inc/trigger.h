#pragma once

#include <vector>

#include <glm/glm.hpp>
#include <component.h>
#include <entity.h>

#include "logger.h"


/*=====================================================================================\
* Designed by Kyle Edwards, e017770n.                                                  *
* Created on the 1/5/2026. Last updated 6/5/2026.                                      *
* Protected under licence: NONE.                                                       *
*=====================================================================================*/

namespace PEngine
{
	class TriggerTransmitter;
	class TriggerRecevier;

	/**
	* @brief cotains the types of events compatible with triggers
	*/
	enum TriggerIfType : char
	{
		TISOnEntry,
		TISOnTick,
		TISOnExit,
	};

	/**
	* @brief this is the sturct used to add events to trigger which get exacuted when sothing enters or leaves said trigger 
	*/
	struct TiggerEventData
	{
		TriggerIfType m_eventType = TriggerIfType::TISOnEntry;
		void (*m_triggerEventFunction)(TriggerTransmitter*, TriggerRecevier*, TriggerIfType) = nullptr;
		double m_delay = 0.0f;

		TriggerTransmitter* m_triggerTransmiterThatSetOffTriggerRecevier = nullptr; ///dosent need to be set
	};

	/**
	* @brief This class is added to objects which can activate triggers IT IS NOT A TRIGGER 
	*
	* class is: instantiable, and copyable
	*/
	class TriggerTransmitter : public virtual Component
	{
	public:
		glm::vec3 m_transmitterOffset = glm::vec3();
		glm::vec3 m_transmitterBoundingBox = glm::vec3(1, 1, 1);
		unsigned int m_flags = 0x000000ff;

		TriggerTransmitter();
		virtual ~TriggerTransmitter();

		static std::vector<TriggerTransmitter*> GetAllTransmitters();

	private:
		static std::vector<TriggerTransmitter*> m_allTransmitters; //yhis cant be shared as as they can not be automatically added as shared pointer
	};

	/**
	* @brief This is the class which contains the trigger and it propities
	*
	* class is: instantiable, and copyable
	*/
	class TriggerRecevier : public virtual Component
	{
	public:
		glm::vec3 m_transmitterOffset = glm::vec3();
		glm::vec3 m_transmitterBoundingBox = glm::vec3(1, 1, 1);
		unsigned int m_flags = 0x000000ff;

		TriggerRecevier();
		virtual ~TriggerRecevier();

		unsigned int AddTriggerEvent(TiggerEventData newEvent);
		void RemoveTriggerEvents(unsigned int eventId);
		void RemoveAlllTriggerEvents();

		/**
		* @brief events which need to exacute will no longer be exacuted
		*/
		void FlushActiveEvents();

		bool IsTriggerTransmitterInsideUs(TriggerTransmitter* isInside);
		static void DisconnectTriggerTransmitterFromReceviers(TriggerTransmitter* transmittier);

	protected:
		virtual void Update(float deltatime) override;

	private:
		static std::vector<TriggerRecevier*> m_allReceviers;

		std::vector<TiggerEventData> m_activeEvents = std::vector<TiggerEventData>();
		std::vector<TiggerEventData> m_allEvents = std::vector<TiggerEventData>();
		std::vector<TriggerTransmitter*> m_allTransmitterInsideRecevier = std::vector<TriggerTransmitter*>();

		void AddNewOverlaps();
		void RemoveOldOverlaps();

		void PushEventsOfTypeToActive(TriggerIfType type, TriggerTransmitter* eventsAreFor);
		void ProccessActiveEvents(float delta);

		bool ReciverAndTransmitterAreOverlapping(TriggerTransmitter* trans);

	};
}