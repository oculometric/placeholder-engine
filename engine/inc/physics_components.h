#pragma once

#include <component.h>
#include <common.h>


namespace PEngine
{
class CollisionDetector;
class CollisionResolver;
class CollisionData;
class BoundingSphere;
class AABB;
class OBB;
class Plane;
class Primitive;
class Particle;
class ForceGenerator;
class ForceRegistry;

class ParticleComponent : public Component
{
protected:
	std::shared_ptr<Particle> m_particle;

	glm::vec3 m_offsetFromOrigin = glm::vec3();
	glm::vec3 lastPos = glm::vec3();
public:
	virtual void Start() override;

	void Update(float deltaTime) override;

	void UpdateFromTransform(float deltaTime);
	void UpdateToTransform();

	void SetMass(float mass);
	void SetInverseMass(float inverseMass);

	float GetMass();
	float GetInverseMass();

	void SetAcceleration(glm::vec3 acceleration);
	void SetVelocity(glm::vec3 velocity);
	void SetPosition(glm::vec3 position);
	void SetOffset(glm::vec3 offset);

	glm::vec3 GetAcceleration() const;
	glm::vec3 GetVelocity() const;
	glm::vec3 GetPosition() const;

	void AddForce(glm::vec3 force);
	void AddTorque(glm::dvec3 torque);

	std::shared_ptr<Particle> GetParticle();
};

class RigidbodyComponent : public ParticleComponent
{
public:
	void Start() override;
	void SetInertiaTensor(glm::dmat3 inertiaTensor);
	void SetInverseInertiaTensor(glm::dmat3 inverseInertiaTensor);
	///Set after mass
	void SetSphereInertiaTensor(float radius);
	///Set after mass
	void SetCuboidInertiaTensor(glm::vec3 size);
	void SetAngularVelocity(glm::vec3 velocity);
};

class CollisionHandlerComponent : public Component
{
private:
	std::shared_ptr<CollisionDetector> m_detector;
	std::shared_ptr<CollisionResolver> m_resolver;
	std::shared_ptr<CollisionData> m_data;

	std::vector<std::weak_ptr<ParticleComponent>> m_particles;
	std::vector<std::weak_ptr<BoundingSphere>> m_spheres;
	std::vector<std::weak_ptr<AABB>> m_boxes;
	std::vector<std::weak_ptr<OBB>> m_obbs;
	std::vector<std::weak_ptr<Plane>> m_planes;

	unsigned int m_totalCollisions = 0;
public:
	void Start() override;
	void Update(float deltaTime) override;

	void AddSphere(std::weak_ptr<BoundingSphere> sphere, std::weak_ptr<ParticleComponent> particle);
	void AddAABB(std::weak_ptr<AABB> box, std::weak_ptr<ParticleComponent> particle);
	void AddOBB(std::weak_ptr<OBB> box, std::weak_ptr<ParticleComponent> particle);
	void AddPlane(std::weak_ptr<Plane> plane);
};

class ForceGeneratorComponent : public Component
{
private:
	std::shared_ptr<ForceGenerator> m_ForceGen;
public:
	void SetDragGenerator(float velocityComponent, float velocitySquaredComponent, float angularVelocityComponent = 0.f, float angularVelocitySquaredComponent = 0.f);
	void SetSpringGenerator(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle, glm::vec3 localAttachPoint = glm::vec3(), glm::vec3 attachPoint = glm::vec3());
	void SetSpringGenerator(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint = glm::vec3());
	void SetTorqueGenerator(glm::vec3 torque);

	std::weak_ptr<ForceGenerator> GetGenerator();
};

class ForceRegistryComponent : public Component
{
private:
	std::shared_ptr<ForceRegistry> m_ForceReg;

public:
	ForceRegistryComponent();
	void Add(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	void Remove(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	void Clear();
	void Update(float deltaTime) override;
};

class ColliderComponent : public Component
{
private:
	std::shared_ptr<Primitive> m_collider;
public:
	void SetSphereCollider(std::shared_ptr<ParticleComponent> body, glm::dmat4 offset, float radius, CollisionHandlerComponent* handler);
	void SetAABBCollider(std::shared_ptr<ParticleComponent> body, glm::vec3 offset, glm::vec3 halfSize, CollisionHandlerComponent* handler);
	void SetOBBCollider(std::shared_ptr<ParticleComponent> body, glm::dmat4 offset, glm::vec3 halfSize, CollisionHandlerComponent* handler);
	void SetPlaneCollider(float offset, glm::vec3 normal, CollisionHandlerComponent* handler);
};


}