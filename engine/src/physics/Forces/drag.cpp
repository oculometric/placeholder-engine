#include <physics.h>
#include <glm/glm.hpp>

using namespace PEngine;

void DragGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{
	glm::vec3 velocity = particle.lock()->GetVelocity();
	float speed = glm::length(velocity);

	if (speed != 0)
	{
		glm::vec3 dragForce = -glm::normalize(velocity);
		dragForce *= (m_k1 * speed) + (m_k2 * (speed * speed));

		particle.lock()->AddForce(dragForce);
	}

	glm::dvec3 angularVelocity = particle.lock()->GetAngularVelocity();
	double angularSpeed = glm::length(angularVelocity);

	if (angularSpeed == 0)
	{
		return;
	}

	glm::dvec3 dragTorque = -glm::normalize(angularVelocity);
	dragTorque *= (m_ak1 * angularSpeed) + (m_ak2 * (angularSpeed * angularSpeed));

	particle.lock()->AddTorque(dragTorque);
}

DragGen::DragGen(float velocityComponent, float velocitySquaredComponent, float angularVelocityComponent, float angularVelocitySquaredComponent)
{
	m_k1 = velocityComponent;
	m_k2 = velocitySquaredComponent;
	m_ak1 = angularVelocityComponent;
	m_ak2 = angularVelocitySquaredComponent;
}
