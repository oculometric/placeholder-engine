#include <physics.h>
#include <glm/glm.hpp>
#include <glm/gtx/quaternion.hpp>
using namespace PEngine;

void Rigidbody::calculateDerivedData()
{
	///Check this is correct later

	///Calculate transform matrix
	glm::mat3 rotMat = glm::toMat3(m_orientation);
	m_transformMatrix = rotMat;
	m_transformMatrix[0][3] = m_position.x;
	m_transformMatrix[1][3] = m_position.y;
	m_transformMatrix[2][3] = m_position.z;

	///Calculate global inertia tensor
	m_worldInverseInertiaTensor = glm::inverse(rotMat) * m_inverseInertiaTensor * rotMat;
}