#include <physics.h>
#include <glm/glm.hpp>
using namespace PEngine;

void Rigidbody::CalculateDerivedData()
{
	///Check this is correct later

	///Calculate transform matrix
	glm::mat3 rotMat = glm::mat3_cast(m_orientation);
	m_transformMatrix = rotMat;
	m_transformMatrix[0][3] = m_position.x;
	m_transformMatrix[1][3] = m_position.y;
	m_transformMatrix[2][3] = m_position.z;

	///Calculate global inertia tensor
	m_worldInverseInertiaTensor = glm::inverse(rotMat) * m_inverseInertiaTensor * rotMat;
}

void Rigidbody::AddForceAtPosition(glm::vec3 force, glm::vec3 position)
{
	AddForceAtLocalPosition(force, position - m_position);
}

void Rigidbody::AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position)
{
	m_totalForce += force;
	m_totalTorque += position * force;
}

void Rigidbody::Update(float deltaTime)
{
	Particle::Update(deltaTime);
}

Rigidbody::Rigidbody()
{
	m_position = glm::vec3();
	m_velocity = glm::vec3();
	m_inverseMass = 0.f;
}

Rigidbody::Rigidbody(glm::vec3 position, glm::vec3 velocity, float mass)
{
	m_position = position;
	m_velocity = velocity;

	m_inverseMass = 0.f;

	if (mass > 0.f)
	{
		m_inverseMass = 1.f / mass;
	}
}