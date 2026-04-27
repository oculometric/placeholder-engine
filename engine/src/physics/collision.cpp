#include <collision.h>
#include <physics.h>
#include <logger.h>

using namespace PEngine;

void Contact::ResolveCollision(float deltaTime)
{
	m_relativeContactPoint[0] = m_contactPoint - m_particles[0].lock()->GetPosition();
	if (!m_particles[1].expired())
	{
		m_relativeContactPoint[1] = m_contactPoint - m_particles[1].lock()->GetPosition();
	}
	MakeOrthonormalBasis();
	ResolveVelocity(deltaTime);
	ResolveInterpenetration(deltaTime);
}

void Contact::SetBodyData(std::weak_ptr<Particle> a, std::weak_ptr<Particle> b)
{
	m_particles[0] = a;
	m_particles[1] = b;
}

float Contact::GetPenetration() const
{ return m_penetration; }

float Contact::CalculateSeperatingVelocity() const
{
	glm::vec3 relativeVelocity = m_particles[0].lock()->GetVelocity();
	if (!m_particles[1].expired())
	{
		relativeVelocity -= m_particles[1].lock()->GetVelocity();
	}
	return glm::dot(relativeVelocity, m_contactNormal);
}

void Contact::ResolveVelocity(float deltaTime)
{
	///Calculate unit impulse
	glm::vec3 impulsiveTorquePerUnit = glm::cross(m_relativeContactPoint[0], m_contactNormal);

	///Calculate angular inertia
	glm::vec3 angularInertia = m_particles[0].lock()->GetInverseInertiaTensor() * impulsiveTorquePerUnit;
	///Change angular inertia to correct basis
	angularInertia = glm::cross(angularInertia, m_relativeContactPoint[0]);

	///Linear inertia due to rotation
	float inertia = glm::dot(angularInertia, m_contactNormal);

	///Add linear inertia
	inertia += m_particles[0].lock()->GetInverseMass();

	///Calculate closing velocity
	glm::vec3 velocity = glm::cross(m_particles[0].lock()->GetAngularVelocity(), glm::dvec3(m_relativeContactPoint[0]));
	velocity += m_particles[0].lock()->GetVelocity();

	if (!m_particles[1].expired())
	{
		///Calculate unit impulse
		impulsiveTorquePerUnit = glm::cross(m_relativeContactPoint[1], m_contactNormal);

		///Calculate angular inertia
		angularInertia = m_particles[1].lock()->GetInverseInertiaTensor() * impulsiveTorquePerUnit;
		///Change angular inertia to correct basis
		angularInertia = glm::cross(angularInertia, m_relativeContactPoint[1]);

		///Add inertia due to rotation
		inertia += glm::dot(angularInertia, m_contactNormal);

		///Add linear inertia
		inertia += m_particles[1].lock()->GetInverseMass();

		///Calculate closing velocity
		velocity += glm::cross(m_particles[1].lock()->GetAngularVelocity(), glm::dvec3(m_relativeContactPoint[1]));
		velocity += m_particles[1].lock()->GetVelocity();
	}

	///Convert velocity to contact basis
	velocity = velocity * glm::transpose(m_toWorld);
	float desiredVelocityChange = -velocity.x * (1 + m_restitution);

	///Calculate impulse
	glm::vec3 impulse = { desiredVelocityChange / inertia, 0, 0 };
	///Covert impulse back to world basis
	impulse = impulse * m_toWorld;

	///Calculate final velocity change
	glm::vec3 velocityChange = impulse * m_particles[0].lock()->GetInverseMass();

	///Calculate angular velocity change
	glm::vec3 impulsiveTorque = glm::cross(impulse, m_relativeContactPoint[0]);
	glm::vec3 angularVelChange = impulsiveTorque * m_particles[0].lock()->GetInverseInertiaTensor();

	///Apply to object
	m_particles[0].lock()->SetVelocity(m_particles[0].lock()->GetVelocity() + velocityChange);
	m_particles[0].lock()->SetAngularVelocity(m_particles[0].lock()->GetAngularVelocity() + glm::dvec3(angularVelChange));

	if (!m_particles[1].expired())
	{
		impulse = -impulse;

		///Calculate final velocity change
		glm::vec3 finalVelChange = impulse * m_particles[1].lock()->GetInverseMass();

		///Calculate angular velocity change
		glm::vec3 impulsiveTorque = glm::cross(impulse, m_relativeContactPoint[1]);
		glm::vec3 angularVelChange = impulsiveTorque * m_particles[1].lock()->GetInverseInertiaTensor();

		///Apply to object
		m_particles[1].lock()->SetVelocity(m_particles[1].lock()->GetVelocity() + finalVelChange);
		m_particles[1].lock()->SetAngularVelocity(m_particles[1].lock()->GetAngularVelocity() + glm::dvec3(angularVelChange));
	}

	/*///Calculate new seperating velocity
	float seperatingVelocity = CalculateSeperatingVelocity();
	if (seperatingVelocity > 0)
	{
		return;
	}
	float newSeperatingVelocity = -seperatingVelocity * m_restitution;

	///Calculate velocity due to acceleration
	glm::vec3 totalAcceleration = m_particles[0]->GetAcceleration();
	if (m_particles[1] != nullptr)
	{
		totalAcceleration -= m_particles[1]->GetAcceleration();
	}
	float velocityDueToAcceleration = glm::dot(totalAcceleration, m_contactNormal) * deltaTime;

	///Cancel out velocity due to acceleration
	if (velocityDueToAcceleration < 0)
	{
		newSeperatingVelocity += m_restitution * velocityDueToAcceleration;

		if (newSeperatingVelocity < 0)
		{
			newSeperatingVelocity = 0;
		}
	}

	///Velocity to apply
	float velocityChange = newSeperatingVelocity - seperatingVelocity;

	///Calculate total inverse mass
	float totalInvMass = m_particles[0]->GetInverseMass();
	if (m_particles[1] != nullptr)
	{
		totalInvMass += m_particles[1]->GetInverseMass();
	}

	///Verify that at least one object should be moved
	if (totalInvMass <= 0)
	{
		return;
	}

	///Calculate partial impulse to apply
	glm::vec3 partialImpulse = m_contactNormal * (velocityChange / totalInvMass);

	///Apply impulses
	m_particles[0]->SetVelocity(m_particles[0]->GetVelocity() + partialImpulse * m_particles[0]->GetInverseMass());
	if (m_particles[1] != nullptr)
	{
		m_particles[1]->SetVelocity(m_particles[1]->GetVelocity() + partialImpulse * -m_particles[1]->GetInverseMass());
	}*/
}

void Contact::ResolveInterpenetration(float deltaTime)
{
	///Finish early if there is no penetration
	if (m_penetration <= 0)
	{
		return;
	}

	float angularInertia[2] = { 0.f };
	float linearInertia[2] = { 0.f };

	float totalInertia = 0.f;

	for (unsigned int i = 0; i < 2; i++)
	{
		if (!m_particles[i].expired())
		{
			glm::mat3 inverseInertiaTensor = m_particles[i].lock()->GetInverseInertiaTensorWorld();

			glm::vec3 angularInertiaWorld = glm::cross(m_relativeContactPoint[0], m_contactNormal);
			angularInertiaWorld = angularInertiaWorld * inverseInertiaTensor;
			angularInertiaWorld = glm::cross(angularInertiaWorld, m_relativeContactPoint[0]);

			angularInertia[i] = glm::dot(angularInertiaWorld, m_contactNormal);

			linearInertia[i] = m_particles[i].lock()->GetInverseMass();

			totalInertia += linearInertia[i] + angularInertia[i];
		}
	}

	float linearDisplacement[2] = { linearInertia[0] * m_penetration / totalInertia, linearInertia[1] * -m_penetration / totalInertia };
	float angularDisplacement[2] = { angularInertia[0] * m_penetration / totalInertia, angularInertia[1] * -m_penetration / totalInertia };

	///Apply displacements
	for (unsigned int i = 0; i < 2; i++)
	{
		///Adjust displacements to account for large rotations
		float limit = k_angularLimit * glm::length(m_relativeContactPoint[i]);

		///Ensure angular movement is within limit
		if (std::abs(angularDisplacement[i]) > limit)
		{
			float totalDisplacement = linearDisplacement[i] + angularDisplacement[i];

			if (angularDisplacement[i] >= 0)
			{
				angularDisplacement[i] = limit;
			}
			else
			{
				angularDisplacement[i] = -limit;
			}

			///Give slack back to linear displacement
			linearDisplacement[i] = totalDisplacement - angularDisplacement[i];
		}

		if (!m_particles[i].expired())
		{
			m_particles[i].lock()->SetPosition(m_particles[i].lock()->GetPosition() + m_contactNormal * linearDisplacement[i] / (float)m_contactCount);

			glm::mat3 inverseInertiaTensor = m_particles[i].lock()->GetInverseInertiaTensorWorld();

			glm::vec3 impulsiveTorque = glm::cross(m_relativeContactPoint[i], m_contactNormal);

			float temp = angularInertia[i] * angularDisplacement[i];
			if (temp == 0.f)
			{
				continue;
			}
			glm::vec3 rotation = impulsiveTorque * inverseInertiaTensor / temp;

			m_particles[i].lock()->Rotate(rotation);
		}
	}

	/*float totalInverseMass = m_particles[0]->GetInverseMass();
	if (m_particles[1] != nullptr)
	{
		totalInverseMass += m_particles[1]->GetInverseMass();
	}

	///Verify that at least one object should be moved
	if (totalInverseMass <= 0)
	{
		return;
	}

	glm::vec3 partialMovement = m_contactNormal * (m_penetration / totalInverseMass);

	m_particles[0]->SetPosition(m_particles[0]->GetPosition() + partialMovement * m_particles[0]->GetInverseMass());

	if (m_particles[1] != nullptr)
	{
		m_particles[1]->SetPosition(m_particles[1]->GetPosition() - partialMovement * m_particles[1]->GetInverseMass());
	}*/
}

void Contact::MakeOrthonormalBasis()
{
	glm::vec3 contactTangent[2] = { glm::vec3() };

	///Check whether normal is closer to x or y
	if (std::abs(m_contactNormal.x) > std::abs(m_contactNormal.y))
	{
		const float scaleFactor = 1.f / sqrt(m_contactNormal.z * m_contactNormal.z + m_contactNormal.x * m_contactNormal.x);

		///Make new x perpendicular to world y
		contactTangent[0].x = m_contactNormal.z * scaleFactor;
		contactTangent[0].y = 0.f;
		contactTangent[0].z = -m_contactNormal.x * scaleFactor;

		///Make new y perpendicular to x and z
		contactTangent[1].x = m_contactNormal.y * contactTangent[0].x;
		contactTangent[1].y = m_contactNormal.z * contactTangent[0].x - m_contactNormal.x * contactTangent[0].z;
		contactTangent[1].z = -m_contactNormal.y * contactTangent[0].x;
	}
	else
	{
		const float scaleFactor = 1.f / sqrt(m_contactNormal.z * m_contactNormal.z + m_contactNormal.y * m_contactNormal.y);

		///Make new x perpendicular to world x
		contactTangent[0].x = 0.f;
		contactTangent[0].y = -m_contactNormal.z * scaleFactor;
		contactTangent[0].z = m_contactNormal.y * scaleFactor;

		///Make new y perpendicular to x and z
		contactTangent[1].x = m_contactNormal.y * contactTangent[0].z - m_contactNormal.z * contactTangent[0].y;
		contactTangent[1].y = -m_contactNormal.x * contactTangent[0].z;
		contactTangent[1].z = m_contactNormal.x * contactTangent[0].y;
	}
	
	///Make the matrix
	m_toWorld = glm::mat3(m_contactNormal, contactTangent[0], contactTangent[1]);
}

CollisionData::CollisionData(int totalContacts)
{
	m_remainingContacts = totalContacts;
}

glm::vec3 Primitive::GetPosition() const
{ 
	return m_offset * glm::dvec4(m_body->GetPosition(), 0); 
}

Primitive::Primitive()
{
	m_body = nullptr;
	m_offset = glm::dmat4();
}

Primitive::Primitive(std::shared_ptr<Particle> body, glm::dmat4 offset)
{
	m_body = body;
	m_offset = offset;
}

Primitive::~Primitive()
{
	m_body = nullptr;
}

float BoundingSphere::GetRadius() const
{ return m_radius; }

BoundingSphere::BoundingSphere(std::shared_ptr<Particle> body, glm::dmat4 offset, float radius): Primitive(body, offset)
{
	m_radius = radius;
}

glm::vec3 AABB::GetHalfSize() const
{
	return m_halfSize;
}

glm::vec3 AABB::GetPosition() const
{
	return m_body->GetPosition() + m_offset;
}

AABB::AABB(std::shared_ptr<Particle> body, glm::vec3 offset, glm::vec3 halfSize)
{
	m_body = body;
	m_offset = offset;
	m_halfSize = halfSize;
}

glm::vec3 Plane::GetNormal() const
{ return m_normal; }

float Plane::GetOffset() const
{ return m_offset; }

Plane::Plane(std::shared_ptr<Particle> body, float offset, glm::vec3 normal)
{
	m_body = body;
	m_offset = offset;
	m_normal = normal;
}

bool CollisionDetector::SphereSphere(const BoundingSphere& a, const BoundingSphere& b, CollisionData* data)
{
	if (data->m_remainingContacts <= 0)
	{
		return false;
	}

	glm::vec3 aPos = a.GetPosition();
	glm::vec3 distance = aPos - b.GetPosition();
	float distSquared = glm::dot(distance, distance);
	float radSum = a.GetRadius() + b.GetRadius();
	if (distSquared >= radSum * radSum)
	{
		return false;
	}

	float length = glm::length(distance);

	glm::vec3 normal = distance / length;

	Contact* contact = new Contact();
	contact->m_contactNormal = normal;
	contact->m_contactPoint = aPos + distance / 2.f;
	contact->m_penetration = radSum - length;
	contact->SetBodyData(a.GetBody(), b.GetBody());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

	return true;
}

bool CollisionDetector::SphereHalfSpace(const BoundingSphere& sphere, const Plane& plane, CollisionData* data)
{
	if (data->m_remainingContacts <= 0)
	{
		return false;
	}

	glm::vec3 spherePos = sphere.GetPosition();

	glm::vec3 normal = plane.GetNormal();

	float sphereDist = glm::dot(normal, spherePos) - sphere.GetRadius() - plane.GetOffset();

	if (sphereDist >= 0)
	{
		return false;
	}

	Contact* contact = new Contact();
	contact->m_contactNormal = normal;
	contact->m_penetration = -sphereDist;
	contact->m_contactPoint = spherePos - normal * (sphereDist + sphere.GetRadius());
	contact->SetBodyData(sphere.GetBody(), std::weak_ptr<Particle>());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

	return true;
}

bool CollisionDetector::AABBSphere(const BoundingSphere& sphere, const AABB& box, CollisionData* data)
{
	glm::vec3 boxHalfSize = box.GetHalfSize();
	float sphereRadius = sphere.GetRadius();
	glm::vec3 boxPos = box.GetPosition();
	///Both non-rotating bodies so only need subtraction
	glm::vec3 relativeSpherePos = sphere.GetPosition() - boxPos;

	///If sphere centre is within box then closest point would be the sphere's centre
	glm::vec3 closestPoint = relativeSpherePos;

	///Find closest points on box
	if (relativeSpherePos.x > boxHalfSize.x)
	{
		closestPoint.x = boxHalfSize.x;
	}
	else if (relativeSpherePos.x < -boxHalfSize.x)
	{
		closestPoint.x = -boxHalfSize.x;
	}
	if (relativeSpherePos.y > boxHalfSize.y)
	{
		closestPoint.y = boxHalfSize.y;
	}
	else if (relativeSpherePos.y < -boxHalfSize.y)
	{
		closestPoint.y = -boxHalfSize.y;
	}
	if (relativeSpherePos.z > boxHalfSize.z)
	{
		closestPoint.z = boxHalfSize.z;
	}
	else if (relativeSpherePos.z < -boxHalfSize.z)
	{
		closestPoint.z = -boxHalfSize.z;
	}

	///Check for collision
	glm::vec3 displacement = closestPoint - relativeSpherePos;
	displacement = displacement * displacement;
	float distanceSquared = displacement.x + displacement.y + displacement.z;
	if (distanceSquared > sphereRadius * sphereRadius)
	{
		return false;
	}

	glm::vec3 worldClosestPoint = closestPoint + boxPos;

	Contact* contact = new Contact();
	contact->m_contactNormal = closestPoint / glm::vec3(std::abs(closestPoint.x), std::abs(closestPoint.y), std::abs(closestPoint.z));
	contact->m_penetration = sphereRadius - std::sqrt(distanceSquared);
	contact->m_contactPoint = worldClosestPoint;
	contact->SetBodyData(box.GetBody(), sphere.GetBody());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

	return true;
}

bool CollisionDetector::AABBHalfSpace(const AABB& box, const Plane& plane, CollisionData* data)
{
	if (data->m_remainingContacts <= 0)
	{
		return false;
	}

	static glm::vec3 signs[8] = { {1.f,1.f,1.f},{-1.f,1.f,1.f},{1.f,-1.f,1.f},{-1.f,-1.f,1.f},{1.f,1.f,-1.f},{-1.f,1.f,-1.f},{1.f,-1.f,-1.f},{-1.f,-1.f,-1.f} };

	Contact* contact[4];
	unsigned int index = 0;
	bool hasCollided = false;

	glm::vec3 planeNormal = plane.GetNormal();
	float planeOffset = plane.GetOffset();

	///Check each vertex
	for (unsigned int i = 0; i < 8; i++)
	{
		glm::vec3 vertexPos = box.GetPosition() + signs[i] * box.GetHalfSize();

		float vertexOffset = glm::dot(vertexPos, planeNormal);

		if (vertexOffset > planeOffset)
		{
			continue;
		}
		hasCollided = true;

		contact[index] = new Contact();
		contact[index]->m_contactPoint = planeNormal * (vertexOffset - planeOffset) / 2.f + vertexPos;
		contact[index]->m_contactNormal = planeNormal;
		contact[index]->m_penetration = planeOffset - vertexOffset;
		contact[index]->SetBodyData(box.GetBody(), std::weak_ptr<Particle>());
		index++;

		if (index == 4)
		{
			//Prevent from attempting to generate more than 4 contacts if completely beyond plane
			break;
		}
	}

	if (!hasCollided)
	{
		return false;
	}

	for (int i = 0; i < 4; i++)
	{
		if (i > index)
		{
			break;
		}
		contact[i]->m_contactCount = index;
		data->m_contacts.push_back(contact[i]);
		data->m_remainingContacts--;
	}

	return true;
}

bool CollisionDetector::OBBHalfSpace(const OBB& box, const Plane& plane, CollisionData* data)
{
	if (data->m_remainingContacts <= 0)
	{
		return false;
	}

	static glm::vec3 signs[8] = { {1.f,1.f,1.f},{-1.f,1.f,1.f},{1.f,-1.f,1.f},{-1.f,-1.f,1.f},{1.f,1.f,-1.f},{-1.f,1.f,-1.f},{1.f,-1.f,-1.f},{-1.f,-1.f,-1.f} };

	Contact* contact[4];
	unsigned int index = 0;
	bool hasCollided = false;

	glm::vec3 planeNormal = plane.GetNormal();
	float planeOffset = plane.GetOffset();

	glm::dmat4 transMat = glm::mat3_cast(box.GetBody()->GetOrientation());
	transMat[3] = glm::dvec4(box.GetPosition(), 1.);

	///Check each vertex
	for (unsigned int i = 0; i < 8; i++)
	{
		glm::vec3 vertexPos = transMat * glm::dvec4(signs[i] * box.GetHalfSize(), 1.f);

		float vertexOffset = glm::dot(vertexPos, planeNormal);

		if (vertexOffset > planeOffset)
		{
			continue;
		}
		hasCollided = true;

		contact[index] = new Contact();
		contact[index]->m_contactPoint = planeNormal * (vertexOffset - planeOffset) / 2.f + vertexPos;
		contact[index]->m_contactNormal = planeNormal;
		contact[index]->m_penetration = planeOffset - vertexOffset;
		contact[index]->SetBodyData(box.GetBody(), std::weak_ptr<Particle>());
		index++;

		if (index == 4)
		{
			//Prevent from attempting to generate more than 4 contacts if completely beyond plane
			break;
		}
	}

	if (!hasCollided)
	{
		return false;
	}

	for (int i = 0; i < 4; i++)
	{
		if (i >= index)
		{
			break;
		}
		contact[i]->m_contactCount = index;
		data->m_contacts.push_back(contact[i]);
		data->m_remainingContacts--;
	}

	return true;
}

bool CollisionDetector::TestAABBAABB(const AABB& a, const AABB& b)
{
	glm::vec3 aCentre = a.GetPosition();
	glm::vec3 bCentre = b.GetPosition();
	glm::vec3 aHalfSize = a.GetHalfSize();
	glm::vec3 bHalfSize = b.GetHalfSize();
	if (std::abs(aCentre.x - bCentre.x) > (aHalfSize.x + bHalfSize.x))
	{
		return false;
	}

	if (std::abs(aCentre.y - bCentre.y) > (aHalfSize.y + bHalfSize.y))
	{
		return false;
	}

	if (std::abs(aCentre.z - bCentre.z) > (aHalfSize.z + bHalfSize.z))
	{
		return false;
	}

	return true;
}

void CollisionResolver::SetIterations(unsigned int iterations)
{ m_iterations = iterations; }

void CollisionResolver::ResolveCollisions(std::vector<Contact*> collisionArray, unsigned int numCollisions, float deltaTime) const
{
	if (numCollisions == 0)
	{
		return;
	}

	//for (unsigned int iteration = 0; iteration < m_iterations; iteration++)
	{
		//float minSeperatingVelocity = FLT_MAX;
		//std::vector<Contact*>::iterator minIndex = collisionArray.end();

		for (auto i = collisionArray.begin(); i != collisionArray.end(); i++)
		{
			/*float seperatingVelocity = (*i)->CalculateSeperatingVelocity();
			if (seperatingVelocity < 0 || (*i)->GetPenetration() > 0)
			{
				minSeperatingVelocity = seperatingVelocity;
				minIndex = i;
			}*/

			(*i)->ResolveCollision(deltaTime);
		}

		/*if (minIndex == collisionArray.end())
		{
			break;
		}*/
	}
}

CollisionResolver::CollisionResolver(unsigned int iterations)
{
	m_iterations = iterations;
}
