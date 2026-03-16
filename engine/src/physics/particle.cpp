#include <physics.h>

using namespace PEngine;

void Particle::Update(float deltaTime)
{
	if (m_inverseMass <= 0.f)
	{
		return; //0 inv mass is infinite therefore no movement
	}

	glm::vec3 finalAcceleration = m_acceleration + m_totalForce * m_inverseMass;

	m_velocity += finalAcceleration * deltaTime;
	m_velocity *= k_damping; //Prevent acceleration due to instability

	m_position += m_velocity * deltaTime;

	m_totalForce = glm::vec3();
}

Particle::Particle()
{
	m_position = glm::vec3();
	m_velocity = glm::vec3();
	m_inverseMass = 0.f;
}

Particle::Particle(glm::vec3 position, glm::vec3 velocity, float mass)
{
	m_position = position;
	m_velocity = velocity;

	m_inverseMass = 0.f;

	if (mass > 0.f)
	{
		m_inverseMass = 1.f / mass;
	}
}