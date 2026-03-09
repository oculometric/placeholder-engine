#include <physics.h>

using namespace PEngine;

void Particle::Update(float deltaTime)
{
	if (inverseMass <= 0.f)
	{
		return; //0 inv mass is infinite therefore no movement
	}

	glm::vec3 finalAcceleration = acceleration + totalForce * inverseMass;

	velocity += finalAcceleration * deltaTime;
	velocity *= damping; //Prevent acceleration due to instability

	position += velocity * deltaTime;

	totalForce = glm::vec3();
}

Particle::Particle()
{
	position = glm::vec3();
	velocity = glm::vec3();
	inverseMass = 0.f;
}

Particle::Particle(glm::vec3 position, glm::vec3 velocity, float mass)
{
	this->position = position;
	this->velocity = velocity;

	inverseMass = 0.f;

	if (mass > 0.f)
	{
		inverseMass = 1.f / mass;
	}
}