#include <physics.h>
#include <glm/glm.hpp>

using namespace PEngine;

void SpringGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{
	//Gets displacement to particle from attach particle if present, otherwise from attach point
	glm::vec3 displacement = particle.lock()->GetPosition() - (!m_attachParticle.expired() ? m_attachParticle.lock()->GetPosition() : m_attachPoint);
	glm::vec3 springForce = -glm::normalize(displacement);
	springForce *= m_k * (glm::length(displacement) - m_restLength);

	particle.lock()->AddForce(springForce);
}