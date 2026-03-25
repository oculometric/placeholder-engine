#include <physics_components.h>
#include <entity.h>
#include <engine.h>

#include <logger.h>
#include <string>

using namespace PEngine;

void ParticleComponent::Start()
{
	m_particle = std::make_shared<Rigidbody>(glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 2 }, 40.0f);
	///Set gravity of -5 ms^-2
	m_particle->SetAcceleration({ 0,0,-5 });
	float mass = m_particle->GetMass();
	m_particle->SetInertiaTensor(glm::mat3(mass / 12 * (3 * 0.5 * 0.5 + 1.7 * 1.7), 0, 0, 0, mass / 12 * (3 * 0.5 * 0.5 + 1.7 * 1.7), 0, 0, 0, mass * 1.7 * 1.7 / 2));
}

void ParticleComponent::Update(float deltaTime)
{
	glm::mat4 transMat = GetEntity()->GetComponent<Transform>()->GetWorldTransformMatrix();
	glm::vec3 centreMass = transMat * glm::vec4(0.f, 0.f, 0.9f, 1.f);
	m_particle->SetPosition(centreMass);
	m_particle->SetRotation(glm::radians(GetEntity()->GetComponent<Transform>()->GetRotation()));
	m_particle->Update(deltaTime);
	glm::vec3 origin = m_particle->GetPositionInWorldSpace(glm::vec3(0.f, 0.f, -0.9f));
	GetEntity()->GetComponent<Transform>()->SetPosition(origin);
	glm::vec3 rotation = m_particle->GetRotation();

	LOG_WARNING(std::to_string(origin.x) + ", " + std::to_string(origin.y) + ", " + std::to_string(origin.z));

	GetEntity()->GetComponent<Transform>()->SetOrientation(glm::degrees(rotation));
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

void ForceGeneratorComponent::SetTorqueGenerator(glm::vec3 torque)
{
	m_ForceGen.reset(new TorqueGen(torque));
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