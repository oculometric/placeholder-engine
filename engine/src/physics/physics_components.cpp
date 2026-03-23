#include <physics_components.h>
#include <entity.h>
#include <engine.h>

using namespace PEngine;

void ParticleComponent::Start()
{
	m_particle = std::make_shared<Rigidbody>(glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 2 }, 6.0f);
	///Set gravity of -5 ms^-2
	m_particle->SetAcceleration({ 0,0,-5 });
}

void ParticleComponent::Update(float deltaTime)
{
	m_particle->SetPosition(GetEntity()->GetComponent<Transform>()->GetPosition());
	m_particle->Update(deltaTime);
	GetEntity()->GetComponent<Transform>()->SetPosition(m_particle->GetPosition());
}

void ForceGeneratorComponent::SetDragGenerator(float velocityComponent, float velocitySquaredComponent)
{
	m_ForceGen.reset(new DragGen(velocityComponent, velocitySquaredComponent));
}

void ForceGeneratorComponent::SetSpringGenerator(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle, glm::vec3 localAttachPoint, glm::vec3 attachPoint)
{
	m_ForceGen.reset(new SpringGen(stiffness, restLength, attachParticle, localAttachPoint, attachPoint));
}

void ForceGeneratorComponent::SetSpringGenerator(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint)
{
	m_ForceGen.reset(new SpringGen(stiffness, restLength, attachPoint, localAttachPoint));
}

void ForceRegistryComponent::Add(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator)
{
	m_ForceReg->Add(particle, generator);
}

void ForceRegistryComponent::Remove(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator)
{
	m_ForceReg->Remove(particle, generator);
}

void ForceRegistryComponent::Clear()
{
	m_ForceReg->Clear();
}

void ForceRegistryComponent::Update(float deltaTime)
{
	m_ForceReg->UpdateForces(deltaTime);
}