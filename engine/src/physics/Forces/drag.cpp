#include <physics.h>

using namespace PEngine;

void DragGen::UpdateForce(Particle* particle, float deltaTime)
{
	glm::vec3 velocity = particle->GetVelocity();
	float speed = glm::length(v);

	glm::vec3 dragForce = -glm::normalize(velocity);
	dragForce *= (k1 * speed) + k2 * (speed * speed);

	particle->AddForce(dragForce);
}