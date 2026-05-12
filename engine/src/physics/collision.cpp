#include <collision.h>
#include <physics.h>
#include <logger.h>

using namespace PEngine;

void Contact::PrepareCollision()
{
	m_relativeContactPoint[0] = m_contactPoint - m_particles[0].lock()->GetPosition();
	if (!m_particles[1].expired())
	{
		m_relativeContactPoint[1] = m_contactPoint - m_particles[1].lock()->GetPosition();
	}
	MakeOrthonormalBasis();

	PrepareVelocity();
}

void Contact::SetBodyData(std::weak_ptr<Particle> a, std::weak_ptr<Particle> b)
{
	m_particles[0] = a;
	m_particles[1] = b;
}

float Contact::GetPenetration() const
{ 
	return m_penetration; 
}

void Contact::SetPenetration(float penetration)
{
	m_penetration = penetration;
}

glm::vec3 Contact::GetClosingVelocity()
{
	return m_closingVelocity;
}

void Contact::SetClosingVelocity(glm::vec3 closingVelocity)
{
	m_closingVelocity = closingVelocity;
}

glm::vec3 Contact::GetRelativeContactPoint(unsigned int i)
{
	return m_relativeContactPoint[i];
}

glm::mat3 Contact::GetToWorld()
{
	return m_toWorld;
}

void Contact::CalculateDesiredVelocityChange()
{

	float restitution = m_restitution * m_particles[0].lock()->GetRestitution();
	if (!m_particles[1].expired())
	{
		restitution *= m_particles[1].lock()->GetRestitution();
	}

	if (std::abs(m_closingVelocity.x) < .5f)
	{
		restitution = 0.f;
	}

	m_desiredVelocityChange = -m_closingVelocity.x * (1 + restitution);
}

void Contact::PrepareVelocity()
{
	///Calculate closing velocity
	m_closingVelocity = glm::cross(m_particles[0].lock()->GetAngularVelocity(), glm::dvec3(m_relativeContactPoint[0]));
	m_closingVelocity += m_particles[0].lock()->GetVelocity();
	if (!m_particles[1].expired())
	{
		m_closingVelocity -= glm::cross(m_particles[1].lock()->GetAngularVelocity(), glm::dvec3(m_relativeContactPoint[1]));
		m_closingVelocity -= m_particles[1].lock()->GetVelocity();
	}

	///Convert velocity to contact basis
	m_closingVelocity = glm::transpose(m_toWorld) * m_closingVelocity;

	CalculateDesiredVelocityChange();
}

void Contact::ResolveVelocity(glm::vec3 linearChange[2], glm::vec3 angularChange[2])
{
	///Calculate unit impulse
	glm::vec3 impulsiveTorquePerUnit = glm::cross(m_relativeContactPoint[0], m_contactNormal);

	///Ignore rotation caused by floating point error
	if (glm::length(impulsiveTorquePerUnit) < 0.00001f)
	{
		impulsiveTorquePerUnit = glm::vec3();
	}

	///Calculate angular inertia
	glm::vec3 angularInertia = m_particles[0].lock()->GetInverseInertiaTensor() * impulsiveTorquePerUnit;
	///Change angular inertia to correct basis
	angularInertia = glm::cross(angularInertia, m_relativeContactPoint[0]);

	///Linear inertia due to rotation
	float inertia = glm::dot(angularInertia, m_contactNormal);

	///Add linear inertia
	inertia += m_particles[0].lock()->GetInverseMass();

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
	}

	if (inertia == 0.f)
	{
		return;
	}

	///Calculate impulse
	glm::vec3 impulse = { m_desiredVelocityChange / inertia, 0, 0 };
	///Covert impulse back to world basis
	impulse = m_toWorld * impulse;
	///Calculate final velocity change
	linearChange[0] = impulse * m_particles[0].lock()->GetInverseMass();

	///Calculate angular velocity change
	glm::vec3 impulsiveTorque = -glm::cross(impulse, m_relativeContactPoint[0]);
	angularChange[0] = m_particles[0].lock()->GetInverseInertiaTensor() * impulsiveTorque;

	///Apply to object
	m_particles[0].lock()->SetVelocity(m_particles[0].lock()->GetVelocity() + linearChange[0]);
	m_particles[0].lock()->SetAngularVelocity(m_particles[0].lock()->GetAngularVelocity() + glm::dvec3(angularChange[0]));

	if (!m_particles[1].expired())
	{
		impulse = -impulse;

		///Calculate final velocity change
		linearChange[1] = impulse * m_particles[1].lock()->GetInverseMass();

		///Calculate angular velocity change
		impulsiveTorque = -glm::cross(impulse, m_relativeContactPoint[1]);
		angularChange[1] = m_particles[1].lock()->GetInverseInertiaTensor() * impulsiveTorque;

		///Apply to object
		m_particles[1].lock()->SetVelocity(m_particles[1].lock()->GetVelocity() + linearChange[1]);
		m_particles[1].lock()->SetAngularVelocity(m_particles[1].lock()->GetAngularVelocity() + glm::dvec3(angularChange[1]));
	}
}

void Contact::ResolveInterpenetration(glm::vec3 linearChange[2], glm::vec3 angularChange[2])
{
	///Finish early if there is no penetration
	if (m_penetration <= 0)
	{
		return;
	}

	float linearInertia[2] = { 0.f };
	float angularInertia[2] = { 0.f };

	float totalInertia = 0.f;

	for (unsigned int i = 0; i < 2; i++)
	{
		if (!m_particles[i].expired())
		{
			glm::dmat3 inverseInertiaTensor = m_particles[i].lock()->GetInverseInertiaTensorWorld();

			glm::dvec3 angularInertiaWorld = glm::cross(m_relativeContactPoint[i], m_contactNormal);
			///Ignore rotation caused by floating point error
			if (glm::length(angularInertiaWorld) < 0.00001f)
			{
				angularInertiaWorld = glm::vec3();
			}
			angularInertiaWorld = inverseInertiaTensor * angularInertiaWorld;
			angularInertiaWorld = glm::cross(angularInertiaWorld, glm::dvec3(m_relativeContactPoint[i]));

			angularInertia[i] = static_cast<float>(glm::dot(angularInertiaWorld, glm::dvec3(m_contactNormal)));

			linearInertia[i] = m_particles[i].lock()->GetInverseMass();

			totalInertia += linearInertia[i] + angularInertia[i];
		}
	}

	if (totalInertia == 0.f)
	{
		return;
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
			linearChange[i] = m_contactNormal * linearDisplacement[i];

			m_particles[i].lock()->SetPosition(m_particles[i].lock()->GetPosition() + linearChange[i]);

			glm::dmat3 inverseInertiaTensor = m_particles[i].lock()->GetInverseInertiaTensorWorld();

			glm::dvec3 impulsiveTorque = glm::cross(m_relativeContactPoint[i], m_contactNormal);

			if (std::abs(angularInertia[i]) <= 0.0000001f)
			{
				continue;
			}
			double temp = angularDisplacement[i] / angularInertia[i];
			angularChange[i] = inverseInertiaTensor * impulsiveTorque *  temp;

			m_particles[i].lock()->Rotate(angularChange[i]);
		}
	}
}

void Contact::MakeOrthonormalBasis()
{
	if (glm::length(m_contactNormal) == 0.f)
	{
		return;
	}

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
	m_toWorld = glm::mat3(m_contactNormal, contactTangent[1], contactTangent[0]);
}

CollisionData::CollisionData(int totalContacts)
{
	m_remainingContacts = totalContacts;
}

glm::vec3 Primitive::GetPosition() const
{ 
	return m_offset * glm::dvec4(m_body->GetPosition(), 1); 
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
	m_body.reset();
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

	///Colliders occupy the same position
	if (length <= 0.0001f)
	{
		return false;
	}

	glm::vec3 normal = distance / length;

	Contact* contact = new Contact();
	contact->m_contactNormal = normal;
	contact->m_contactPoint = aPos + distance / 2.f;
	contact->SetPenetration(radSum - length);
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
	contact->SetPenetration(-sphereDist);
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
	glm::vec3 spherePos = sphere.GetPosition();
	///Both non-rotating bodies so only need subtraction
	glm::vec3 relativeSpherePos = spherePos - boxPos;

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
	contact->m_contactNormal = glm::normalize(worldClosestPoint - spherePos);
	contact->SetPenetration(sphereRadius - std::sqrt(distanceSquared));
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

	//Contact* contact = new Contact();
	//unsigned int index = 0;
	bool hasCollided = false;

	glm::vec3 planeNormal = plane.GetNormal();
	float planeOffset = plane.GetOffset();
	float greatestVertOffset = 0.f;
	std::vector<glm::vec3> furthestPoints;

	///Check each vertex
	for (unsigned int i = 0; i < 8; i++)
	{
		glm::vec3 vertexPos = box.GetPosition() + signs[i] * box.GetHalfSize();

		float vertexOffset = glm::dot(vertexPos, planeNormal);

		if (vertexOffset > planeOffset)
		{
			continue;
		}

		///Disregard if smaller penetration
		if (greatestVertOffset - vertexOffset < -0.0001f)
		{
			continue;
		}

		///If new greatest penetration, clear current furthest points
		if (std::abs(greatestVertOffset - vertexOffset) > 0.0001f)
		{
			furthestPoints.clear();
			greatestVertOffset = vertexOffset;
		}

		furthestPoints.push_back(vertexPos);

		hasCollided = true;
	}

	if (!hasCollided)
	{
		return false;
	}

	glm::vec3 avgPoint = glm::vec3();

	for (glm::vec3 point : furthestPoints)
	{
		avgPoint += point;
	}

	avgPoint /= furthestPoints.size();

	Contact* contact = new Contact();
	contact->m_contactPoint = planeNormal * (greatestVertOffset - planeOffset) / 2.f + avgPoint;
	contact->m_contactNormal = planeNormal;
	contact->SetPenetration(planeOffset - greatestVertOffset);
	contact->SetBodyData(box.GetBody(), std::weak_ptr<Particle>());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

	return true;
}

bool CollisionDetector::OBBSphere(const BoundingSphere& sphere, const OBB& box, CollisionData* data)
{
	glm::vec3 boxHalfSize = box.GetHalfSize();
	float sphereRadius = sphere.GetRadius();
	glm::vec3 spherePos = sphere.GetPosition();
	glm::vec3 relativeSpherePos = box.GetBody()->GetPointInLocalSpace(spherePos);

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

	glm::vec3 worldClosestPoint = box.GetBody()->GetPointInLocalSpace(closestPoint);

	Contact* contact = new Contact();
	contact->m_contactNormal = glm::normalize(worldClosestPoint - spherePos);
	contact->SetPenetration(sphereRadius - std::sqrt(distanceSquared));
	contact->m_contactPoint = worldClosestPoint;
	contact->SetBodyData(box.GetBody(), sphere.GetBody());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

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
		contact[index]->SetPenetration(planeOffset - vertexOffset);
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

	for (unsigned int i = 0; i < 4; i++)
	{
		if (i >= index)
		{
			break;
		}
		//contact[i]->m_contactCount = index;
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

bool CollisionDetector::OBBOBB(const OBB& a, const OBB& b, CollisionData* data)
{
	///Projected radii for a and b
	float aProjRad, bProjRad;
	///Rotation matrix expressing b in a's frame
	glm::dmat3 rotMat, absRotMat;

	glm::vec3 aHalfSize = a.GetHalfSize();
	glm::vec3 bHalfSize = b.GetHalfSize();

	glm::vec3 translation = b.GetPosition() - a.GetPosition();

	glm::dmat3 aOrientationMatrix = glm::mat3_cast(a.GetBody()->GetOrientation());
	glm::dmat3 bOrientationMatrix = glm::mat3_cast(b.GetBody()->GetOrientation());
	///Change trans vector to a's frame
	translation = glm::vec3(glm::dot(glm::dvec3(translation), aOrientationMatrix[0]), glm::dot(glm::dvec3(translation), aOrientationMatrix[1]), glm::dot(glm::dvec3(translation), aOrientationMatrix[2]));

	float overlap;
	float bestOverlap = FLT_MAX;
	unsigned int bestCase;

	///Setup rotation matrices and test a's major axes for seperation
	for (unsigned int i = 0; i < 3; i++)
	{
		///Setup rotation matrices, done here to avoid expensive calculations in the event of early exit
		for (unsigned int j = 0; j < 3; j++)
		{
			rotMat[i][j] = glm::dot(aOrientationMatrix[i], bOrientationMatrix[j]);
			///Epsilon deals with slight arithmetic error when two edges are parallel giving a near null cross product
			absRotMat[i][j] = std::abs(rotMat[i][j]);
		}

		aProjRad = aHalfSize[i];
		bProjRad = glm::dot(glm::dvec3(bHalfSize), absRotMat[i]);

		overlap = aProjRad + bProjRad - std::abs(translation[i]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = i;
		}
	}

	///Test b's major axes for seperation
	for (unsigned int i = 0; i < 3; i++)
	{
		aProjRad = glm::dot(glm::dvec3(aHalfSize), absRotMat[i]);
		bProjRad = bHalfSize[i];

		overlap = aProjRad + bProjRad - std::abs(glm::dot(glm::dvec3(translation), glm::transpose(rotMat)[i]));

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 3 + i;
		}
	}

	///Next 9 tests eliminate false positives which would only occur ~6% of the time

	glm::dvec3 axis;
	///Test a0 x b0 axis
	axis = glm::cross(aOrientationMatrix[0], bOrientationMatrix[0]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[1] * absRotMat[2][0] + aHalfSize[2] * absRotMat[1][0];
		bProjRad = bHalfSize[1] * absRotMat[0][2] + bHalfSize[2] * absRotMat[0][1];

		overlap = aProjRad + bProjRad - std::abs(translation[2] * rotMat[1][0] - translation[1] * rotMat[2][0]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 6;
		}
	}

	///Test a0 x b1 axis
	axis = glm::cross(aOrientationMatrix[0], bOrientationMatrix[1]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[1] * absRotMat[2][1] + aHalfSize[2] * absRotMat[1][1];
		bProjRad = bHalfSize[0] * absRotMat[0][2] + bHalfSize[2] * absRotMat[0][0];

		overlap = aProjRad + bProjRad - std::abs(translation[2] * rotMat[1][1] - translation[1] * rotMat[2][1]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 7;
		}
	}

	///Test a0 x b2 axis
	axis = glm::cross(aOrientationMatrix[0], bOrientationMatrix[2]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[1] * absRotMat[2][2] + aHalfSize[2] * absRotMat[1][2];
		bProjRad = bHalfSize[0] * absRotMat[0][1] + bHalfSize[1] * absRotMat[0][0];

		overlap = aProjRad + bProjRad - std::abs(translation[2] * rotMat[1][2] - translation[1] * rotMat[2][2]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 8;
		}
	}

	axis = glm::cross(aOrientationMatrix[1], bOrientationMatrix[0]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		///Test a1 x b0 axis
		aProjRad = aHalfSize[0] * absRotMat[2][0] + aHalfSize[2] * absRotMat[0][0];
		bProjRad = bHalfSize[1] * absRotMat[1][2] + bHalfSize[2] * absRotMat[1][1];

		overlap = aProjRad + bProjRad - std::abs(translation[0] * rotMat[2][0] - translation[2] * rotMat[0][0]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 9;
		}
	}

	///Test a1 x b1 axis
	axis = glm::cross(aOrientationMatrix[1], bOrientationMatrix[1]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[0] * absRotMat[2][1] + aHalfSize[2] * absRotMat[0][1];
		bProjRad = bHalfSize[0] * absRotMat[1][2] + bHalfSize[2] * absRotMat[1][0];

		overlap = aProjRad + bProjRad - std::abs(translation[0] * rotMat[2][1] - translation[2] * rotMat[0][1]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 10;
		}
	}

	axis = glm::cross(aOrientationMatrix[1], bOrientationMatrix[2]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		///Test a1 x b2 axis
		aProjRad = aHalfSize[0] * absRotMat[2][2] + aHalfSize[2] * absRotMat[0][2];
		bProjRad = bHalfSize[0] * absRotMat[1][1] + bHalfSize[1] * absRotMat[1][0];

		overlap = aProjRad + bProjRad - std::abs(translation[0] * rotMat[2][2] - translation[2] * rotMat[0][2]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 11;
		}
	}

	///Test a2 x b0 axis
	axis = glm::cross(aOrientationMatrix[2], bOrientationMatrix[0]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[0] * absRotMat[1][0] + aHalfSize[1] * absRotMat[0][0];
		bProjRad = bHalfSize[1] * absRotMat[2][2] + bHalfSize[2] * absRotMat[2][1];

		overlap = aProjRad + bProjRad - std::abs(translation[1] * rotMat[0][0] - translation[0] * rotMat[1][0]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 12;
		}
	}

	///Test a2 x b1 axis
	axis = glm::cross(aOrientationMatrix[2], bOrientationMatrix[1]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[0] * absRotMat[1][1] + aHalfSize[1] * absRotMat[0][1];
		bProjRad = bHalfSize[0] * absRotMat[2][2] + bHalfSize[2] * absRotMat[2][0];

		overlap = aProjRad + bProjRad - std::abs(translation[1] * rotMat[0][1] - translation[0] * rotMat[1][1]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 13;
		}
	}

	///Test a2 x b2 axis
	axis = glm::cross(aOrientationMatrix[2], bOrientationMatrix[2]);
	if (glm::dot(axis, axis) > 0.001f)
	{
		aProjRad = aHalfSize[0] * absRotMat[1][2] + aHalfSize[1] * absRotMat[0][2];
		bProjRad = bHalfSize[0] * absRotMat[2][1] + bHalfSize[1] * absRotMat[2][0];

		overlap = aProjRad + bProjRad - std::abs(translation[1] * rotMat[0][2] - translation[0] * rotMat[1][2]);

		if (overlap < 0.f)
		{
			return false;
		}

		if (overlap < bestOverlap)
		{
			bestOverlap = overlap;
			bestCase = 14;
		}
	}

	Contact* contact = new Contact();

	///Face-vertex collision
	if (bestCase < 6)
	{
		if (bestCase < 3)
		{
			axis = aOrientationMatrix[bestCase];
		}
		else
		{
			axis = bOrientationMatrix[bestCase - 3];
		}

		axis = glm::normalize(axis);

		if (glm::dot(axis, glm::dvec3(translation)) > 0.f)
		{
			axis *= -1.f;
		}

		///Collision against face of a
		if (bestCase < 3)
		{
			glm::vec3 vertex = bHalfSize;
			Contact* extraContacts[3] = { nullptr };
			float temp = glm::dot(bOrientationMatrix[0], axis);
			if (temp < -0.0001f)
			{
				vertex.x = -vertex.x;
			}
			else if (temp < 0.0001f)
			{
				extraContacts[0] = new Contact();
			}
			temp = glm::dot(bOrientationMatrix[1], axis);
			if (temp < -0.0001f)
			{
				vertex.y = -vertex.y;
			}
			else if (temp < 0.0001f)
			{
				extraContacts[1] = new Contact();
			}
			temp = glm::dot(bOrientationMatrix[2], axis);
			if (temp < -0.0001f)
			{
				vertex.z = -vertex.z;
			}
			else if (temp < 0.0001f)
			{
				extraContacts[2] = new Contact();
			}
			vertex = -a.GetBody()->GetPointInLocalSpace(vertex);

			contact->m_contactNormal = axis;
			contact->SetPenetration(bestOverlap);
			contact->m_contactPoint = vertex;
			contact->SetBodyData(a.GetBody(), b.GetBody());

			data->m_contacts.push_back(contact);
			data->m_remainingContacts--;

			if (extraContacts[0] != nullptr)
			{
				extraContacts[0]->m_contactNormal = axis;
				extraContacts[0]->SetPenetration(bestOverlap);
				extraContacts[0]->m_contactPoint = glm::vec3(-vertex.x, vertex.y, vertex.z);
				extraContacts[0]->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(extraContacts[0]);
				data->m_remainingContacts--;
				if (extraContacts[1] != nullptr)
				{
					Contact* secretContact = new Contact();

					secretContact->m_contactNormal = axis;
					secretContact->SetPenetration(bestOverlap);
					secretContact->m_contactPoint = glm::vec3(-vertex.x, -vertex.y, vertex.z);
					secretContact->SetBodyData(a.GetBody(), b.GetBody());

					data->m_contacts.push_back(secretContact);
					data->m_remainingContacts--;
				}
				else if (extraContacts[2] != nullptr)
				{
					Contact* secretContact = new Contact();

					secretContact->m_contactNormal = axis;
					secretContact->SetPenetration(bestOverlap);
					secretContact->m_contactPoint = glm::vec3(-vertex.x, vertex.y, -vertex.z);
					secretContact->SetBodyData(a.GetBody(), b.GetBody());

					data->m_contacts.push_back(secretContact);
					data->m_remainingContacts--;
				}
			}
			if (extraContacts[1] != nullptr)
			{
				extraContacts[1]->m_contactNormal = axis;
				extraContacts[1]->SetPenetration(bestOverlap);
				extraContacts[1]->m_contactPoint = glm::vec3(vertex.x, -vertex.y, vertex.z);
				extraContacts[1]->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(extraContacts[1]);
				data->m_remainingContacts--;
				if (extraContacts[2] != nullptr)
				{
					Contact* secretContact = new Contact();

					secretContact->m_contactNormal = axis;
					secretContact->SetPenetration(bestOverlap);
					secretContact->m_contactPoint = glm::vec3(vertex.x, -vertex.y, -vertex.z);
					secretContact->SetBodyData(a.GetBody(), b.GetBody());

					data->m_contacts.push_back(secretContact);
					data->m_remainingContacts--;
				}
			}
			if (extraContacts[2] != nullptr)
			{
				extraContacts[2]->m_contactNormal = axis;
				extraContacts[2]->SetPenetration(bestOverlap);
				extraContacts[2]->m_contactPoint = glm::vec3(vertex.x, vertex.y, -vertex.z);
				extraContacts[2]->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(extraContacts[2]);
				data->m_remainingContacts--;
			}

			return true;
		}

		///Collision against face of b
		glm::vec3 vertex = aHalfSize;
		Contact* extraContacts[3] = { nullptr };
		float temp = glm::dot(aOrientationMatrix[0], axis);
		if (temp < -0.0001f)
		{
			vertex.x = -vertex.x;
		}
		else if (temp < 0.0001f)
		{
			extraContacts[0] = new Contact();
		}
		temp = glm::dot(aOrientationMatrix[1], axis);
		if (temp < -0.0001f)
		{
			vertex.y = -vertex.y;
		}
		else if (temp < 0.0001f)
		{
			extraContacts[1] = new Contact();
		}
		temp = glm::dot(aOrientationMatrix[2], axis);
		if (temp < -0.0001f)
		{
			vertex.z = -vertex.z;
		}
		else if (temp < 0.0001f)
		{
			extraContacts[2] = new Contact();
		}
		vertex = b.GetBody()->GetPointInLocalSpace(vertex);

		contact->m_contactNormal = axis;
		contact->SetPenetration(bestOverlap);
		contact->m_contactPoint = vertex;
		contact->SetBodyData(b.GetBody(), a.GetBody());

		data->m_contacts.push_back(contact);
		data->m_remainingContacts--;

		if (extraContacts[0] != nullptr)
		{
			extraContacts[0]->m_contactNormal = axis;
			extraContacts[0]->SetPenetration(bestOverlap);
			extraContacts[0]->m_contactPoint = glm::vec3(-vertex.x, vertex.y, vertex.z);
			extraContacts[0]->SetBodyData(a.GetBody(), b.GetBody());

			data->m_contacts.push_back(extraContacts[0]);
			data->m_remainingContacts--;
			if (extraContacts[1] != nullptr)
			{
				Contact* secretContact = new Contact();

				secretContact->m_contactNormal = axis;
				secretContact->SetPenetration(bestOverlap);
				secretContact->m_contactPoint = glm::vec3(-vertex.x, -vertex.y, vertex.z);
				secretContact->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(secretContact);
				data->m_remainingContacts--;
			}
			else if (extraContacts[2] != nullptr)
			{
				Contact* secretContact = new Contact();

				secretContact->m_contactNormal = axis;
				secretContact->SetPenetration(bestOverlap);
				secretContact->m_contactPoint = glm::vec3(-vertex.x, vertex.y, -vertex.z);
				secretContact->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(secretContact);
				data->m_remainingContacts--;
			}
		}
		if (extraContacts[1] != nullptr)
		{
			extraContacts[1]->m_contactNormal = axis;
			extraContacts[1]->SetPenetration(bestOverlap);
			extraContacts[1]->m_contactPoint = glm::vec3(vertex.x, -vertex.y, vertex.z);
			extraContacts[1]->SetBodyData(a.GetBody(), b.GetBody());

			data->m_contacts.push_back(extraContacts[1]);
			data->m_remainingContacts--;
			if (extraContacts[2] != nullptr)
			{
				Contact* secretContact = new Contact();

				secretContact->m_contactNormal = axis;
				secretContact->SetPenetration(bestOverlap);
				secretContact->m_contactPoint = glm::vec3(vertex.x, -vertex.y, -vertex.z);
				secretContact->SetBodyData(a.GetBody(), b.GetBody());

				data->m_contacts.push_back(secretContact);
				data->m_remainingContacts--;
			}
		}
		if (extraContacts[2] != nullptr)
		{
			extraContacts[2]->m_contactNormal = axis;
			extraContacts[2]->SetPenetration(bestOverlap);
			extraContacts[2]->m_contactPoint = glm::vec3(vertex.x, vertex.y, -vertex.z);
			extraContacts[2]->SetBodyData(a.GetBody(), b.GetBody());

			data->m_contacts.push_back(extraContacts[2]);
			data->m_remainingContacts--;
		}

		return true;
	}

	glm::vec3 edgeAPoint = aHalfSize;
	glm::vec3 edgeBPoint = bHalfSize;

	unsigned int aAxisIndex = std::floor((bestCase - 6) / 3);
	unsigned int bAxisIndex = bestCase % 3;

	glm::dvec3 axisA = aOrientationMatrix[aAxisIndex];
	glm::dvec3 axisB = bOrientationMatrix[bAxisIndex];

	axis = glm::cross(axisA, axisB);

	for (unsigned int i = 0; i < 3; i++)
	{
		if (i == aAxisIndex)
		{
			edgeAPoint[i] = 0.f;
		}
		else if (glm::dot(aOrientationMatrix[i], axis) > 0.f)
		{
			edgeAPoint[i] = -edgeAPoint[i];
		}

		if (i == bAxisIndex)
		{
			edgeBPoint[i] = 0.f;
		}
		else if (glm::dot(bOrientationMatrix[i], axis) > 0.f)
		{
			edgeBPoint[i] = -edgeBPoint[i];
		}
	}


	///Move to world
	edgeAPoint = a.GetBody()->GetPointInLocalSpace(edgeAPoint);
	edgeBPoint = b.GetBody()->GetPointInLocalSpace(edgeBPoint);
	
	glm::dvec3 displacement = edgeAPoint - edgeBPoint;

	float aDotDisplacement = glm::dot(axisA, displacement);
	float bDotDisplacement = glm::dot(axisB, displacement);

	float squareMagnitudeA = glm::dot(axisA, axisA);
	float squareMagnitudeB = glm::dot(axisB, axisB);
	float dotProduct = glm::dot(axisB, axisA);
	float temp = squareMagnitudeA * squareMagnitudeB - dotProduct * dotProduct;
	double aTemp = (dotProduct * bDotDisplacement - squareMagnitudeB * aDotDisplacement) / temp;
	double bTemp = (squareMagnitudeA * bDotDisplacement - dotProduct * aDotDisplacement) / temp;

	glm::vec3 nearestPointA = glm::dvec3(edgeAPoint) + axisA * aTemp;
	glm::vec3 nearestPointB = glm::dvec3(edgeBPoint) + axisB * bTemp;

	contact->SetPenetration(bestOverlap);
	contact->m_contactNormal = axis;
	contact->m_contactPoint = (nearestPointA + nearestPointB) * 0.5f;
	contact->SetBodyData(b.GetBody(), a.GetBody());

	data->m_contacts.push_back(contact);
	data->m_remainingContacts--;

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

	for (auto i = collisionArray.begin(); i != collisionArray.end(); i++)
	{
		(*i)->PrepareCollision();
	}

	ResolveInterpenetrations(collisionArray);

	ResolveVelocities(collisionArray);
}

void CollisionResolver::ResolveInterpenetrations(std::vector<Contact*> collisionArray) const
{
	for (unsigned int i = 0; i < m_iterations; i++)
	{
		///Find worst contact
		Contact* worstContact = nullptr;
		float worstPenetration = 0.f;

		glm::vec3 linearChange[2] = { glm::vec3() };
		glm::vec3 angularChange[2] = { glm::vec3() };
		glm::vec3 deltaPosition;
		for (auto it = collisionArray.begin(); it != collisionArray.end(); it++)
		{
			if ((*it)->GetPenetration() > worstPenetration)
			{
				worstContact = *it;
				worstPenetration = (*it)->GetPenetration();
			}
		}

		if (worstContact == nullptr)
		{
			break;
		}
		worstContact->ResolveInterpenetration(linearChange, angularChange);

		///Update penetrations
		for (auto it = collisionArray.begin(); it != collisionArray.end(); it++)
		{
			///Check presence of body in contact
			for (unsigned int b = 0; b < 2; b++) if (!(*it)->m_particles[b].expired())
			{
				///Check if body was involved in the worst penetration
				for (unsigned int d = 0; d < 2; d++)
				{
					if ((*it)->m_particles[b].lock() == worstContact->m_particles[d].lock())
					{
						deltaPosition = linearChange[d] + glm::cross(angularChange[d], (*it)->GetRelativeContactPoint(b));
						(*it)->SetPenetration((*it)->GetPenetration() + glm::dot(deltaPosition, (*it)->m_contactNormal) * (b == 0 ? -1.f : 1.f));
					}
				}
			}
		}
	}
}

void CollisionResolver::ResolveVelocities(std::vector<Contact*> collisionArray) const
{
	for (unsigned int i = 0; i < m_iterations; i++)
	{
		///Find worst contact
		Contact* worstContact = nullptr;
		float worstClosingSpeed = 0.f;

		glm::vec3 linearChange[2] = { glm::vec3() };
		glm::vec3 angularChange[2] = { glm::vec3() };
		glm::vec3 deltaVelocity;
		for (auto it = collisionArray.begin(); it != collisionArray.end(); it++)
		{
			if ((*it)->GetClosingVelocity().x < worstClosingSpeed)
			{
				worstContact = *it;
				worstClosingSpeed = (*it)->GetClosingVelocity().x;
			}
		}

		if (worstContact == nullptr)
		{
			break;
		}
		worstContact->ResolveVelocity(linearChange, angularChange);

		///Update closing velocities
		for (auto it = collisionArray.begin(); it != collisionArray.end(); it++)
		{
			///Check presence of body in contact
			for (unsigned int b = 0; b < 2; b++) if (!(*it)->m_particles[b].expired())
			{
				///Check if body was involved in the worst velocity
				for (unsigned int d = 0; d < 2; d++)
				{
					if ((*it)->m_particles[b].lock() == worstContact->m_particles[d].lock())
					{
						deltaVelocity = linearChange[d] + glm::cross(angularChange[d], (*it)->GetRelativeContactPoint(b));
						(*it)->SetClosingVelocity((*it)->GetClosingVelocity() + glm::transpose((*it)->GetToWorld()) * deltaVelocity * (b == 0 ? 1.f : -1.f));
						(*it)->CalculateDesiredVelocityChange();
					}
				}
			}
		}
	}
}

CollisionResolver::CollisionResolver(unsigned int iterations)
{
	m_iterations = iterations;
}
