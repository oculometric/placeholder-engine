#pragma once

#include <component.h>
#include <physics.h>

namespace PEngine
{

class ParticleComponent : public Component
{
private:
	std::shared_ptr<Particle> m_particle;

	glm::vec3 m_offsetFromOrigin;
public:
	void Start() override;

	void Update(float deltaTime) override;

	void SetMass(float mass) { m_particle->SetMass(mass); }
	void SetInverseMass(float inverseMass) { m_particle->SetInverseMass(inverseMass); }

	float GetMass() { return m_particle->GetMass();	}
	float GetInverseMass() { return m_particle->GetInverseMass(); }

	void SetAcceleration(glm::vec3 acceleration) { m_particle->SetAcceleration(acceleration); }
	void SetVelocity(glm::vec3 velocity) { m_particle->SetVelocity(velocity); }
	void SetPosition(glm::vec3 position) 
	{ 
		glm::quat orientation = glm::normalize(m_particle->GetOrientation());

		///Calculate transform matrix
		glm::mat3 rotMat = glm::mat3_cast(orientation);
		glm::mat4 transformMatrix = rotMat;
		transformMatrix[3] = glm::vec4(position, 1);

		m_particle->SetPosition(transformMatrix * glm::vec4(m_offsetFromOrigin, 1)); 
	}
	void SetOffset(glm::vec3 offset) { m_offsetFromOrigin = offset; }

	glm::vec3 GetAcceleration() { return m_particle->GetAcceleration(); }
	glm::vec3 GetVelocity() { return m_particle->GetVelocity(); }
	glm::vec3 GetPosition() { return m_particle->GetPositionInWorldSpace(-m_offsetFromOrigin); }

	void AddForce(glm::vec3 force) { m_particle->AddForce(force); }

	std::weak_ptr<Particle> GetParticle() { return m_particle; }

};

class ForceGeneratorComponent : public Component
{
private:
	std::shared_ptr<ForceGenerator> m_ForceGen;
public:
	void SetDragGenerator(float velocityComponent, float velocitySquaredComponent);
	void SetSpringGenerator(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle, glm::vec3 localAttachPoint = glm::vec3(), glm::vec3 attachPoint = glm::vec3());
	void SetSpringGenerator(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint = glm::vec3());
	void SetTorqueGenerator(glm::vec3 torque);

	std::weak_ptr<ForceGenerator> GetGenerator() { return m_ForceGen; }
};

class ForceRegistryComponent : public Component
{
private:
	std::shared_ptr<ForceRegistry> m_ForceReg = std::make_shared<ForceRegistry>();
public:
	void Add(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	void Remove(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	void Clear();
	void Update(float deltaTime) override;
};

}