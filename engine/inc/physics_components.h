#pragma once

#include <component.h>
#include <physics.h>
#include <collision.h>

#include <vector>

namespace PEngine
{

class ParticleComponent : public Component
{
private:
	std::shared_ptr<Particle> m_particle;

	glm::vec3 m_offsetFromOrigin = glm::vec3();
	glm::vec3 lastPos = glm::vec3();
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
	void SetOffset(glm::vec3 offset) { m_offsetFromOrigin = offset; }

	glm::vec3 GetAcceleration() { return m_particle->GetAcceleration(); }
	glm::vec3 GetVelocity() { return m_particle->GetVelocity(); }
	glm::vec3 GetPosition() { return m_particle->GetPointInWorldSpace(-m_offsetFromOrigin); }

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

class CollisionHandlerComponent : Component
{
private:
	std::shared_ptr<CollisionDetector> m_detector;
	std::shared_ptr<CollisionResolver> m_resolver;
	std::shared_ptr<CollisionData> m_data;

	std::vector<std::weak_ptr<BoundingSphere>> m_spheres;
	std::vector<std::weak_ptr<Plane>> m_planes;

	unsigned int m_totalCollisions;
public:
	void Start() override;
	void Update(float deltaTime) override;
};

}