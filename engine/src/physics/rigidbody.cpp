#include <physics.h>

using namespace PEngine;

void Rigidbody::CalculateDerivedData()
{
	m_orientation = glm::normalize(m_orientation);

	/*if (std::abs(m_orientation.w) < 0.000001 || std::abs(std::abs(m_orientation.w) - 1) < 0.000001)
	{
		m_orientation = glm::quat(1, 0, 0, 0);
	}*/

	///Calculate transform matrix
	glm::dmat3 rotMat = glm::mat3_cast(m_orientation);
	m_transformMatrix = rotMat;
	m_transformMatrix[3] = glm::vec4(m_position, 1);

	///Calculate global inertia tensor
	m_worldInverseInertiaTensor = glm::inverse(rotMat) * m_inverseInertiaTensor * rotMat;
}

void Rigidbody::SetInverseInertiaTensor(glm::dmat3 inverseInertiaTensor)
{
	m_inverseInertiaTensor = inverseInertiaTensor;
}

void Rigidbody::SetInertiaTensor(glm::dmat3 inertiaTensor)
{ 
	m_inverseInertiaTensor = glm::inverse(inertiaTensor);
}

void Rigidbody::AddForceAtPosition(glm::vec3 force, glm::vec3 position)
{
	m_totalForce += force;
	m_totalTorque += glm::cross(position - m_position, force);
}

void Rigidbody::AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position)
{
	AddForceAtPosition(force, GetPointInWorldSpace(position));
}

glm::vec3 Rigidbody::GetPointInWorldSpace(glm::vec3 point) const
{ return m_transformMatrix * glm::vec4(point, 1); }

glm::vec3 Rigidbody::GetPointInLocalSpace(glm::vec3 point) const
{ return glm::inverse(m_transformMatrix) * glm::vec4(point, 1); }

void Rigidbody::AddTorque(glm::dvec3 torque)
{ m_totalTorque += torque; }

void Rigidbody::SetAngularVelocity(glm::dvec3 angularVelocity)
{ m_angularVelocity = angularVelocity; }

void Rigidbody::SetRotation(glm::dvec3 rotation)
{
	double angle = glm::length(rotation);
	if (angle == 0.)
	{
		m_orientation = glm::dquat(1, 0, 0, 0);
		return;
	}
	glm::dvec3 axis = rotation / angle;
	m_orientation = glm::normalize(glm::dquat(std::cos(angle / 2.), std::sin(angle / 2.) * axis));
}

void Rigidbody::SetOrientation(glm::dquat orientation)
{
	m_orientation = orientation;
}

glm::dvec3 Rigidbody::GetAngularVelocity() const
{ return m_angularVelocity; }

glm::dquat Rigidbody::GetOrientation() const
{ return m_orientation; }

glm::dvec3 Rigidbody::GetRotation() const
{
	glm::dquat normalisedOrientation = glm::normalize(m_orientation);
	double angle = 2 * std::acos(normalisedOrientation.w);
	if (angle / 2 == 0)
	{
		return glm::dvec3();
	}
	return angle / std::sin(angle / 2) * glm::dvec3(normalisedOrientation.x, normalisedOrientation.y, normalisedOrientation.z);
}

glm::dvec3 Rigidbody::GetRotationInWorldSpace(glm::dvec3 rotation) const
{
	glm::dmat3 rotMat = m_transformMatrix;
	return rotMat * rotation;
}

glm::dvec3 Rigidbody::GetRotationInLocalSpace(glm::dvec3 rotation) const
{
	glm::dmat3 rotMat = m_transformMatrix;
	return glm::inverse(rotMat) * rotation;
}

glm::dmat3 Rigidbody::GetInverseInertiaTensor() const
{ return m_inverseInertiaTensor; }

glm::dmat3 Rigidbody::GetInverseInertiaTensorWorld() const
{ return m_worldInverseInertiaTensor; }

void Rigidbody::Rotate(glm::dvec3 rotator)
{
	glm::dquat q = { 0, rotator };

	m_orientation += 0.5 * glm::cross(q, m_orientation);
}

void Rigidbody::Update(float deltaTime)
{
	if (m_inverseMass <= 0.f)
	{
		return; //0 inv mass is infinite therefore no movement
	}

	Particle::Update(deltaTime);

	glm::vec3 angularAcceleration = m_worldInverseInertiaTensor * m_totalTorque;

	m_angularVelocity += angularAcceleration * deltaTime;

	m_angularVelocity *= k_damping;

	m_orientation += (deltaTime / 2.) * glm::cross(glm::dquat(0, m_angularVelocity), m_orientation);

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