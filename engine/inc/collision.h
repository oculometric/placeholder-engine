#pragma once

#include <common.h>
#include <vector>


#define EPSILON 0.001
namespace PEngine
{
class Particle;
class Contact
{
public:
	std::weak_ptr<Particle> m_particles[2];

	float m_restitution = 0.5f;

	glm::vec3 m_contactNormal = glm::vec3(0.f, 0.f, 1.f);

	glm::vec3 m_contactPoint = glm::vec3();

	/// <summary>
	/// Limit to prevent overrotation, adjust as necessary
	/// </summary>
	const float k_angularLimit = 0.2f;

	void SetBodyData(std::weak_ptr<Particle> a, std::weak_ptr<Particle> b);

	float GetPenetration() const;
	void SetPenetration(float penetration);

	glm::vec3 GetClosingVelocity();
	void SetClosingVelocity(glm::vec3 closingVelocity);

	glm::vec3 GetRelativeContactPoint(unsigned int i);
	glm::mat3 GetToWorld();

	void CalculateDesiredVelocityChange();

	void PrepareCollision();

	void ResolveInterpenetration(glm::vec3 linearChange[2], glm::vec3 angularChange[2]);
	void ResolveVelocity(glm::vec3 linearChange[2], glm::vec3 angularChange[2]);
protected:
	float m_penetration = 0.f;

	glm::mat3 m_toWorld = glm::mat3(1.f);

	glm::vec3 m_closingVelocity;

	float m_desiredVelocityChange;

	glm::vec3 m_relativeContactPoint[2] = { glm::vec3() };
private:

	void PrepareVelocity();
	void MakeOrthonormalBasis();
};

class CollisionData
{
public:
	std::vector<Contact*> m_contacts;

	int m_remainingContacts;

	CollisionData(int totalContacts);
};

class Primitive
{
public:
	virtual glm::vec3 GetPosition() const;
	std::shared_ptr<Particle> GetBody() const { return m_body; }

	Primitive();

	Primitive(std::shared_ptr<Particle> body, glm::dmat4 offset);

	~Primitive();

protected:
	std::shared_ptr<Particle> m_body;
	glm::dmat4 m_offset;
};

class BoundingSphere : public Primitive
{
public:
	float GetRadius() const;

	BoundingSphere(std::shared_ptr<Particle> body, glm::dmat4 offset, float radius);

private:
	float m_radius;
};

class AABB : public Primitive
{
public:
	glm::vec3 GetHalfSize() const;
	glm::vec3 GetPosition() const override;

	AABB(std::shared_ptr<Particle> body, glm::vec3 offset, glm::vec3 halfSize);
private:
	glm::vec3 m_offset;
	glm::vec3 m_halfSize;

	///Unneeded if AABB is reserved for non-rotating objects
	/*glm::vec3 m_startCentre;
	glm::vec3 m_startHalfSize;

	void Update(glm::dmat4 transformation)
	{
		glm::dmat3 rotation = transformation;
		glm::vec3 translation = transformation[3];

		for (unsigned int i = 0; i < 3; i++)
		{
			m_centre[i] = translation[i];
			m_halfSize[i] = 0.0f;
			for (unsigned int j = 0; j < 3; j++)
			{
				m_centre[i] += rotation[i][j] * m_startCentre[j];
				m_halfSize[i] += std::abs(rotation[i][j]) * m_startHalfSize[j];
			}
		}
	}*/
};

class OBB : public Primitive
{
public:
	glm::vec3 GetHalfSize() const { return m_halfSize; }

	OBB(std::shared_ptr<Particle> body, glm::dmat4 offset, glm::vec3 halfSize) : Primitive(body, offset)
	{
		m_halfSize = halfSize;
	}
private:
	glm::vec3 m_halfSize;
};

class Plane : public Primitive
{
public:
	glm::vec3 GetNormal() const;
	float GetOffset() const;
	Plane(std::shared_ptr<Particle> body, float offset, glm::vec3 normal);

private:
	glm::vec3 m_normal;
	float m_offset;
};

class CollisionDetector
{
public:
	bool SphereSphere(const BoundingSphere& a, const BoundingSphere& b, CollisionData* data);
	bool SphereHalfSpace(const BoundingSphere& sphere, const Plane& plane, CollisionData* data);
	bool AABBSphere(const BoundingSphere& sphere, const AABB& box, CollisionData* data);
	bool AABBHalfSpace(const AABB& box, const Plane& plane, CollisionData* data);
	bool OBBSphere(const BoundingSphere& sphere, const OBB& box, CollisionData* data);
	bool OBBHalfSpace(const OBB& box, const Plane& plane, CollisionData* data);
	bool TestAABBAABB(const AABB& a, const AABB& b);
	bool OBBOBB(const OBB& a, const OBB& b, CollisionData* data);

	CollisionDetector() = default;
	~CollisionDetector() = default;

private:

};

class CollisionResolver
{
public:
	void SetIterations(unsigned int iterations);

	void ResolveCollisions(std::vector<Contact*> collisionArray, unsigned int numCollisions, float deltaTime) const;

	CollisionResolver(unsigned int iterations);

protected:
	void ResolveInterpenetrations(std::vector<Contact*> collisionArray) const;
	void ResolveVelocities(std::vector<Contact*> collisionArray) const;
	unsigned int m_iterations;
};

}