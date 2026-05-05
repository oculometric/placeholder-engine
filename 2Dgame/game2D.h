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

class GameWorld
{
public:

	void OnClientConnect(int id)
	{

	}
};

class Game2D : public Application
{
public:

	static Game2D* m_game;

	static Game2D* GetGame()
	{
		return m_game;
	}


	ClientServer Networking;	

	std::shared_ptr<Scene> m_scene;
	std::vector<std::shared_ptr<Entity>> m_entities;
	std::vector<std::shared_ptr<Player>> m_players;

	void AssignOwner(std::shared_ptr<Player> player, int id)
	{
		player->ID = id;
	}



	std::shared_ptr<Entity> CreatePlayer(int clientID)
	{


		auto tempEntity = m_scene->AddEntity();
		std::shared_ptr<Player> player = std::make_shared<Player>();
		player->ID = clientID;
		player->m_root = tempEntity;
		m_entities.push_back(tempEntity);
		m_players.push_back(player);

		auto mesh_component = tempEntity->AddComponent<MeshRendererComponent>();
		auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
		auto cube_material = std::make_shared<Material>(psx_shader, true, false, true, true);
		auto cube_mesh = Mesh::LoadOBJ("res://models/cube.obj");
		auto asha_texture = Texture::LoadImage("res://textures/dino.png");
		cube_material->GetUniforms()->SetTexture(1, asha_texture);
		asha_texture->SetFiltering(false);
		mesh_component->SetMaterial(cube_material);
		mesh_component->SetMesh(cube_mesh);




		
		tempEntity->GetComponent<Transform>()->SetPosition({ 2 * clientID, 2 * clientID, 0 });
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

};