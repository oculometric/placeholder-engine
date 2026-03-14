#include <physics_components.h>
#include <entity.h>
#include <engine.h>

using namespace PEngine;

void ParticleComponent::Start()
{
	m_particle = std::make_shared<Particle>(glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 2 }, 6.0f);
	m_particle->SetAcceleration({ 0,0,-5 });
}

void ParticleComponent::Update(float deltaTime)
{
	m_particle->SetPosition(GetEntity()->GetComponent<Transform>()->GetPosition());
	m_particle->Update(deltaTime);
	GetEntity()->GetComponent<Transform>()->SetPosition(m_particle->GetPosition());
}
