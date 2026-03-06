#include "scene.h"

using namespace PEngine;


const glm::vec3 Transform::kXNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::kZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 Transform::kYNormal = glm::vec3(0.0f, 0.0f, 1.0f);


Transform::Transform(Entity* owner)
{
	Entity = owner;
}

void Transform::Translate(glm::vec3 translator)
{
	position += translator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetPosition(glm::vec3 translator)
{
	position = translator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::Rotate(glm::vec3 rotator)
{
	orientation += rotator;
	if (orientation.x >= 360.0f) orientation.x -= 360;
	if (orientation.y >= 360.0f) orientation.y -= 360;
	if (orientation.z >= 360.0f) orientation.z -= 360;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetOrientation(glm::vec3 rotator)
{
	orientation = rotator;
	if (orientation.x >= 360.0f) orientation.x -= 360;
	if (orientation.y >= 360.0f) orientation.y -= 360;
	if (orientation.z >= 360.0f) orientation.z -= 360;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::ChangeScale(glm::vec3 scalar)
{
	scale += scalar;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetScale(glm::vec3 scalar)
{
	scale = scalar;
	RebuildLocalTransformMatrix();
}

void Transform::RebuildLocalTransformMatrix()
{
	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), position);
	glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), rotation.x, kZNormal);
	glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), rotation.y, kYNormal);
	glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), rotation.z, kXNormal);
	glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
	worldTransformMatrix = owner->getParent()->GetTransform()->GetWorldTransformMatrix() * localTransformMatrix;
}

Hierarchy::Hierarchy(Entity* parent)
{
	this.parent = parent;
}

void Hierarchy::ChangeParent(Entity* parent)
{
	this.parent = parent;
}




