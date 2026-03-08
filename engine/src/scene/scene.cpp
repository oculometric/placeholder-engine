#include <scene.h>

#include <graphics.h>
#include <renderable_components.h>

using namespace PEngine;


const glm::vec3 Transform::kXNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::kZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 Transform::kYNormal = glm::vec3(0.0f, 0.0f, 1.0f);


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
	rotation += rotator;
	if (rotation.x >= 360.0f) rotation.x -= 360;
	if (rotation.y >= 360.0f) rotation.y -= 360;
	if (rotation.z >= 360.0f) rotation.z -= 360;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetOrientation(glm::vec3 rotator)
{
	rotation = rotator;
	if (rotation.x >= 360.0f) rotation.x -= 360;
	if (rotation.y >= 360.0f) rotation.y -= 360;
	if (rotation.z >= 360.0f) rotation.z -= 360;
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
	glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.x), kZNormal);
	glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.y), kYNormal);
	glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(rotation.z), kXNormal);
	glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
	// FIXME: commenting this out for now. not sure how the entity parent system is meant to work. for now worldTransformMatrix will just be a copy of local transform (so it will be correct for root objects at least)
	//worldTransformMatrix = entity->getParent()->GetTransform()->GetWorldTransformMatrix() * localTransformMatrix;
	worldTransformMatrix = localTransformMatrix;
}

Hierarchy::Hierarchy(Entity* parent)
{
	this->parent = parent;
}

void Hierarchy::ChangeParent(Entity* parent)
{
	this->parent = parent;
}

void Scene::Draw(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	// find the first camera in the scene. TODO: 'm_activeCamera' variable in the scene so we can switch cameras?
	for (const auto& entity : rootEntities)
	{
		CameraComponent* camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		camera->Bind(commandBuffer, frameIndex);
		break;
	}

	for (const auto& entity : rootEntities)
	{
		MeshRendererComponent* mesh = entity->GetComponent<MeshRendererComponent>();
		if (mesh)
			mesh->Draw(commandBuffer, frameIndex);
		SpriteRendererComponent* sprite = entity->GetComponent<SpriteRendererComponent>();
		if (sprite)
			sprite->Draw(commandBuffer, frameIndex);
	}
}
