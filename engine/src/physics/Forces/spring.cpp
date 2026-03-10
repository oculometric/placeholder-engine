#include <physics.h>

using namespace PEngine;

void SpringGen::UpdateForce(Particle* particle, float deltaTime = 0.f)
{
	//Gets displacement to particle from attach particle if present, otherwise from attach point
	glm::vec3 displacement = particle->GetPosition() - (attachParticle != nullptr ? attachParticle->GetPosition() : attachPoint);
	glm::vec3 springForce = -glm::normalize(displacement);
	springForce *= k * (glm::length(displacement) - restLength);

	particle->AddForce(springForce);
}