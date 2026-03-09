#pragma once

#include <glm/glm.hpp>

namespace PEngine
{
	//Non-rotating physics bodies
	class Particle
	{
#define damping 0.9999f //Used to account for numerical instability which could otherwise cause slight acceleration over time
	public:
		void SetMass(float mass) { inverseMass = 1.f / mass; }
		void SetInverseMass(float inverseMass) { this->inverseMass = inverseMass; }

		//Sets a constant acceleration which isn't reset each frame e.g. acceleration due to gravity
		void SetAcceleration(glm::vec3 acceleration) { this->acceleration = acceleration; }

		glm::vec3 GetVelocity() { return velocity; }
		glm::vec3 GetPosition() { return position; }

		void AddForce(glm::vec3 force) { totalForce += force; }

		void Update(float deltaTime);

		Particle();
		Particle(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
		~Particle();
	protected:
		glm::vec3 totalForce = glm::vec3();
		glm::vec3 acceleration = glm::vec3();
		glm::vec3 velocity;
		glm::vec3 position;
		float inverseMass;
	};

	//Interface for updating various types of forces
	class ForceGenerator
	{
	public:
		virtual void UpdateForce(Particle* particle, float deltaTime) = 0;
	};

	//Holds a vector of generators with their assigned particles
	class ForceRegistry
	{
		struct ForceRegistration
		{
			Particle* particle;
			ForceGenerator* generator;

			bool operator==(ForceRegistration& other)
			{
				if (particle == other.particle && generator == other.generator)
				{
					return true;
				}
				return false;
			}

			ForceRegistration(Particle* particle, ForceGenerator* generator)
			{
				this->particle = particle;
				this->generator = generator;
			}
		};

		typedef std::vector<ForceRegistration> Registrations;

	public:
		//Adds a registration with given particle and generator
		void Add(Particle* particle, ForceGenerator* generator);
		//Removes a registration with given particle and generator if it exists. Does not remove duplicates. Does not delete particle and generator
		void Remove(Particle* particle, ForceGenerator* generator);
		//Clears the vector. Does not delete particles and generators
		void Clear();
		
		void UpdateForces(float deltaTime);
	private:
		Registrations registrations;
	};

	class DragGen : ForceGenerator
	{
	public:
		void UpdateForce(Particle* particle, float deltaTime = 0.f) override;

		//Velocity component causes drag to scale with velocity, velocity squared component causes drag to scale with velocity squared
		DragGen(float velocityComponent, float velocitySquaredComponent)
		{
			k1 = velocityComponent;
			k2 = velocitySquaredComponent;
		}
	private:
		//Constant factor for force due to velocity
		float k1 = 1.f;
		//Constant factor for force due to velocity squared
		float k2 = 1.f;
	};

	class SpringGen : ForceGenerator
	{
	public:
		void UpdateForce(Particle* particle, float deltaTime = 0.f) override;

		SpringGen(float stiffness, float restLength, Particle* attachParticle)
		{
			k = stiffness;
			this->restLength = restLength;
			this->attachParticle = attachParticle;
		}
		SpringGen(float stiffness, float restLength, glm::vec3 attachPoint)
		{
			k = stiffness;
			this->restLength = restLength;
			this->attachPoint = attachPoint;
		}
	private:
		Particle* attachParticle = nullptr;
		glm::vec3 attachPoint;
		//Spring constant or "stiffness" of spring
		float k;
		//Length that the spring will try to return to
		float restLength;
	};
}