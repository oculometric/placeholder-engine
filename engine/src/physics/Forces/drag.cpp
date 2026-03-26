#include <physics.h>
#include <glm/glm.hpp>

using namespace PEngine;

void DragGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{
	glm::vec3 velocity = particle.lock()->GetVelocity();
	float speed = glm::length(velocity);

	if (speed == 0)
	{
		return;
	}

	glm::vec3 dragForce = -glm::normalize(velocity);
	dragForce *= (m_k1 * speed) + m_k2 * (speed * speed);

	particle.lock()->AddForce(dragForce);
}