#include <trigger.h>

std::vector<PEngine::TriggerTransmitter*> PEngine::TriggerTransmitter::m_allTransmitters = std::vector<PEngine::TriggerTransmitter*>();

PEngine::TriggerTransmitter::TriggerTransmitter()
{
	m_allTransmitters.push_back(this);
}

PEngine::TriggerTransmitter::~TriggerTransmitter()
{
	for (size_t i = 0; i < m_allTransmitters.size(); i++)
	{
		if (m_allTransmitters[i] == this)
		{
			m_allTransmitters.erase(m_allTransmitters.begin() + i);
			return;
		}
	}

	TriggerRecevier::DisconnectTriggerTransmitterFromReceviers(this);
}


std::vector<PEngine::TriggerTransmitter*> PEngine::TriggerTransmitter::GetAllTransmitters()
{
	return m_allTransmitters;
}

