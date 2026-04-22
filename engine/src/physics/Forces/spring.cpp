#include <physics.h>

using namespace PEngine;

void SpringGen::UpdateForce(std::weak_ptr<Particle> particle, float deltaTime)
{
	//Gets displacement to particle from attach particle if present, otherwise from attach point
	glm::vec3 particleWorldPos = particle.lock()->GetPointInWorldSpace(m_localAttachPoint);
	glm::vec3 displacement = particleWorldPos - (!m_attachParticle.expired() ? m_attachParticle.lock()->GetPointInWorldSpace(m_attachPoint) : m_attachPoint);
	glm::vec3 springForce = -glm::normalize(displacement);
	springForce *= m_k * (glm::length(displacement) - m_restLength);

	particle.lock()->AddForceAtPosition(springForce, particleWorldPos);
}

SpringGen::SpringGen(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle,
	glm::vec3 localAttachPoint, glm::vec3 attachPoint)
{
	m_k = stiffness;
	m_restLength = restLength;
	m_attachParticle = attachParticle;
	m_localAttachPoint = localAttachPoint;
	m_attachPoint = attachPoint;
}

SpringGen::SpringGen(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint)
{
	m_k = stiffness;
	m_restLength = restLength;
	m_attachPoint = attachPoint;
	m_localAttachPoint = localAttachPoint;
}

