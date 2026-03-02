#pragma once

#include <glm/glm.hpp>

namespace PEngine
{
	class Particle
	{
#define damping 0.9999f //Used to account for numerical instability which could otherwise cause slight acceleration over time
	public:
		void SetMass(float mass) { inverseMass = 1.f / mass; }
		void SetInverseMass(float inverseMass) { this->inverseMass = inverseMass; }

		void AddForce(glm::vec3 force) { totalForce += force; }

		void Update(float deltaTime);

		Particle();
		Particle(glm::vec3 position, glm::vec3 velocity, float mass = 0.f);
		~Particle();
	protected:
		glm::vec3 totalForce;
		glm::vec3 acceleration = glm::vec3();
		glm::vec3 velocity;
		glm::vec3 position;
		float inverseMass;
	};
}