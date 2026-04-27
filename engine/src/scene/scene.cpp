#include <scene.h>
#include <graphics.h>
#include <renderable_components.h>
#include <ui_element.h>
#include <entity.h>

using namespace PEngine;

Scene::~Scene()
{
	m_rootEntities.clear();
}

void PEngine::Scene::Update(float deltaTime)
{
	for (std::shared_ptr<Entity> rootEntity : m_rootEntities)
	{
		rootEntity->Update(deltaTime); //deltaTime?

		auto h = rootEntity->GetComponent<Hierarchy>();
		if (!h)
			continue;

		std::vector<std::shared_ptr<Entity>> children = rootEntity->GetComponent<Hierarchy>()->GetChildren();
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
	{
		entity->Draw(commandBuffer, frameIndex);

		ChildDraw(entity, commandBuffer, frameIndex);
	}
}

void Scene::ChildDraw(std::shared_ptr<Entity> parent, GPUHandle commandBuffer, uint32_t frameIndex) const
{
	for (std::shared_ptr<Entity> child : parent->GetComponent<Hierarchy>()->GetChildren())
	{
		ChildDraw(child, commandBuffer, frameIndex);
		child->Draw(commandBuffer, frameIndex);
	}
}

std::shared_ptr<Entity> PEngine::Scene::AddEntity()
{
	std::shared_ptr<Entity> entity = std::make_shared<Entity>();
	entity->Init();
	m_rootEntities.push_back(entity);
	entity->GetComponent<Hierarchy>()->SetScene(shared_from_this());
	return entity;
}

std::shared_ptr<Entity> PEngine::Scene::AddEntity(std::shared_ptr<Entity> parent)
{
	std::shared_ptr<Entity> entity = std::make_shared<Entity>();
	entity->Init();
	entity->GetComponent<Hierarchy>()->SetScene(shared_from_this());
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
