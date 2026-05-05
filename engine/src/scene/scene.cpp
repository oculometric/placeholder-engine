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
		rootEntity->Update(deltaTime);
	}
}

void Scene::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	for (const auto& entity : m_allEntities)
	{
		auto camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		camera->Bind(commandBuffer, frameIndex);
		break;
	}

	if (m_skyboxTexture)
	{
		if (!m_skyboxMaterial)
			m_skyboxMaterial = std::make_shared<Material>(RenderServer::GetSkyboxShader(), false, false, false, false);
		m_skyboxMaterial->GetUniforms()->SetTexture(1, m_skyboxTexture);
		m_skyboxMaterial->Bind(commandBuffer, frameIndex);
		RenderServer::GetSkyboxCube()->Draw(commandBuffer, frameIndex);
	}
		
	for (const auto& entity : m_rootEntities)
	{
		entity->Draw(commandBuffer, frameIndex);
	}
}

std::shared_ptr<Entity> PEngine::Scene::AddEntity()
{
	std::shared_ptr<Entity> entity = std::make_shared<Entity>();
	entity->Init();
	m_rootEntities.push_back(entity);
	m_allEntities.push_back(entity);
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
	m_allEntities.push_back(entity);

	return entity;
}


void PEngine::Scene::DeleteEntity(std::shared_ptr<Entity> entity)
{
	if (entity)
	{
		for (auto child : entity->GetComponent<Hierarchy>()->GetChildren())
		{
			DeleteEntity(child);
		}

		if (!entity->GetComponent<Hierarchy>()->GetParent())
		{
			m_rootEntities.erase(std::remove(m_rootEntities.begin(), m_rootEntities.end(), entity), m_rootEntities.end());
		}

		m_allEntities.erase(std::remove(m_allEntities.begin(), m_allEntities.end(), entity), m_allEntities.end());
	}
}

Transform* Scene::GetSceneCameraTransform() const
{
	for (const auto& entity : m_allEntities)
	{
		auto camera = entity->GetComponent<CameraComponent>();
		if (!camera)
			continue;
		return entity->GetComponent<Transform>();
	}

	LOG_WARNING("No camera found in scene! Returning nullptr from GetSceneCameraTransform");
	return nullptr;
}
