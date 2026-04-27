#include <physics.h>

using namespace PEngine;

bool ForceRegistry::ForceRegistration::operator==(ForceRegistration& other)
{
	if (particle.lock() == other.particle.lock() && generator.lock() == other.generator.lock())
	{
		return true;
	}
	return false;
}

ForceRegistry::ForceRegistration::ForceRegistration(std::weak_ptr<Particle> particle,
	std::weak_ptr<ForceGenerator> generator)
{
	this->particle = particle;
	this->generator = generator;
}

void ForceRegistry::Add(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator)
{
	m_registrations.push_back(ForceRegistration(particle, generator));
}

void ForceRegistry::Remove(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator)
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
		reg.generator.lock()->UpdateForce(reg.particle, deltaTime);
	}
}