#pragma once
#include <PEngine.h>
#include "server_client.h"
#include <imgui/imgui.h>

using namespace PEngine;

class ClientServer;


struct Player
{
	int ID;
	std::shared_ptr<Entity> m_root;
};

class Game2D : public Application
{
public:

	ClientServer Networking;
	
	static Game2D* GetGame()
	{
		return m_game;
	}

	void UpdateBall(float x, float y)
	{
		m_ball->GetComponent<Transform>()->SetLocalPosition({ x,y,0 });
	}


	std::shared_ptr<Scene> m_scene;
	std::vector<std::shared_ptr<Entity>> m_entities;
	std::unordered_map<uint32_t, std::shared_ptr<Player>> m_playerMap;

	std::shared_ptr<Entity> CreatePlayer(int clientID)
	{


		auto tempEntity = m_scene->AddEntity();
		std::shared_ptr<Player> player = std::make_shared<Player>();
		player->ID = clientID;
		player->m_root = tempEntity;
		m_entities.push_back(tempEntity);
		m_playerMap[clientID] = player;

		ID = clientID;

		auto mesh_component = tempEntity->AddComponent<MeshRendererComponent>();
		auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
		auto cube_material = std::make_shared<Material>(psx_shader, true, false, true, true);
		auto cube_mesh = Mesh::LoadOBJ("res://models/cube.obj");
		auto asha_texture = Texture::LoadImage("res://textures/dino.png");
		cube_material->GetUniforms()->SetTexture(1, asha_texture);
		asha_texture->SetFiltering(false);
		mesh_component->SetMaterial(cube_material);
		mesh_component->SetMesh(cube_mesh);

		auto rb = tempEntity->AddComponent<ParticleComponent>();

		tempEntity->GetComponent<ParticleComponent>()->SetAcceleration({ 0,-11,0});

		auto Entitycol = tempEntity->AddComponent<ColliderComponent>();

		Entitycol->SetSphereCollider(rb, glm::dmat4(1), 0.8f, m_floor->GetComponent<CollisionHandlerComponent>());
	//	Enttycol->SetAABBCollider(rb, glm::vec3(0, 0, 0), glm::vec3(1.0f, 1.0f, 0.8f), m_floor->GetComponent<CollisionHandlerComponent>());

		tempEntity->GetComponent<Transform>()->SetLocalPosition({ 2 * clientID, 2 * clientID, 0 });
		tempEntity->GetComponent<Transform>()->SetLocalScale({ 1,1,0.001 });
		//Creation code for object for example txture and shape

		return tempEntity;
	}
	Game2D()
	{
		m_game = this;

	}

	~Game2D() override
	{
		m_game = nullptr;
	};

	void Awake() override;

	void Update() override;

	void FixedUpdate() override;

	void OnQuit() override;

	void UpdatePlayerPosition(uint32_t playerID, float x, float y, glm::vec3 vel)
	{

		auto it = m_playerMap.find(playerID);
		if (it != m_playerMap.end() && it->second && it->second->m_root)
		{
			it->second->m_root->GetComponent<Transform>()->SetLocalPosition({ x, y, 0 });
			it->second->m_root->GetComponent<ParticleComponent>()->SetVelocity(vel);
		}
	}

	void UpdatePlayerVel()
	{

	}

	void SetPlayerEntity(std::shared_ptr<Entity> player)
	{
		m_player = player;
		for (auto p : m_entities)
		{
			if (p != m_player)
			{
				p->GetComponent<ParticleComponent>()->Disable();
			}
		}
	}

	std::shared_ptr<Entity> GetPlayer()
	{
		return m_player;
	}

	int GetID()
	{
		return ID;
	}

private:
	std::shared_ptr<Entity> m_player;
	static Game2D* m_game;
	float timeSinceUpdate = 0.0f;
	float timeSinceBallUpdate = 0.0f;
	std::shared_ptr<Entity> m_floor;
	std::shared_ptr<Entity> m_ball;
	int ID = 0;
};