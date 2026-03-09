#include <physics.h>

using namespace PEngine;

void ForceRegistry::Add(Particle* particle, ForceGenerator* generator)
{
	m_registrations.push_back(ForceRegistration(particle, generator));
}

void ForceRegistry::Remove(Particle* particle, ForceGenerator* generator)
{
	ForceRegistration reg = ForceRegistration(particle, generator);
	for (Registrations::iterator it = m_registrations.begin(); it != m_registrations.end(); it++)
	{
		if (*it == reg)
		{
			m_registrations.erase(it);
			return;
		}
	}
}

void ForceRegistry::Clear()
{
	m_registrations.clear();
}

void ForceRegistry::UpdateForces(float deltaTime)
{
	for (ForceRegistration reg : m_registrations)
	{
		reg.generator->UpdateForce(reg.particle, deltaTime);
	}
}