#include <physics.h>

using namespace PEngine;

void ForceRegistry::Add(Particle* particle, ForceGenerator* generator)
{
	registrations.push_back(ForceRegistration(particle, generator));
}

void ForceRegistry::Remove(Particle* particle, ForceGenerator* generator)
{
	ForceRegistration reg = ForceRegistration(particle, generator);
	for (Registrations::iterator it = registrations.begin(); it != registrations.end(); it++)
	{
		if (*it == reg)
		{
			registrations.erase(it);
			return;
		}
	}
}

void ForceRegistry::Clear()
{
	registrations.clear();
}

void ForceRegistry::UpdateForces(float deltaTime)
{
	for (ForceRegistration reg : registrations)
	{
		reg.generator->UpdateForce(reg.particle, deltaTime);
	}
}