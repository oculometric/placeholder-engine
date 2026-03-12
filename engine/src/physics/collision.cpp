#include <physics.h>

using namespace PEngine;

void Collision::ResolveCollision(float deltaTime)
{
	ResolveVelocity(deltaTime);
	ResolveInterpenetration(deltaTime);
}

float Collision::CalculateSeperatingVelocity() const
{
	glm::vec3 relativeVelocity = m_particles[0]->GetVelocity();
	if (m_particles[1] != nullptr)
	{
		relativeVelocity -= m_particles[1]->GetVelocity();
	}
}

void Collision::ResolveVelocity()
{
	float seperatingVelocity = CalculateSeperatingVelocity();
	if (seperatingVelocity > 0)
	{
		return;
	}
	
	float newSeperatingVelocity = -seperatingVelocity * m_restitution;

	float velocityChange = newSeperatingVelocity - seperatingVelocity;

	float totalInvMass = m_particles[0]->GetInverseMass();

	if (m_particles[1] != nullptr)
	{
		totalInvMass += m_particles[1]->GetInverseMass();
	}

	if (totalInvMass <= 0)
	{
		return; //Both particles have infinite mass so no need to continue
	}

	glm::vec3 impulse = m_contactNormal * (velocityChange / totalInvMass);

	m_particles[0]->SetVelocity(m_particles[0]->GetVelocity() + impulse * m_particles[0]->GetInverseMass());

	if (m_particles[1] != nullptr)
	{
		m_particles[1]->SetVelocity(m_particles[1]->GetVelocity() + impulse * -m_particles[1]->GetInverseMass());
	}
}