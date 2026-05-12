#include <scene.h>
#include <graphics.h>
#include <renderable_components.h>
#include <ui_element.h>
#include <entity.h>
#include <engine.h>
#include <audio.h>
#include <filesystem.h>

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

std::shared_ptr<Scene> Scene::GetCurrentScene()
{
	return Engine::GetInstance()->m_currentScene;
}

void Scene::SetCurrentScene(const std::shared_ptr<Scene>& scene)
{
	RenderServer::WaitIdle();
	AudioServer::ResetAudioQueue();
	Engine::GetInstance()->m_currentScene = scene;
}

std::shared_ptr<Entity> Scene::GetEntityInCurrentScene(const std::string& objectName)
{
	std::weak_ptr<Entity> foundEntity;

	if (GetCurrentScene() == nullptr)
	{
		LOG_ERROR("No current scene to get entity from!");
		return nullptr;
	}

	for (auto& entity : GetCurrentScene()->m_rootEntities)
	{

		if (entity->GetEntityName() == objectName)
		{
			foundEntity = entity;
		}
		else
		{
			foundEntity = GetEntityInChildren(objectName, entity->GetComponent<Hierarchy>());
		}

		//if the pointer is valid, then an entity has been found
		if (foundEntity.lock())
		{
			break;
		}
	}

	if (!foundEntity.lock())
	{
		LOG_ERROR("No entity with the name: " + objectName + " was found in the current scene!");
		return nullptr;
	}

	return foundEntity.lock();
}

std::weak_ptr<Entity> Scene::GetEntityInChildren(const std::string& objectName, Hierarchy* parent)
{
		std::weak_ptr<Entity> foundChild;
	if (parent)
	{
		for (std::shared_ptr<Entity> child : parent->GetChildren())
		{
			if (child->GetEntityName() == objectName)
			{
				foundChild = child;
				break;
			}

			foundChild = GetEntityInChildren(objectName, child->GetComponent<Hierarchy>());
		}

	}

	return foundChild;
}


std::shared_ptr<Scene> Scene::LoadSceneFromJson(const std::string& json_path)
{
	std::shared_ptr<Scene> loadedScene = std::make_shared<Scene>();

	std::vector<uint8_t> jsonFile = Filesystem::Load(json_path);

	if (jsonFile.empty())
	{
		LOG_ERROR("The Scene Json File is empty!");
		return nullptr;
	}

	nlohmann::json data = nlohmann::json::parse(jsonFile);

	if (data["scene"]["objects"].empty())
	{
		LOG_WARNING("The Scene Json File contains no objects!");
		return nullptr;
	}

	int objectsSize = static_cast<int>(data["scene"]["objects"].size());

	for (int i = 0; i < objectsSize; ++i)
	{
		std::string objectName = data["scene"]["objects"][i]["object name"].get<std::string>();

		if (objectName.empty())
		{
			LOG_WARNING("An object in the scene json file has an empty name! It is sad :(");
			objectName = "Unnamed Object " + std::to_string(i);
		}

		glm::vec3 objectPosition =
		{
			data["scene"]["objects"][i]["position"][0].get<float>(),
			data["scene"]["objects"][i]["position"][1].get<float>(),
			data["scene"]["objects"][i]["position"][2].get<float>()
		};

		glm::vec3 objectRotation =
		{
			data["scene"]["objects"][i]["rotation"][0].get<float>(),
			data["scene"]["objects"][i]["rotation"][1].get<float>(),
			data["scene"]["objects"][i]["rotation"][2].get<float>()
		};

		glm::vec3 objectScale =
		{
			data["scene"]["objects"][i]["scale"][0].get<float>(),
			data["scene"]["objects"][i]["scale"][1].get<float>(),
			data["scene"]["objects"][i]["scale"][2].get<float>()
		};

		std::shared_ptr<Entity> object = loadedScene->AddEntity();
		object->SetEntityName(objectName);
		object->GetComponent<Transform>()->SetLocalPosition(objectPosition);
		object->GetComponent<Transform>()->SetLocalOrientationEuler(objectRotation);
		object->GetComponent<Transform>()->SetLocalScale(objectScale);

		if (data["scene"]["objects"][i]["components"]["mesh renderer component"].get<bool>() == true)
		{
			auto mesh_component = object->AddComponent<MeshRendererComponent>();
			std::string texturePath = data["scene"]["objects"][i]["texture"].get<std::string>();

			if (texturePath.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a texture path! Using fallback texture.");
				texturePath = "res://textures/MissingTexture.png";
			}

			bool textureFilter = data["scene"]["objects"][i]["texture filtering"].get<bool>();

			std::string meshPath = data["scene"]["objects"][i]["mesh"].get<std::string>();

			if (meshPath.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a mesh path! Using fallback mesh.");
				meshPath = "res://models/MissingMesh.obj";

			}
			std::string pixelShader = data["scene"]["objects"][i]["pixel shader"].get<std::string>();

			if (pixelShader.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a pixel shader path! Using fallback shader.");
				pixelShader = "res://shaders/psx";
			}

			bool backFaceCulling = data["scene"]["objects"][i]["backface culling"].get<bool>();
			bool drawWireFrame = data["scene"]["objects"][i]["draw wireframe"].get<bool>();
			bool depthWriteEnable = data["scene"]["objects"][i]["depth write enable"].get<bool>();
			bool depthTestEnable = data["scene"]["objects"][i]["depth test enable"].get<bool>();
			auto psx_shader = std::make_shared<Shader>(pixelShader, sizeof(glm::vec3), 1);
			auto obj_material = std::make_shared<Material>(psx_shader, backFaceCulling, drawWireFrame, depthWriteEnable, depthTestEnable);
			auto obj_mesh = Mesh::LoadOBJ(meshPath);
			auto obj_texture = Texture::LoadImage(texturePath);


			obj_texture->SetFiltering(textureFilter);

			obj_material->GetUniforms()->SetTexture(1, obj_texture);

			mesh_component->SetMaterial(obj_material);
			mesh_component->SetMesh(obj_mesh);
		}

		if (data["scene"]["objects"][i]["components"]["camera component"].get<bool>() == true)
		{
			object->AddComponent<CameraComponent>();
			object->GetComponent<CameraComponent>()->m_fov = data["scene"]["objects"][i]["fov"].get<float>();
			object->GetComponent<CameraComponent>()->m_nearClip = data["scene"]["objects"][i]["near clip"].get<float>();
			object->GetComponent<CameraComponent>()->m_farClip = data["scene"]["objects"][i]["far clip"].get<float>();

		}

		if (data["scene"]["objects"][i]["components"]["audio component"].get<bool>() == true)
		{
			auto audio_component = object->AddComponent<AudioComponent>();
			std::string audioPath = data["scene"]["objects"][i]["audio wav"].get<std::string>();

			if (audioPath.empty())
			{
				LOG_WARNING("Audio Component on object '" + objectName + "' is missing an audio path! Using fallback audio.");
				audioPath = "res://audio/MissingAudio.wav";
			}

			auto soundMap = AudioServer::GetSoundMap();

			if (auto it = soundMap.find(audioPath); it != soundMap.end()) // multi-lined if statement :fire:
			{
			    audio_component->SetAudioClip(AudioServer::GetDefaultEngineSound(it->second));
			}
			else
			{
			    audio_component->SetAudioClip(audioPath);
			}

			audio_component->PlayOnAwake(data["scene"]["objects"][i]["play on awake"].get<bool>());
			audio_component->Spatial(data["scene"]["objects"][i]["spatial audio"].get<bool>());
			audio_component->SetMaxSpatialDistance(data["scene"]["objects"][i]["max spatial audio distance"].get<float>());
			audio_component->Loop(data["scene"]["objects"][i]["loop"].get<bool>());
			audio_component->SetPitchMultipler(data["scene"]["objects"][i]["pitch multiplier"].get<float>());
			audio_component->SetVolumeMultipler(data["scene"]["objects"][i]["volume multiplier"].get<float>());

		}

	}

	return loadedScene;
}