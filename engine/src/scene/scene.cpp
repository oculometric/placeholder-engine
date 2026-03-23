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
	{
		auto mesh = entity->GetComponent<MeshRendererComponent>();
		if (mesh)
			mesh->Draw(commandBuffer, frameIndex);
		auto sprite = entity->GetComponent<SpriteRendererComponent>();
		if (sprite)
			sprite->Draw(commandBuffer, frameIndex);
		auto simpleText = entity->GetComponent<SimpleTextComponent>();
		if (simpleText)
			simpleText->Draw(commandBuffer, frameIndex);

		auto text = entity->GetComponent<TextComponent>();
		if (text)
			text->Draw(commandBuffer, frameIndex);

		auto image = entity->GetComponent<ImageComponent>();
		if (image)
			image->Draw(commandBuffer, frameIndex);

	}
}

Entity* PEngine::Scene::AddEntity()
{
	Entity* entity = new Entity();
	entity->Init();
	m_rootEntities.push_back(entity);
	return entity;
}

Entity* PEngine::Scene::AddEntity(Entity* parent)
{
	Entity* entity = new Entity();
	entity->Init();
	if (parent != nullptr)
	{
		parent->GetComponent<Hierarchy>()->AddChild(entity);
	}
	else
	{
		m_rootEntities.push_back(entity);
	}


	return entity;
}
