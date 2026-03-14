#pragma once

#include <component.h>
#include <physics.h>

namespace PEngine
{

class ParticleComponent : public Component
{
private:
	std::shared_ptr<Particle> m_particle;

public:
	void Start() override;

	void Update(float deltaTime) override;

	void SetMass(float mass) { m_particle->SetMass(mass); }
	void SetInverseMass(float inverseMass) { m_particle->SetInverseMass(inverseMass); }

	float GetMass() { return m_particle->GetMass();	}
	float GetInverseMass() { return m_particle->GetInverseMass(); }

	void SetAcceleration(glm::vec3 acceleration) { m_particle->SetAcceleration(acceleration); }
	void SetVelocity(glm::vec3 velocity) { m_particle->SetVelocity(velocity); }
	void SetPosition(glm::vec3 position) { m_particle->SetPosition(position); }

	glm::vec3 GetAcceleration() { return m_particle->GetAcceleration(); }
	glm::vec3 GetVelocity() { return m_particle->GetVelocity(); }
	glm::vec3 GetPosition() { return m_particle->GetPosition(); }

	void AddForce(glm::vec3 force) { m_particle->AddForce(force); }

};

}