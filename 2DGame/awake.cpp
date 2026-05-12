#include "game2D.h"

void Game2D::Awake()
{
	Filesystem::ImportDatabase("2DGame.pack");

	m_scene = std::make_shared<Scene>();

	m_floor = m_scene->AddEntity();
	auto colHandler = m_floor->AddComponent<CollisionHandlerComponent>();
	auto wa = m_floor->AddComponent<ColliderComponent>();
	wa->SetPlaneCollider(-0.8f, glm::vec3(0,1,0), colHandler.get());

	//Camera set up
	auto camera = m_scene->AddEntity()->AddComponent<CameraComponent>();
	camera->GetEntity()->GetComponent<Transform>()->SetLocalPosition({ 0, 4, 25 });
	camera->GetEntity()->GetComponent<Transform>()->SetLocalOrientationEuler({ 0, 0, 0 });

	//Map texture set up
	auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
	auto cube_material = std::make_shared<Material>(psx_shader, true, false, true, true);
	auto cube_mesh = std::make_shared<Mesh>(std::vector<Mesh::Vertex>{
                        { { -1, -1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 0, 0 } },
                        { {  1, -1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 1, 0 } },
                        { { -1,  1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 0, 1 } },
                        { {  1,  1, 0, 1 }, { 1, 1, 1, 0 }, {}, {}, { 1, 1 } }
        }, std::vector<uint16_t>{ 1, 3, 0, 3, 2, 0 });
	
	auto asha_texture = Texture::LoadImage("res://textures/red-brick-wall.jpg");
	cube_material->GetUniforms()->SetTexture(1, asha_texture);
	asha_texture->SetFiltering(false);

	auto floor = m_scene->AddEntity();
	floor->GetComponent<Transform>()->SetLocalPosition({ 0,-2,0 });
	floor->GetComponent<Transform>()->SetLocalScale	({ 10,1,0.001 });
	auto mesh_component = floor->AddComponent<SpriteRendererComponent>();
	mesh_component->SetTexture(asha_texture);
	// mesh_component->SetMaterial(cube_material);
	// mesh_component->SetMesh(cube_mesh);
	//auto floorCollider = floor->AddComponent<ColliderComponent>();
	//auto floorParticle = floor->AddComponent<ParticleComponent>();
	//floorCollider->SetAABBCollider(floorParticle, glm::vec3(), glm::vec3(20, 1, 1), colHandler.get());

	auto Wall = m_scene->AddEntity();
	Wall->GetComponent<Transform>()->SetLocalPosition({ -10,4,0 });
	Wall->GetComponent<Transform>()->SetLocalScale({ 10,1,0.001 });
	Wall->GetComponent<Transform>()->SetLocalOrientationEuler({0,0,90});
	mesh_component = Wall->AddComponent<SpriteRendererComponent>();
	mesh_component->SetTexture(asha_texture);
	// mesh_component->SetMaterial(cube_material);
	// mesh_component->SetMesh(cube_mesh);

	auto wall1col = Wall->AddComponent<ColliderComponent>();
	wall1col->SetPlaneCollider(-9.0f, glm::vec3(-1, 0, 0), colHandler.get());

	auto Wall2 = m_scene->AddEntity();
	Wall2->GetComponent<Transform>()->SetLocalPosition({ 10,4,0 });
	Wall2->GetComponent<Transform>()->SetLocalScale({ 10,1,0.001 });
	Wall2->GetComponent<Transform>()->SetLocalOrientationEuler({ 0,0,90 });
	mesh_component = Wall2->AddComponent<SpriteRendererComponent>();
	mesh_component->SetTexture(asha_texture);
	// mesh_component->SetMaterial(cube_material);
	// mesh_component->SetMesh(cube_mesh);

	auto wall2col = Wall2->AddComponent<ColliderComponent>();
	wall2col->SetPlaneCollider(-9.0f, glm::vec3(1, 0, 0), colHandler.get());

	auto ceiling = m_scene->AddEntity();
	ceiling->GetComponent<Transform>()->SetLocalPosition({ 0,10,0 });
	ceiling->GetComponent<Transform>()->SetLocalScale({ 10, 1,0.001 });
	ceiling->GetComponent<Transform>()->SetLocalOrientationEuler({ 0,0,0 });
	mesh_component = ceiling->AddComponent<SpriteRendererComponent>();
	mesh_component->SetTexture(asha_texture);
	// mesh_component->SetMaterial(cube_material);
	// mesh_component->SetMesh(cube_mesh);

	auto ceilingcol = ceiling->AddComponent<ColliderComponent>();
	ceilingcol->SetPlaneCollider(-9.0f, glm::vec3(0, -1, 0), colHandler.get());


	m_ball = m_scene->AddEntity();
	m_ball->GetComponent<Transform>()->SetLocalPosition({ 0,5,0 });
	m_ball->GetComponent<Transform>()->SetLocalScale({ 2.0f,2.0f,0.001 });
	mesh_component = m_ball->AddComponent<SpriteRendererComponent>();
	mesh_component->SetTexture(Texture::LoadImage("res://textures/jerma_circle.png"));
	// mesh_component->SetMaterial(cube_material);
	// mesh_component->SetMesh(cube_mesh);

	auto ballcol = m_ball->AddComponent<ColliderComponent>();
	auto ballRB = m_ball->AddComponent<ParticleComponent>();
	ballcol->SetSphereCollider(ballRB, glm::dmat4(1), 2.0f, colHandler.get());
	ballRB->SetMass(1.0f);
	ballRB->SetAcceleration({ 0,-3,0 });

	Networking.Start(60000);

	if (!Networking.bHost)
	{
		ballRB->Disable();
	}

	Scene::SetCurrentScene(m_scene);
}

void Game2D::OnQuit()
{
	Networking.client.DisconnectPlayer(Game2D::GetGame()->GetID());

	Networking.DisconnectAndStopServer();
}