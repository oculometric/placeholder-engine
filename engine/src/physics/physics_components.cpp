#include <physics_components.h>
#include <physics.h>
#include <entity.h>
#include <collision.h>
#include <logger.h>
#include <string>


using namespace PEngine;

void ParticleComponent::Start()
{
	m_particle = std::make_shared<Particle>(glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 0 }, 40.0f);
	///Set gravity of -5 ms^-2
	m_particle->SetAcceleration({ 0,0,-5 });

	UpdateFromTransform(1.f);
}

void ParticleComponent::Update(float deltaTime)
{
	UpdateFromTransform(deltaTime);

	m_particle->Update(deltaTime);

	UpdateToTransform();
}

void ParticleComponent::UpdateFromTransform(float deltaTime)
{
	glm::dquat orientation = GetEntity()->GetComponent<Transform>()->GetWorldOrientationQuat();

	m_particle->SetOrientation(orientation);

	///Calculate transform matrix
	glm::dmat3 rotMat = glm::mat3_cast(orientation);
	glm::dmat4 transformMatrix = rotMat;
	transformMatrix[3] = glm::dvec4(GetEntity()->GetComponent<Transform>()->GetWorldPosition(), 1);
	glm::vec3 startPos = transformMatrix * glm::vec4(m_offsetFromOrigin, 1);

	if (std::abs(startPos.x - lastPos.x) * deltaTime < 0.00001f)
	{
		startPos.x = lastPos.x;
	}

	if (std::abs(startPos.y - lastPos.y) * deltaTime < 0.00001f)
	{
		startPos.y = lastPos.y;
	}

	if (std::abs(startPos.z - lastPos.z) * deltaTime < 0.00001f)
	{
		startPos.z = lastPos.z;
	}
	SetPosition(startPos);
}

void ParticleComponent::UpdateToTransform()
{
	m_particle->CalculateDerivedData();
	lastPos = m_particle->GetPosition();

	GetEntity()->GetComponent<Transform>()->SetLocalPosition(GetPosition());
	GetEntity()->GetComponent<Transform>()->SetLocalOrientationQuat(m_particle->GetOrientation());
}

void ParticleComponent::SetMass(float mass)
{
	m_particle->SetMass(mass);
}

void ParticleComponent::SetInverseMass(float inverseMass)
{
	m_particle->SetInverseMass(inverseMass);
	if (inverseMass == 0.f)
	{
		m_particle->SetInverseInertiaTensor(glm::mat3(0.f));
	}
}

float ParticleComponent::GetMass()
{
	return m_particle->GetMass();
}

float ParticleComponent::GetInverseMass()
{
	return m_particle->GetInverseMass();
}

void ParticleComponent::SetAcceleration(glm::vec3 acceleration)
{
	m_particle->SetAcceleration(acceleration);
}

void ParticleComponent::SetVelocity(glm::vec3 velocity)
{
	m_particle->SetVelocity(velocity);
}

void ParticleComponent::SetPosition(glm::vec3 position)
{
	m_particle->SetPosition(position);
}

void ParticleComponent::SetOffset(glm::vec3 offset)
{
	m_offsetFromOrigin = offset;
}

glm::vec3 ParticleComponent::GetAcceleration() const
{
	return m_particle->GetAcceleration();
}

glm::vec3 ParticleComponent::GetVelocity() const
{
	return m_particle->GetVelocity();
}

glm::vec3 ParticleComponent::GetPosition() const
{
	return m_particle->GetPointInWorldSpace(-m_offsetFromOrigin);
}

void ParticleComponent::AddForce(glm::vec3 force)
{
	m_particle->AddForce(force);
}

void ParticleComponent::AddTorque(glm::dvec3 torque)
{
	m_particle->AddTorque(torque);
}

std::shared_ptr<Particle> ParticleComponent::GetParticle()
{
	return m_particle;
}

void RigidbodyComponent::Start()
{
	m_particle = std::make_shared<Rigidbody>(glm::vec3{ 0, 0, 0 }, glm::vec3{ 0, 0, 0 }, 40.0f);
	///Set gravity of -5 ms^-2
	m_particle->SetAcceleration({ 0,0,-5 });
	///Default inertia tensor
	m_particle->SetInertiaTensor(glm::mat3(1.f));
}

void RigidbodyComponent::SetInertiaTensor(glm::dmat3 inertiaTensor)
{
	m_particle->SetInertiaTensor(inertiaTensor);
}

void RigidbodyComponent::SetInverseInertiaTensor(glm::dmat3 inverseInertiaTensor)
{
	m_particle->SetInverseInertiaTensor(inverseInertiaTensor);
}

void RigidbodyComponent::SetSphereInertiaTensor(float radius)
{
	double temp = 2. / 5. * m_particle->GetMass() * radius * radius;
	m_particle->SetInertiaTensor(glm::dmat3(temp, 0., 0., 0., temp, 0., 0., 0., temp));
}

void RigidbodyComponent::SetCuboidInertiaTensor(glm::vec3 size)
{
	double temp = m_particle->GetMass() / 12.;
	glm::vec3 sizeSquared = size * size;
	m_particle->SetInertiaTensor(glm::dmat3(temp * (sizeSquared.y + sizeSquared.z), 0., 0., 0., temp * (sizeSquared.x + sizeSquared.z), 0., 0., 0., temp * (sizeSquared.y + sizeSquared.x)));
}

void RigidbodyComponent::SetAngularVelocity(glm::vec3 velocity)
{
	m_particle->SetAngularVelocity(velocity);
}

void ForceGeneratorComponent::SetDragGenerator(float velocityComponent, float velocitySquaredComponent, float angularVelocityComponent, float angularVelocitySquaredComponent)
{
	m_ForceGen.reset(new DragGen(velocityComponent, velocitySquaredComponent, angularVelocityComponent, angularVelocitySquaredComponent));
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

std::weak_ptr<ForceGenerator> ForceGeneratorComponent::GetGenerator()
{
	return m_ForceGen;
}

ForceRegistryComponent::ForceRegistryComponent()
{
	m_ForceReg = std::make_shared<ForceRegistry>();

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

void ColliderComponent::SetSphereCollider(std::shared_ptr<ParticleComponent> body, glm::dmat4 offset, float radius, CollisionHandlerComponent* handler)
{
	m_collider.reset(new BoundingSphere(body->GetParticle(), offset, radius));

	handler->AddSphere(std::static_pointer_cast<BoundingSphere>(m_collider), body);
}

void ColliderComponent::SetAABBCollider(std::shared_ptr<ParticleComponent> body, glm::vec3 offset, glm::vec3 halfSize, CollisionHandlerComponent* handler)
{
	std::shared_ptr<AABB> collider = std::make_shared<AABB>(body->GetParticle(), offset, halfSize);
	m_collider = collider;

	handler->AddAABB(collider, body);
}

void ColliderComponent::SetOBBCollider(std::shared_ptr<ParticleComponent> body, glm::dmat4 offset, glm::vec3 halfSize, CollisionHandlerComponent* handler)
{
	std::shared_ptr<OBB> collider = std::make_shared<OBB>(body->GetParticle(), offset, halfSize);
	m_collider = collider;

	handler->AddOBB(collider, body);
}

void ColliderComponent::SetPlaneCollider(float offset, glm::vec3 normal, CollisionHandlerComponent* handler)
{
	m_collider.reset(new Plane(nullptr, offset, normal));

	handler->AddPlane(std::static_pointer_cast<Plane>(m_collider));
}

void CollisionHandlerComponent::Start()
{
	m_totalCollisions = 50;
	m_data = std::make_shared<CollisionData>(m_totalCollisions);
	m_detector = std::make_shared<CollisionDetector>();
	m_resolver = std::make_shared <CollisionResolver>(m_totalCollisions * 2);
}

void PEngine::CollisionHandlerComponent::Update(float deltaTime)
{
	for (std::weak_ptr<ParticleComponent> particle : m_particles)
	{
		particle.lock()->UpdateFromTransform(deltaTime);
	}

	m_data->m_remainingContacts = m_totalCollisions;
	m_data->m_contacts.clear();

	for (unsigned int i = 0; i < m_spheres.size(); i++)
	{
		for (unsigned int j = i + 1; j < m_spheres.size(); j++)
		{
			m_detector->SphereSphere(*m_spheres[i].lock(), *m_spheres[j].lock(), m_data.get());
		}
		for (unsigned int j = 0; j < m_boxes.size(); j++)
		{
			m_detector->AABBSphere(*m_spheres[i].lock(), *m_boxes[j].lock(), m_data.get());
		}
		for (unsigned int j = 0; j < m_obbs.size(); j++)
		{
			m_detector->OBBSphere(*m_spheres[i].lock(), *m_obbs[j].lock(), m_data.get());
		}
		for (unsigned int j = 0; j < m_planes.size(); j++)
		{
			m_detector->SphereHalfSpace(*m_spheres[i].lock(), *m_planes[j].lock(), m_data.get());
		}
	}
	for (unsigned int i = 0; i < m_boxes.size(); i++)
	{
		for (unsigned int j = 0; j < m_planes.size(); j++)
		{
			m_detector->AABBHalfSpace(*m_boxes[i].lock(), *m_planes[j].lock(), m_data.get());
		}
	}
	for (unsigned int i = 0; i < m_obbs.size(); i++)
	{
		for (unsigned int j = i + 1; j < m_obbs.size(); j++)
		{
			//m_detector->OBBOBB(*m_obbs[i].lock(), *m_obbs[j].lock(), m_data.get());
		}
		for (unsigned int j = 0; j < m_planes.size(); j++)
		{
			m_detector->OBBHalfSpace(*m_obbs[i].lock(), *m_planes[j].lock(), m_data.get());
		}
	}

	m_resolver->ResolveCollisions(m_data->m_contacts, m_totalCollisions - m_data->m_remainingContacts, deltaTime);

	for (std::weak_ptr<ParticleComponent> particle : m_particles)
	{
		particle.lock()->UpdateToTransform();
	}
}

void CollisionHandlerComponent::AddSphere(std::weak_ptr<BoundingSphere> sphere, std::weak_ptr<ParticleComponent> particle)
{
	m_spheres.push_back(sphere);
	m_particles.push_back(particle);
}

void CollisionHandlerComponent::AddAABB(std::weak_ptr<AABB> box, std::weak_ptr<ParticleComponent> particle)
{
	m_boxes.push_back(box);
	m_particles.push_back(particle);
}

void CollisionHandlerComponent::AddOBB(std::weak_ptr<OBB> box, std::weak_ptr<ParticleComponent> particle)
{
	m_obbs.push_back(box);
	m_particles.push_back(particle);
}

void CollisionHandlerComponent::AddPlane(std::weak_ptr<Plane> plane)
{
	m_planes.push_back(plane);
}
