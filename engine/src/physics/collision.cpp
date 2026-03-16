#include <physics.h>
#include <glm/glm.hpp>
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
	return glm::dot(relativeVelocity, m_contactNormal);
}

void Collision::ResolveVelocity(float deltaTime)
{
	///Calculate new seperating velocity
	float seperatingVelocity = CalculateSeperatingVelocity();
	if (seperatingVelocity > 0)
	{
		return;
	}
	float newSeperatingVelocity = -seperatingVelocity * m_restitution;

	///Calculate velocity due to acceleration
	glm::vec3 totalAcceleration = m_particles[0]->GetAcceleration();
	if (m_particles[1] != nullptr)
	{
		totalAcceleration -= m_particles[1]->GetAcceleration();
	}
	float velocityDueToAcceleration = glm::dot(totalAcceleration, m_contactNormal) * deltaTime;

	///Cancel out velocity due to acceleration
	if (velocityDueToAcceleration < 0)
	{
		newSeperatingVelocity += m_restitution * velocityDueToAcceleration;

		if (newSeperatingVelocity < 0)
		{
			newSeperatingVelocity = 0;
		}
	}

	///Velocity to apply
	float velocityChange = newSeperatingVelocity - seperatingVelocity;

	///Calculate total inverse mass
	float totalInvMass = m_particles[0]->GetInverseMass();
	if (m_particles[1] != nullptr)
	{
		totalInvMass += m_particles[1]->GetInverseMass();
	}

	///Verify that at least one object should be moved
	if (totalInvMass <= 0)
	{
		return;
	}

	///Calculate partial impulse to apply
	glm::vec3 partialImpulse = m_contactNormal * (velocityChange / totalInvMass);

	///Apply impulses
	m_particles[0]->SetVelocity(m_particles[0]->GetVelocity() + partialImpulse * m_particles[0]->GetInverseMass());
	if (m_particles[1] != nullptr)
	{
		m_particles[1]->SetVelocity(m_particles[1]->GetVelocity() + partialImpulse * -m_particles[1]->GetInverseMass());
	}
}

void Collision::ResolveInterpenetration(float deltaTime)
{
	///Finish early if there is no penetration
	if (m_penetration <= 0)
	{
		return;
	}

	float totalInverseMass = m_particles[0]->GetInverseMass();
	if (m_particles[1] != nullptr)
	{
		totalInverseMass += m_particles[1]->GetInverseMass();
	}

	///Verify that at least one object should be moved
	if (totalInverseMass <= 0)
	{
		return;
	}

	glm::vec3 partialMovement = m_contactNormal * (m_penetration / totalInverseMass);

	m_particles[0]->SetPosition(m_particles[0]->GetPosition() + partialMovement * m_particles[0]->GetInverseMass());

	if (m_particles[1] != nullptr)
	{
		m_particles[1]->SetPosition(m_particles[1]->GetPosition() - partialMovement * m_particles[1]->GetInverseMass());
	}
}

void CollisionResolver::ResolveCollisions(Collision* collisionArray, unsigned int numCollisions, float deltaTime)
{
	for (unsigned int iteration = 0; iteration < m_iterations; iteration++)
	{
		float minSeperatingVelocity = FLT_MAX;
		unsigned int minIndex = numCollisions;

		for (unsigned int i = 0; i < numCollisions; i++)
		{
			float seperatingVelocity = collisionArray[i].CalculateSeperatingVelocity();
			if (seperatingVelocity < 0 || collisionArray[i].GetPenetration() > 0)
			{
				minSeperatingVelocity = seperatingVelocity;
				minIndex = i;
			}
		}

		if (minIndex == numCollisions)
		{
			break;
		}

		collisionArray[minIndex].ResolveCollision(deltaTime);
	}
}