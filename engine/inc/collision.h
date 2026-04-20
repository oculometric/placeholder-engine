#pragma once

#include <glm/glm.hpp>
#include <physics.h>


//#define EPSILON 0.001
namespace PEngine
{

class Contact
{
public:
	Particle* m_particles[2];

	float m_restitution;

	float m_penetration;

	glm::vec3 m_contactNormal;

	glm::vec3 m_contactPoint;

	/// <summary>
	/// Limit to prevent overrotation, adjust as necessary
	/// </summary>
	const float k_angularLimit = 0.2f;

	void SetBodyData(Particle* a, Particle* b)
	{
		m_particles[0] = a;
		m_particles[1] = b;
	}

	float GetPenetration() const { return m_penetration; }

	float CalculateSeperatingVelocity() const;

	void ResolveCollision(float deltaTime);
protected:
	glm::mat3 m_toWorld;

	glm::vec3 m_relativeContactPoint[2];
private:

	void ResolveVelocity(float deltaTime);
	void ResolveInterpenetration(float deltaTime);
	void MakeOrthonormalBasis();
};

struct CollisionData
{
	Contact* m_contacts;

	int m_remainingContacts;

	CollisionData(int totalContacts)
	{
		m_remainingContacts = totalContacts;
	}
};

class Primitive
{
public:
	glm::vec3 GetPosition() const { return m_offset * glm::dvec4(m_body->GetPosition(), 0); }
	Particle* GetBody() const { return m_body; }

	Primitive() 
	{
		m_body = nullptr;
		m_offset = glm::dmat4();
	}
	Primitive(Particle* body, glm::dmat4 offset)
	{
		m_body = body;
		m_offset = offset;
	}
	~Primitive()
	{
		m_body = nullptr;
	}
protected:
	Particle* m_body;
	glm::dmat4 m_offset;
};

class BoundingSphere : public Primitive
{
public:
	float GetRadius() const { return m_radius; }

	BoundingSphere(Particle* body, glm::dmat4 offset, float radius) : Primitive(body, offset)
	{
		m_radius = radius;
	}
private:
	float m_radius;
};

class Plane : public Primitive
{
public:
	glm::vec3 GetNormal() const { return m_normal; }
	float GetOffset() const { return m_offset; }
	Plane(Particle* body, float offset, glm::vec3 normal)
	{
		m_body = body;
		m_offset = offset;
		m_normal = normal;
	}
private:
	glm::vec3 m_normal;
	float m_offset;
};

class CollisionDetector
{
public:
	bool SphereSphere(const BoundingSphere& a, const BoundingSphere& b, CollisionData* data);
	bool SphereHalfSpace(const BoundingSphere& sphere, const Plane& plane, CollisionData* data);

	CollisionDetector() {}
	~CollisionDetector() {}

private:

};

class CollisionResolver
{
public:
	void SetIterations(unsigned int iterations) { m_iterations = iterations; }

	void ResolveCollisions(Contact* collisionArray, unsigned int numCollisions, float deltaTime) const;

	CollisionResolver(unsigned int iterations)
	{
		m_iterations = iterations;
	}
protected:
	unsigned int m_iterations;
};

//struct AABB
//{
//	glm::vec3 m_centre;
//	glm::vec3 m_halfSize;
//
//	glm::vec3 m_startCentre;
//	glm::vec3 m_startHalfSize;
//
//	void Update(glm::dmat4 transformation)
//	{
//		glm::dmat3 rotation = transformation;
//		glm::vec3 translation = transformation[3];
//
//		for (unsigned int i = 0; i < 3; i++)
//		{
//			m_centre[i] = translation[i];
//			m_halfSize[i] = 0.0f;
//			for (unsigned int j = 0; j < 3; j++)
//			{
//				m_centre[i] += rotation[i][j] * m_startCentre[j];
//				m_halfSize[i] += std::abs(rotation[i][j]) * m_startHalfSize[j];
//			}
//		}
//	}
//};
//
//bool TestAABBAABB(AABB& a, AABB& b)
//{
//	if (std::abs(a.m_centre.x - b.m_centre.x) > (a.m_halfSize.x + b.m_halfSize.x)) 
//	{
//		return false;
//	}
//
//	if (std::abs(a.m_centre.y - b.m_centre.y) > (a.m_halfSize.y + b.m_halfSize.y))
//	{
//		return false;
//	}
//
//	if (std::abs(a.m_centre.z - b.m_centre.z) > (a.m_halfSize.z + b.m_halfSize.z))
//	{
//		return false;
//	}
//
//	return true;
//}
//
//struct OBB
//{
//	glm::vec3 m_centre;
//	glm::vec3 m_halfSize;
//	glm::dmat3 m_orientationMatrix;
//};
//
//bool TestOBBOBB(OBB& a, OBB& b)
//{
//	///Projected radii for a and b
//	float aProjRad, bProjRad;
//	///Rotation matrix expressing b in a's frame
//	glm::dmat3 rotMat, absRotMat; 
//
//	glm::vec3 translation = b.m_centre - a.m_centre;
//	///Change trans vector to a's frame
//	translation = glm::vec3(glm::dot(glm::dvec3(translation), a.m_orientationMatrix[0]), 
//		glm::dot(glm::dvec3(translation), a.m_orientationMatrix[1]),
//		glm::dot(glm::dvec3(translation), a.m_orientationMatrix[2]));
//
//	///Setup rotation matrices and test a's major axes for seperation
//	for (unsigned int i = 0; i < 3; i++)
//	{
//		///Setup rotation matrices, done here to avoid expensive calculations in the event of early exit
//		for (unsigned int j = 0; j < 3; j++)
//		{
//			rotMat[i][j] = glm::dot(a.m_orientationMatrix[i], b.m_orientationMatrix[j]);
//			///Epsilon deals with slight arithmetic error when two edges are parallel giving a near null cross product
//			absRotMat[i][j] = std::abs(rotMat[i][j]) + EPSILON;
//		}
//
//		aProjRad = a.m_halfSize[i];
//		bProjRad = b.m_halfSize[0] * absRotMat[i][0] + b.m_halfSize[1] * absRotMat[i][1] + b.m_halfSize[2] * absRotMat[i][2];
//
//		if (std::abs(translation[i]) > aProjRad + bProjRad)
//		{
//			return false;
//		}
//	}
//
//	///Test b's major axes for seperation
//	for (unsigned int i = 0; i < 3; i++)
//	{
//		aProjRad = a.m_halfSize[0] * absRotMat[i][0] + a.m_halfSize[1] * absRotMat[i][1] + a.m_halfSize[2] * absRotMat[i][2];
//		bProjRad = b.m_halfSize[i];
//
//		if (std::abs(translation[0] * rotMat[0][i] + translation[1] * rotMat[1][i] + translation[1] * rotMat[1][i]) > aProjRad + bProjRad)
//		{
//			return false;
//		}
//	}
//
//	///Next 9 tests eliminate false positives which would only occur ~6% of the time
//
//	///Test a0 x b0 axis
//	aProjRad = a.m_halfSize[1] * absRotMat[2][0] + a.m_halfSize[2] * absRotMat[1][0];
//	bProjRad = b.m_halfSize[1] * absRotMat[0][2] + b.m_halfSize[2] * absRotMat[0][1];
//	if (std::abs(translation[2] * rotMat[1][0] - translation[1] * rotMat[2][0]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a0 x b1 axis
//	aProjRad = a.m_halfSize[1] * absRotMat[2][1] + a.m_halfSize[2] * absRotMat[1][1];
//	bProjRad = b.m_halfSize[0] * absRotMat[0][2] + b.m_halfSize[2] * absRotMat[0][0];
//	if (std::abs(translation[2] * rotMat[1][1] - translation[1] * rotMat[2][1]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a0 x b2 axis
//	aProjRad = a.m_halfSize[1] * absRotMat[2][2] + a.m_halfSize[2] * absRotMat[1][2];
//	bProjRad = b.m_halfSize[0] * absRotMat[0][1] + b.m_halfSize[1] * absRotMat[0][0];
//	if (std::abs(translation[2] * rotMat[1][2] - translation[1] * rotMat[2][2]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a1 x b0 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[2][0] + a.m_halfSize[2] * absRotMat[0][0];
//	bProjRad = b.m_halfSize[1] * absRotMat[1][2] + b.m_halfSize[2] * absRotMat[1][1];
//	if (std::abs(translation[0] * rotMat[2][0] - translation[2] * rotMat[0][0]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a1 x b1 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[2][1] + a.m_halfSize[2] * absRotMat[0][1];
//	bProjRad = b.m_halfSize[0] * absRotMat[1][2] + b.m_halfSize[2] * absRotMat[1][0];
//	if (std::abs(translation[0] * rotMat[2][1] - translation[2] * rotMat[0][1]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a1 x b2 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[2][2] + a.m_halfSize[2] * absRotMat[0][2];
//	bProjRad = b.m_halfSize[0] * absRotMat[1][1] + b.m_halfSize[1] * absRotMat[1][0];
//	if (std::abs(translation[0] * rotMat[2][2] - translation[2] * rotMat[0][2]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a2 x b0 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[1][0] + a.m_halfSize[1] * absRotMat[0][0];
//	bProjRad = b.m_halfSize[1] * absRotMat[2][2] + b.m_halfSize[2] * absRotMat[2][1];
//	if (std::abs(translation[1] * rotMat[0][0] - translation[0] * rotMat[1][0]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a2 x b1 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[1][1] + a.m_halfSize[1] * absRotMat[0][1];
//	bProjRad = b.m_halfSize[0] * absRotMat[2][2] + b.m_halfSize[2] * absRotMat[2][0];
//	if (std::abs(translation[1] * rotMat[0][1] - translation[0] * rotMat[1][1]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Test a2 x b2 axis
//	aProjRad = a.m_halfSize[0] * absRotMat[1][2] + a.m_halfSize[1] * absRotMat[0][2];
//	bProjRad = b.m_halfSize[0] * absRotMat[2][1] + b.m_halfSize[1] * absRotMat[2][0];
//	if (std::abs(translation[1] * rotMat[0][2] - translation[0] * rotMat[1][2]) > aProjRad + bProjRad)
//	{
//		return false;
//	}
//
//	///Since no seperating axis found, intersection is predicted
//	return true;
//}
//
//}