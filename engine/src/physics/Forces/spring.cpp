#include <physics.h>

using namespace PEngine;

void SpringGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{
	//Gets displacement to particle from attach particle if present, otherwise from attach point
	glm::vec3 particleWorldPos = particle.lock()->GetPositionInWorldSpace(m_localAttachPoint);
	glm::vec3 displacement = particleWorldPos - (!m_attachParticle.expired() ? m_attachParticle.lock()->GetPositionInWorldSpace(m_attachPoint) : m_attachPoint);
	glm::vec3 springForce = -glm::normalize(displacement);
	springForce *= m_k * (glm::length(displacement) - m_restLength);

	particle.lock()->AddForceAtLocalPosition(springForce, m_localAttachPoint);
}