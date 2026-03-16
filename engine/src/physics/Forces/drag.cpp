#include <physics.h>
#include <glm/glm.hpp>

using namespace PEngine;

void DragGen::UpdateForce(Particle* particle, float deltaTime)
{
	glm::vec3 velocity = particle->GetVelocity();
	float speed = glm::length(velocity);

	glm::vec3 dragForce = -glm::normalize(velocity);
	dragForce *= (m_k1 * speed) + m_k2 * (speed * speed);

	particle->AddForce(dragForce);
}