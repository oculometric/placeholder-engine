#include <trigger.h>

std::vector<PEngine::TriggerRecevier*> PEngine::TriggerRecevier::m_allReceviers = std::vector<PEngine::TriggerRecevier*>();

PEngine::TriggerRecevier::TriggerRecevier()
{
	m_allReceviers.push_back(this);
}

PEngine::TriggerRecevier::~TriggerRecevier()
{
	for (size_t i = 0; i < m_allReceviers.size(); i++)
	{
		if(m_allReceviers[i] == this)
		{
			m_allReceviers.erase(m_allReceviers.begin() + i);
			return;
		}
	}
}


unsigned int PEngine::TriggerRecevier::AddTriggerEvent(TiggerEventData newEvent)
{
	m_allEvents.push_back(newEvent);

	return (unsigned int)m_allEvents.size();
}

void PEngine::TriggerRecevier::RemoveTriigerEvents(unsigned int eventId)
{
	m_allEvents.erase(m_allEvents.begin() + eventId);
}

void PEngine::TriggerRecevier::RemoveAlllTriggerEvents()
{
	m_allEvents.clear();
}


void PEngine::TriggerRecevier::FlushActiveEvents()
{
	m_activeEvents.clear();
}

bool PEngine::TriggerRecevier::IsTriggerTransmitterInsideUs(TriggerTransmitter* isInside)
{
	for (size_t i = 0; i < m_allTransmitterInsideRecevier.size(); i++)
	{
		if (m_allTransmitterInsideRecevier[i] == isInside)
		{
			return true;
		}
	}

	return false;
}

void PEngine::TriggerRecevier::DisconnectTriggerTransmitterFromReceviers(TriggerTransmitter* transmittier)
{
	for (size_t i = 0; i < m_allReceviers.size(); i++)
	{
		for (size_t o = 0; o < m_allReceviers[i]->m_allTransmitterInsideRecevier.size(); o++) //gets rid of its state inside the reciver
		{
			if (m_allReceviers[i]->m_allTransmitterInsideRecevier[o] == transmittier)
			{ 
				m_allReceviers[i]->m_allTransmitterInsideRecevier.erase(m_allReceviers[i]->m_allTransmitterInsideRecevier.begin() + o);

				if (o >= m_allReceviers[o]->m_allTransmitterInsideRecevier.size()) { break; }
				o--;
			}
		}

		for (size_t o = 0; o < m_allReceviers[i]->m_activeEvents.size(); o++) //gets rid of all active events attached to the transmitter
		{
			if (m_allReceviers[i]->m_activeEvents[o].m_triggerTransmiterThatSetOffTriggerRecevier == transmittier)
			{
				m_allReceviers[i]->m_activeEvents.erase(m_allReceviers[i]->m_activeEvents.begin() + o);

				if (o >= m_allReceviers[i]->m_activeEvents.size()) { break; }
				o--;
			}
		}

	}
}


void PEngine::TriggerRecevier::Update(float deltatime)
{
	AddNewOverlaps();
	RemoveOldOverlaps();

	for (size_t i = 0; i < m_allTransmitterInsideRecevier.size(); i++)
	{
		PushEventsOfTypeToActive(TISOnTick, m_allTransmitterInsideRecevier[i]);
	}

	ProccessActiveEvents(deltatime);
}


void PEngine::TriggerRecevier::AddNewOverlaps()
{
	std::vector<PEngine::TriggerTransmitter*> allTransmitters = TriggerTransmitter::GetAllTransmitters();

	for (size_t i = 0; i < allTransmitters.size(); i++)
	{
		if (ReciverAndTransmitterAreOverlapping(allTransmitters[i]) == true && IsTriggerTransmitterInsideUs(allTransmitters[i]) == false && allTransmitters[i]->IsEnabled() == true)
		{
			if ((allTransmitters[i]->m_flags & m_flags) > 0)
			{
				PushEventsOfTypeToActive(TISOnEntry, allTransmitters[i]);

				m_allTransmitterInsideRecevier.push_back(allTransmitters[i]);
			}
		}
	}
}

void PEngine::TriggerRecevier::RemoveOldOverlaps()
{
	for (size_t i = 0; i < m_allTransmitterInsideRecevier.size(); i++)
	{
		if (ReciverAndTransmitterAreOverlapping(m_allTransmitterInsideRecevier[i]) == false && m_allTransmitterInsideRecevier[i]->IsEnabled() == true)
		{
			PushEventsOfTypeToActive(TISOnExit, m_allTransmitterInsideRecevier[i]);

			m_allTransmitterInsideRecevier.erase(m_allTransmitterInsideRecevier.begin() + i);
			if (i >= m_allTransmitterInsideRecevier.size()) { break; }
			i--;
		}
	}
}


void PEngine::TriggerRecevier::PushEventsOfTypeToActive(TriggerIfType type, TriggerTransmitter* eventsAreFor)
{
	for (size_t i = 0; i < m_allEvents.size(); i++)
	{
		if (m_allEvents[i].m_eventType == type)
		{
			TiggerEventData data = m_allEvents[i];
			data.m_triggerTransmiterThatSetOffTriggerRecevier = eventsAreFor;

			m_activeEvents.push_back(data);
		}
	}
}

void PEngine::TriggerRecevier::ProccessActiveEvents(float delta)
{
	for (size_t i = 0; i < m_activeEvents.size(); i++)
	{
		if (m_activeEvents[i].m_delay - delta <= 0)
		{
			m_activeEvents[i].m_triggerEventFunction(m_activeEvents[i].m_triggerTransmiterThatSetOffTriggerRecevier, this, m_activeEvents[i].m_eventType);

			m_activeEvents.erase(m_activeEvents.begin() + i);
			if (i >= m_activeEvents.size()) { break; }
			i--;
		}
		else
		{
			m_activeEvents[i].m_delay = m_activeEvents[i].m_delay - delta;
		}
	}
}

bool PEngine::TriggerRecevier::ReciverAndTransmitterAreOverlapping(TriggerTransmitter* trans)
{
	glm::vec3 transA = this->GetEntity()->GetComponent<Transform>()->GetWorldPosition();
	glm::vec3 transB = trans->GetEntity()->GetComponent<Transform>()->GetWorldPosition();

	glm::vec3 maxA = (transA + m_transmitterOffset) + m_transmitterBoundingBox;
	glm::vec3 minA = (transA + m_transmitterOffset) - m_transmitterBoundingBox;

	glm::vec3 maxB = (transB + trans->m_transmitterOffset) + trans->m_transmitterBoundingBox;
	glm::vec3 minB = (transB + trans->m_transmitterOffset) - trans->m_transmitterBoundingBox;

	if ((maxA.x >= minB.x && minA.x <= maxB.x) || (maxB.x >= minA.x && minB.x <= maxA.x)) //fast overlap
	{
		if ((maxA.y >= minB.y && minA.y <= maxB.y) || (maxB.y >= minA.y && minB.y <= maxA.y))
		{
			if ((maxA.z >= minB.z && minA.z <= maxB.z) || (maxB.z >= minA.z && minB.z <= maxA.z))
			{
				return true;
			}
			return false;
		}
		return false;
	}
	return false;
}


