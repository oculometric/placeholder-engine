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

void Particle::SetMass(float mass)
{ m_inverseMass = 1.f / mass; }

void Particle::SetInverseMass(float inverseMass)
{ m_inverseMass = inverseMass; }

float Particle::GetMass() const
{
	if (m_inverseMass != 0.f)
	{
		return 1 / m_inverseMass;
	}
	return 0.f;
}

float Particle::GetInverseMass() const
{ return m_inverseMass; }

void Particle::SetAcceleration(glm::vec3 acceleration)
{ m_acceleration = acceleration; }

void Particle::SetVelocity(glm::vec3 velocity)
{ m_velocity = velocity; }

void Particle::SetLocalPosition(glm::vec3 position)
{ m_position = position; }

void PEngine::Particle::SetRestitution(float restitution)
{ m_restitution = restitution; }

float PEngine::Particle::GetRestitution() const
{ return m_restitution; }

glm::vec3 Particle::GetAcceleration() const
{ return m_acceleration; }

glm::vec3 Particle::GetVelocity() const
{ return m_velocity; }

glm::vec3 Particle::GetPosition() const
{ return m_position; }

void Particle::AddForce(glm::vec3 force)
{ m_totalForce += force; }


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

glm::vec3 Particle::GetPointInWorldSpace(glm::vec3 point) const
{ return m_position + point; }

glm::vec3 Particle::GetPointInLocalSpace(glm::vec3 point) const
{ return point - m_position; }

void Particle::AddForceAtPosition(glm::vec3 force, glm::vec3 position)
{ AddForce(force); }

void Particle::AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position)
{ AddForce(force); }

glm::dvec3 Particle::GetAngularVelocity() const
{ return glm::dvec3(); }

glm::dquat Particle::GetOrientation() const
{ return glm::dquat(); }

glm::dvec3 Particle::GetRotation() const
{ return glm::dvec3(); }

glm::dvec3 Particle::GetRotationInWorldSpace(glm::dvec3 rotation) const
{ return glm::dvec3(); }

glm::dvec3 Particle::GetRotationInLocalSpace(glm::dvec3 rotation) const
{ return glm::dvec3(); }

glm::dmat3 Particle::GetInverseInertiaTensor() const
{ return glm::dmat3(); }

glm::dmat3 Particle::GetInverseInertiaTensorWorld() const
{ return glm::dmat3(); }
