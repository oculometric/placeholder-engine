#include "scene.h"

using namespace PEngine;

const glm::vec3 Transform::kXNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::kZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 Transform::kYNormal = glm::vec3(0.0f, 0.0f, 1.0f);

SceneNode::SceneNode(SceneNode* parent)
{
	this->parent = parent;
	transform = new Transform(this);
}





Transform::Transform(SceneNode* owner)
{
	this->owner = owner;
}

void Transform::Translate(glm::vec3 translator)
{
	position += translator;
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

	//worldmatrix = parentmatrix * localmatrix 




	
}