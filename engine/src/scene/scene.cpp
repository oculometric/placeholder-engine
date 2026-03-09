#include "scene.h"
#include "scene.h"
#include <scene.h>

#include <graphics.h>
#include <renderable_components.h>

using namespace PEngine;


const glm::vec3 Transform::k_XNormal = glm::vec3(1.0f, 0.0f, 0.0f);
const glm::vec3 Transform::k_ZNormal = glm::vec3(0.0f, 1.0f, 0.0f);
const glm::vec3 Transform::k_YNormal = glm::vec3(0.0f, 0.0f, 1.0f);


void Transform::Translate(glm::vec3 translator)
{
	m_position += translator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetPosition(glm::vec3 translator)
{
	m_position = translator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::Rotate(glm::vec3 rotator)
{
	m_rotation += rotator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetOrientation(glm::vec3 rotator)
{
	m_rotation = rotator;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::ChangeScale(glm::vec3 scalar)
{
	m_scale += scalar;
	RebuildLocalTransformMatrix();
}

void PEngine::Transform::SetScale(glm::vec3 scalar)
{
	m_scale = scalar;
	RebuildLocalTransformMatrix();
}

void Transform::RebuildLocalTransformMatrix()
{
	glm::mat4 translationMatrix = glm::translate(glm::mat4(1.0f), m_position);
	glm::mat4 pitchMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.x), k_ZNormal);
	glm::mat4 yawMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.y), k_YNormal);
	glm::mat4 rollMatrix = glm::rotate(glm::mat4(1.0f), glm::radians(m_rotation.z), k_XNormal);
	glm::mat4 scaleMatrix = glm::scale(glm::mat4(1.0f), m_scale);

	glm::mat4 rotationMatrix = rollMatrix * yawMatrix * pitchMatrix;
	m_localTransformMatrix = translationMatrix * rotationMatrix * scaleMatrix;
	// FIXME: commenting this out for now. not sure how the entity parent system is meant to work. for now worldTransformMatrix will just be a copy of local transform (so it will be correct for root objects at least)
	//worldTransformMatrix = entity->getParent()->GetTransform()->GetWorldTransformMatrix() * localTransformMatrix;
	RebuildWorldTransformMatrix();
}

void PEngine::Transform::RebuildWorldTransformMatrix()
{
	Hierarchy* hierarchy = entity->GetComponent<Hierarchy>();
	if (!hierarchy)
	{
		m_worldTransformMatrix = m_localTransformMatrix;
		return;
	}
	Entity* parent = hierarchy->GetParent();
	if (parent != nullptr)
		m_worldTransformMatrix = parent->GetComponent<Transform>()->GetWorldTransformMatrix() * m_localTransformMatrix;
	else
		m_worldTransformMatrix = m_localTransformMatrix;
}

Hierarchy::Hierarchy(Entity* parent)
{
	this->m_parent = parent;
}

void Hierarchy::ChangeParent(Entity* parent)
{
	this->m_parent = parent;
}

void PEngine::Scene::Update(float deltaTime)
{
	for (std::shared_ptr<Entity> rootEntity : m_rootEntities)
	{
		rootEntity->Update(); //deltaTime?
	}
}

void Scene::Draw(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	// find the first camera in the scene. TODO: 'm_activeCamera' variable in the scene so we can switch cameras?
	for (const auto& entity : m_rootEntities)
	{
		CameraComponent* camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		camera->Bind(commandBuffer, frameIndex);
		break;
	}

	for (const auto& entity : m_rootEntities)
	{
		MeshRendererComponent* mesh = entity->GetComponent<MeshRendererComponent>();
		if (mesh)
			mesh->Draw(commandBuffer, frameIndex);
		SpriteRendererComponent* sprite = entity->GetComponent<SpriteRendererComponent>();
		if (sprite)
			sprite->Draw(commandBuffer, frameIndex);
	}
}
