#include <physics.h>
#include <glm/glm.hpp>
using namespace PEngine;

void Rigidbody::CalculateDerivedData()
{
	glm::normalize(m_orientation);

	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), m_position);

	///Calculate transform matrix
	glm::mat3 rotMat = glm::mat3_cast(m_orientation);
	m_transformMatrix = rotMat;
	m_transformMatrix[3] = glm::vec4(m_position, 1);

	///Calculate global inertia tensor
	m_worldInverseInertiaTensor = glm::inverse(rotMat) * m_inverseInertiaTensor * rotMat;
}

void Rigidbody::AddForceAtPosition(glm::vec3 force, glm::vec3 position)
{
	m_totalForce += force;
	m_totalTorque += -glm::cross(position - m_position, force);
}

void Rigidbody::AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position)
{
	AddForceAtPosition(force, GetPositionInWorldSpace(position));
}

glm::vec3 Rigidbody::GetRotationInWorldSpace(glm::vec3 rotation) const
{
	glm::mat3 rotMat = m_transformMatrix;
	return rotMat * rotation;
}

glm::vec3 Rigidbody::GetRotationInLocalSpace(glm::vec3 rotation) const
{
	glm::mat3 rotMat = m_transformMatrix;
	return glm::inverse(rotMat) * rotation;
}

void Rigidbody::Update(float deltaTime)
{
	Particle::Update(deltaTime);

	glm::vec3 angularAcceleration = m_worldInverseInertiaTensor * m_totalTorque;

	m_angularVelocity += angularAcceleration * deltaTime;

	m_angularVelocity *= k_damping;

	glm::vec3 tempAngularVelocity = m_angularVelocity * deltaTime;

	m_orientation += glm::quat(0, tempAngularVelocity.x, tempAngularVelocity.y, tempAngularVelocity.z);

	CalculateDerivedData();

	m_totalTorque = glm::vec3();
}

Rigidbody::Rigidbody()
{
	m_position = glm::vec3();
	m_velocity = glm::vec3();
	m_inverseMass = 0.f;
	CalculateDerivedData();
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
	CalculateDerivedData();
}