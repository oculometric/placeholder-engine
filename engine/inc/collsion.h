#pragma once

#include <glm/glm.hpp>
namespace PEngine
{

struct BoundingSphere
{
	glm::vec3 m_centre;
	float m_radius;
};

bool TestSphereSphere(BoundingSphere a, BoundingSphere b)
{
	glm::vec3 distance = a.m_centre - b.m_centre;
	float distSquared = glm::dot(distance, distance);
	float radSum = a.m_radius + b.m_radius;
	return distSquared <= radSum * radSum;
}

struct AABB
{
	glm::vec3 m_centre;
	glm::vec3 m_halfSize;

	glm::vec3 m_startCentre;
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
				m_halfSize[i] += abs(rotation[i][j]) * m_startHalfSize[j];
			}
		}
	}
};

bool TestAABBAABB(AABB a, AABB b)
{
	if (abs(a.m_centre.x - b.m_centre.x) > (a.m_halfSize.x + b.m_halfSize.x)) 
	{
		return false;
	}

	if (abs(a.m_centre.y - b.m_centre.y) > (a.m_halfSize.y + b.m_halfSize.y))
	{
		return false;
	}

	if (abs(a.m_centre.z - b.m_centre.z) > (a.m_halfSize.z + b.m_halfSize.z))
	{
		return false;
	}

	return true;
}

}