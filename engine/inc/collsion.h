#pragma once

#include <glm/glm.hpp>


#define EPSILON 0.001
namespace PEngine
{

struct BoundingSphere
{
	glm::vec3 m_centre;
	float m_radius;
};

bool TestSphereSphere(BoundingSphere& a, BoundingSphere& b)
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

bool TestAABBAABB(AABB& a, AABB& b)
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

struct OBB
{
	glm::vec3 m_centre;
	glm::vec3 m_halfSize;
	glm::dmat3 m_orientationMatrix;
};

bool TestOBBOBB(OBB& a, OBB& b)
{
	///Projected radii for a and b
	float aProjRad, bProjRad;
	///Rotation matrix expressing b in a's frame
	glm::dmat3 rotMat, absRotMat; 

	glm::vec3 translation = b.m_centre - a.m_centre;
	///Change trans vector to a's frame
	translation = glm::vec3(glm::dot(translation, a.m_orientationMatrix[0]), 
		glm::dot(translation, a.m_orientationMatrix[1]), 
		glm::dot(translation, a.m_orientationMatrix[2]));

	///Setup rotation matrices and test a's major axes for seperation
	for (unsigned int i = 0; i < 3; i++)
	{
		///Setup rotation matrices, done here to avoid expensive calculations in the event of early exit
		for (unsigned int j = 0; j < 3; j++)
		{
			rotMat[i][j] = glm::dot(a.m_orientationMatrix[i], b.m_orientationMatrix[j]);
			///Epsilon deals with slight arithmetic error when two edges are parallel giving a near null cross product
			absRotMat[i][j] = abs(rotMat[i][j]) + EPSILON;
		}

		aProjRad = a.m_halfSize[i];
		bProjRad = b.m_halfSize[0] * absRotMat[i][0] + b.m_halfSize[1] * absRotMat[i][1] + b.m_halfSize[2] * absRotMat[i][2];

		if (abs(t[i]) > aProjRad + bProjRad)
		{
			return false;
		}
	}

	///Test b's major axes for seperation
	for (unsigned int i = 0; i < 3; i++)
	{
		aProjRad = a.m_halfSize[0] * absRotMat[i][0] + a.m_halfSize[1] * absRotMat[i][1] + a.m_halfSize[2] * absRotMat[i][2];
		bProjRad = b.m_halfSize[i];

		if (abs(t[0] * rotMat[0][i] + t[1] * rotMat[1][i] + t[1] * rotMat[1][i]) > aProjRad + bProjRad)
		{
			return false;
		}
	}

	///Since no seperating axis found, intersection is predicted. THIS WILL CURRENTLY PRODUCE FALSE POSITIVES SOMETIMES UNLESS OTHER 9 CHECKS ARE ADDED
	return true;
}

}