#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/quaternion.hpp>
#include <memory>
namespace PEngine
{

///Non-rotating physics bodies
class Particle
{
public:
	void SetMass(float mass) { m_inverseMass = 1.f / mass; }
	void SetInverseMass(float inverseMass) { m_inverseMass = inverseMass; }

	float GetMass() const
	{
		if (m_inverseMass != 0.f)
		{
			return 1 / m_inverseMass;
		}
		return 0.f;
	}
	float GetInverseMass() const { return m_inverseMass; }

	///Sets a constant acceleration which isn't reset each frame e.g. acceleration due to gravity
	void SetAcceleration(glm::vec3 acceleration) { m_acceleration = acceleration; }
	void SetVelocity(glm::vec3 velocity) { m_velocity = velocity; }
	void SetPosition(glm::vec3 position) { m_position = position; }

	glm::vec3 GetAcceleration() const { return m_acceleration; }
	glm::vec3 GetVelocity() const { return m_velocity; }
	glm::vec3 GetPosition() const { return m_position; }

	void AddForce(glm::vec3 force) { m_totalForce += force; }

	///Implemented properly on rigidbody, here to accomodate generic force generators, functionally the same as AddForce() on particle class
	virtual void AddForceAtPosition(glm::vec3 force, glm::vec3 position) { AddForce(force); };
	virtual void AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position) { AddForce(force); };

	virtual glm::vec3 GetPositionInWorldSpace(glm::vec3 position) const { return m_position + position; }
	virtual glm::vec3 GetPositionInLocalSpace(glm::vec3 position) const { return position - m_position; }

	///Only implemented on rigidbody
	virtual void SetInertiaTensor(glm::mat3 inertiaTensor) {}

	virtual void AddTorque(glm::vec3 torque) {}

	virtual void SetRotation(glm::vec3 rotation) {}

	virtual glm::quat GetOrientation() const { return glm::quat(); }

	virtual glm::vec3 GetRotation() const { return glm::vec3(); }
	virtual glm::vec3 GetRotationInWorldSpace(glm::vec3 rotation) const { return glm::vec3(); }
	virtual glm::vec3 GetRotationInLocalSpace(glm::vec3 rotation) const { return glm::vec3(); }

	virtual void Update(float deltaTime);

	Particle();
	Particle(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
	~Particle() {}
protected:
	glm::vec3 m_totalForce = glm::vec3();
	glm::vec3 m_acceleration = glm::vec3();
	glm::vec3 m_velocity;
	glm::vec3 m_position;
	float m_inverseMass;

	///Used to account for numerical instability which could otherwise cause slight acceleration over time
	const float k_damping = 0.9999f; 
};

class Rigidbody : public Particle
{
public:
	void SetInertiaTensor(glm::mat3 inertiaTensor) override { m_inverseInertiaTensor = glm::inverse(inertiaTensor); }

	void AddForceAtPosition(glm::vec3 force, glm::vec3 position) override;
	void AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position) override;

	glm::vec3 GetPositionInWorldSpace(glm::vec3 position) const override { return m_transformMatrix * glm::vec4(position, 1); }
	glm::vec3 GetPositionInLocalSpace(glm::vec3 position) const override { return glm::inverse(m_transformMatrix) * glm::vec4(position, 1); }

	void AddTorque(glm::vec3 torque) override { m_totalTorque += torque; };

	void SetRotation(glm::vec3 rotation) override;

	glm::quat GetOrientation() const override { return m_orientation; }

	glm::vec3 GetRotation() const override;
	glm::vec3 GetRotationInWorldSpace(glm::vec3 rotation) const override;
	glm::vec3 GetRotationInLocalSpace(glm::vec3 rotation) const override;

	void Update(float deltaTime) override;

	Rigidbody();
	Rigidbody(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
protected:
	glm::vec3 m_totalTorque = glm::vec3();

	glm::quat m_orientation = glm::quat(1.f, 0.f, 0.f, 0.f);
	glm::vec3 m_angularVelocity = glm::vec3();

	///Given in local space
	glm::mat3 m_inverseInertiaTensor = glm::mat3(1.f);

	///Derived

	///Used for converting between world and local space
	glm::mat4 m_transformMatrix;

	glm::mat3 m_worldInverseInertiaTensor;

	void CalculateDerivedData();
};

///Interface for updating various types of forces
class ForceGenerator
{
public:
	virtual ~ForceGenerator() {}
	virtual void UpdateForce(std::weak_ptr<Particle> particle, float deltaTime) = 0;
};

///Holds a vector of generators with their assigned particles
class ForceRegistry
{
	struct ForceRegistration
	{
		std::weak_ptr<Particle> particle;
		std::weak_ptr<ForceGenerator> generator;

		bool operator==(ForceRegistration& other)
		{
			if (particle.lock() == other.particle.lock() && generator.lock() == other.generator.lock())
			{
				return true;
			}
			return false;
		}

		ForceRegistration(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator)
		{
			this->particle = particle;
			this->generator = generator;
		}
	};

	typedef std::vector<ForceRegistration> Registrations;

public:
	///Adds a registration with given particle and generator
	void Add(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	///Removes a registration with given particle and generator if it exists. Does not remove duplicates. Does not delete particle and generator
	void Remove(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
	///Clears the vector. Does not delete particles and generators
	void Clear();
		
	void UpdateForces(float deltaTime);
private:
	Registrations m_registrations;
};

class DragGen : public ForceGenerator
{
public:
	void UpdateForce(std::weak_ptr<Particle> particle, float deltaTime = 0.f) override;

	///Velocity component causes drag to scale with velocity, velocity squared component causes drag to scale with velocity squared
	DragGen(float velocityComponent, float velocitySquaredComponent)
	{
		m_k1 = velocityComponent;
		m_k2 = velocitySquaredComponent;
	}
private:
	///Constant factor for force due to velocity
	float m_k1 = 1.f;
	///Constant factor for force due to velocity squared
	float m_k2 = 1.f;
};

class SpringGen : public ForceGenerator
{
public:
	void UpdateForce(std::weak_ptr<Particle> particle, float deltaTime = 0.f) override;

	/// <summary>
	/// Constructor for a spring attached to another body
	/// </summary>
	/// <param name="stiffness"></param>
	/// <param name="restLength"></param>
	/// <param name="attachParticle"></param>
	/// <param name="localAttachPoint"></param>
	/// <param name="attachPoint"></param>
	SpringGen(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle, glm::vec3 localAttachPoint = glm::vec3(), glm::vec3 attachPoint = glm::vec3())
	{
		m_k = stiffness;
		m_restLength = restLength;
		m_attachParticle = attachParticle;
		m_localAttachPoint = localAttachPoint;
		m_attachPoint = attachPoint;
	}
	/// <summary>
	/// Constructor for a spring attached to an absolute point in space
	/// </summary>
	/// <param name="stiffness">How stiff the string is</param>
	/// <param name="restLength">The length that the string will pull or push towards</param>
	/// <param name="attachPoint">The point in world space that the spring is attached to</param>
	/// <param name="localAttachPoint">The point on the local body where the spring is attached in local space</param>
	SpringGen(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint = glm::vec3())
	{
		m_k = stiffness;
		m_restLength = restLength;
		m_attachPoint = attachPoint;
		m_localAttachPoint = localAttachPoint;
	}
private:
	std::weak_ptr<Particle> m_attachParticle;
	glm::vec3 m_attachPoint = glm::vec3();
	glm::vec3 m_localAttachPoint = glm::vec3();
	///Spring constant or "stiffness" of spring
	float m_k;
	///Length that the spring will try to return to
	float m_restLength;
};

class TorqueGen : public ForceGenerator
{
public:
	void UpdateForce(std::weak_ptr<Particle> particle, float deltaTime = 0.f) override { particle.lock()->AddTorque(m_torque); }

	TorqueGen(glm::vec3 torque) { m_torque = torque; }
private:
	glm::vec3 m_torque;
};

class Collision
{
public:
	Particle* m_particles[2];

	float m_restitution;

	glm::vec3 m_contactNormal;

	float GetPenetration() const { return m_penetration; }

	float CalculateSeperatingVelocity() const;

	void ResolveCollision(float deltaTime);
protected:
private:
	float m_penetration;

	void ResolveVelocity(float deltaTime);
	void ResolveInterpenetration(float deltaTime);
};

class CollisionResolver
{
public:
	void SetIterations(unsigned int iterations) { m_iterations = iterations; }

	void ResolveCollisions(Collision* collisionArray, unsigned int numCollisions, float deltaTime);

	CollisionResolver(unsigned int iterations)
	{
		m_iterations = iterations;
	}
protected:
	unsigned int m_iterations;
};
}