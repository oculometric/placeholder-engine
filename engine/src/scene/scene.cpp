#include "scene.h"
#include <graphics.h>
#include <renderable_components.h>
#include <ui_element.h>

using namespace PEngine;




Scene::~Scene()
{
	for (auto entity : m_rootEntities)
		delete entity;
}

void PEngine::Scene::Update(float deltaTime)
{
	for (Entity* rootEntity : m_rootEntities)
	{
		rootEntity->Update(deltaTime); //deltaTime?

		auto h = rootEntity->GetComponent<Hierarchy>();
		if (!h)
			continue;

		std::vector<Entity*> children = rootEntity->GetComponent<Hierarchy>()->GetChildren();
		for (auto child : children)
		{
			child->Update(deltaTime);
		}
	}
}

void Scene::Draw(GPUHandle commandBuffer, uint32_t frameIndex) const
{
	// find the first camera in the scene. TODO: 'm_activeCamera' variable in the scene so we can switch cameras?
	for (const auto& entity : m_rootEntities)
	{
		auto camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		camera->Bind(commandBuffer, frameIndex);
		break;
	}

	for (const auto& entity : m_rootEntities)
		entity->Draw(commandBuffer, frameIndex);
}

Entity* PEngine::Scene::AddEntity()
{
	Entity* entity = new Entity();
	entity->Init();
	m_rootEntities.push_back(entity);
	entity->GetComponent<Hierarchy>()->SetScene(this);
	return entity;
}

Entity* PEngine::Scene::AddEntity(Entity* parent)
{
	Entity* entity = new Entity();
	entity->Init();
	entity->GetComponent<Hierarchy>()->SetScene(this);
	if (parent != nullptr)
	{
		entity->GetComponent<Hierarchy>()->SetParent(parent);
	}
	else
	{
		m_rootEntities.push_back(entity);
		
	}
	

	return entity;
}

Transform* Scene::GetSceneCameraTransform() const
{
	for (const auto& entity : m_rootEntities)
	{
		auto camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		return entity->GetComponent<Transform>();
	}

	LOG_WARNING("No camera found in scene! Returning nullptr from GetSceneCameraTransform");
	return nullptr;
}
