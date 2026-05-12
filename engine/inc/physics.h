#pragma once

#include <common.h>

namespace PEngine
{

///Non-rotating physics bodies
class Particle
{
public:
	void SetMass(float mass);
	void SetInverseMass(float inverseMass);

	float GetMass() const;
	float GetInverseMass() const;

	///Sets a constant acceleration which isn't reset each frame e.g. acceleration due to gravity
	void SetAcceleration(glm::vec3 acceleration);
	void SetVelocity(glm::vec3 velocity);
	void SetPosition(glm::vec3 position);

	void SetRestitution(float restitution);
	float GetRestitution() const;

	glm::vec3 GetAcceleration() const;
	glm::vec3 GetVelocity() const;
	glm::vec3 GetPosition() const;

	void AddForce(glm::vec3 force);

	virtual void Update(float deltaTime);

	Particle();
	Particle(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
	~Particle() {}

	virtual glm::vec3 GetPointInWorldSpace(glm::vec3 point) const;
	virtual glm::vec3 GetPointInLocalSpace(glm::vec3 point) const;

	///Implemented properly on rigidbody, here to accomodate generic force generators, functionally the same as AddForce() on particle class
	virtual void AddForceAtPosition(glm::vec3 force, glm::vec3 position);
	virtual void AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position);

	///Only implemented on rigidbody
	virtual void SetInverseInertiaTensor(glm::dmat3 inverseInertiaTensor) {}
	virtual void SetInertiaTensor(glm::dmat3 inertiaTensor) {}

	virtual void AddTorque(glm::dvec3 torque) {}

	virtual void SetAngularVelocity(glm::dvec3 angularVelocity) {}

	virtual void SetRotation(glm::dvec3 rotation) {}
	virtual void SetOrientation(glm::dquat orientation) {}

	virtual glm::dvec3 GetAngularVelocity() const;

	virtual glm::dquat GetOrientation() const;

	virtual glm::dvec3 GetRotation() const;
	virtual glm::dvec3 GetRotationInWorldSpace(glm::dvec3 rotation) const;
	virtual glm::dvec3 GetRotationInLocalSpace(glm::dvec3 rotation) const;

	virtual glm::dmat3 GetInverseInertiaTensor() const;
	virtual glm::dmat3 GetInverseInertiaTensorWorld() const;

	virtual void Rotate(glm::dvec3 rotator) {}

	virtual void CalculateDerivedData() {}
protected:
	glm::vec3 m_totalForce = glm::vec3();
	glm::vec3 m_acceleration = glm::vec3();
	glm::vec3 m_velocity;
	glm::vec3 m_position;
	float m_inverseMass;
	float m_restitution = 1.0f;

	///Used to account for numerical instability which could otherwise cause slight acceleration over time
	const float k_damping = 0.9999f;
};

class Rigidbody : public Particle
{
public:
	virtual void SetInverseInertiaTensor(glm::dmat3 inverseInertiaTensor) override;
	void SetInertiaTensor(glm::dmat3 inertiaTensor) override;

	void AddForceAtPosition(glm::vec3 force, glm::vec3 position) override;
	void AddForceAtLocalPosition(glm::vec3 force, glm::vec3 position) override;

	glm::vec3 GetPointInWorldSpace(glm::vec3 point) const override;
	glm::vec3 GetPointInLocalSpace(glm::vec3 point) const override;

	void AddTorque(glm::dvec3 torque) override;;

	void SetAngularVelocity(glm::dvec3 angularVelocity) override;

	void SetRotation(glm::dvec3 rotation) override;
	void SetOrientation(glm::dquat orientation) override;

	glm::dvec3 GetAngularVelocity() const override;

	glm::dquat GetOrientation() const override;

	glm::dvec3 GetRotation() const override;
	glm::dvec3 GetRotationInWorldSpace(glm::dvec3 rotation) const override;
	glm::dvec3 GetRotationInLocalSpace(glm::dvec3 rotation) const override;

	glm::dmat3 GetInverseInertiaTensor() const override;
	glm::dmat3 GetInverseInertiaTensorWorld() const override;

	void Rotate(glm::dvec3 rotator) override;

	void Update(float deltaTime) override;

	void CalculateDerivedData() override;

	Rigidbody();
	Rigidbody(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
protected:
	glm::dvec3 m_totalTorque = glm::dvec3();

	glm::dquat m_orientation = glm::quat(1., 0., 0., 0.);
	glm::dvec3 m_angularVelocity = glm::dvec3();

	///Given in local space
	glm::dmat3 m_inverseInertiaTensor = glm::mat3(1.f);

	///Derived

	///Used for converting between world and local space
	glm::dmat4 m_transformMatrix;

	glm::dmat3 m_worldInverseInertiaTensor;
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

		bool operator==(ForceRegistration& other);

		ForceRegistration(std::weak_ptr<Particle> particle, std::weak_ptr<ForceGenerator> generator);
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
	DragGen(float velocityComponent, float velocitySquaredComponent, float angularVelocityComponent = 0.f, float angularVelocitySquaredComponent = 0.f);

private:
	///Constant factor for force due to velocity
	float m_k1 = 1.f;
	///Constant factor for force due to velocity squared
	float m_k2 = 1.f;
	///Constant factor for force due to velocity
	float m_ak1 = 0.f;
	///Constant factor for force due to velocity squared
	float m_ak2 = 0.f;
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
	SpringGen(float stiffness, float restLength, std::weak_ptr<Particle> attachParticle, glm::vec3 localAttachPoint = glm::vec3(), glm::vec3 attachPoint = glm::vec3());
	/// <summary>
	/// Constructor for a spring attached to an absolute point in space
	/// </summary>
	/// <param name="stiffness">How stiff the string is</param>
	/// <param name="restLength">The length that the string will pull or push towards</param>
	/// <param name="attachPoint">The point in world space that the spring is attached to</param>
	/// <param name="localAttachPoint">The point on the local body where the spring is attached in local space</param>
	SpringGen(float stiffness, float restLength, glm::vec3 attachPoint, glm::vec3 localAttachPoint = glm::vec3());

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
	TorqueGen(glm::vec3 torque);

	void UpdateForce(std::weak_ptr<Particle> particle, float deltaTime);

private:
	glm::vec3 m_torque;
};
}