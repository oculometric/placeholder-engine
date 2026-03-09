#include "scene.h"
#include "scene.h"
#include <scene.h>

#include <graphics.h>
#include <renderable_components.h>

using namespace PEngine;




void PEngine::Scene::Update()
{
	for (std::shared_ptr<Entity> rootEntity : m_rootEntities)
	{
		rootEntity->Update(); //deltaTime?
		std::vector<std::shared_ptr<Entity>> children = rootEntity->GetComponent<Hierarchy>()->GetChildren();
		for (auto child : children)
		{
			child->Update();
		}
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
