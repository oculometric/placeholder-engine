#include "game.h"

void JetballGame::SetupUI(std::weak_ptr<Scene> scene)
{
	UILoader::LoadUI(scene.lock(), std::vector<std::string>{"res://json/UIStyles.json"},
		{ "res://json/UIStartScreen.json", "res://json/UIMainGame.json" });

	
	auto gameUI = Engine::GetEntityInCurrentScene("mainScreen");

	if (gameUI)
	{
		CanvasComponent* canvas = gameUI->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(false);
		}

	}

	gameUI = Engine::GetEntityInCurrentScene("startScreen");

	if (gameUI)
	{
		CanvasComponent* canvas = gameUI->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(true);
		}

	}
	
	std::shared_ptr<Entity> button = Engine::GetEntityInCurrentScene("resumeButton");
	
	if (button)
	{
		ButtonComponent* buttonComponent = button->GetComponent<ButtonComponent>();

		if (buttonComponent)
		{

			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToMainScene, this, std::placeholders::_1));
		}
	}

}


void JetballGame::SwitchToMainScene(const Event<ButtonEventTypes>& event)
{
	auto gameUI = Engine::GetEntityInCurrentScene("mainScreen");

	if (gameUI)
	{
		CanvasComponent* canvas = gameUI->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(true);
		}

	}

	gameUI = Engine::GetEntityInCurrentScene("startScreen");

	if (gameUI)
	{
		CanvasComponent* canvas = gameUI->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(false);
		}

	}

	Engine::SetCurrentScene(m_scene);
}


void JetballGame::LoadResources()
{
    Filesystem::ImportDatabase("jetball.pack");

    m_psxShader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec4), 1);
    m_fiatTexture = Texture::LoadImage("res://fiat.png");
    m_fiatTexture->SetFiltering(false);
    m_fiatModel = Mesh::LoadOBJ("res://fiat.obj");
    m_fiatWheelsModel = Mesh::LoadOBJ("res://fiat_wheels.obj");
}

void JetballGame::Awake()
{
    RenderServer::SetWindowTitle("JETBALL");
    LoadResources();
	// Engine::SetShowDebugAxes(true);
    
	m_startScene = std::make_shared<Scene>();
    m_scene = std::make_shared<Scene>();
    Engine::SetCurrentScene(m_startScene);
    SetupUI(m_startScene);

    // create a player controller for the user to control
    m_player = CreatePlayer();

	m_player2 = CreatePlayer();
	m_player2.m_root->GetComponent<Transform>()->SetPosition({ -8, -10, 0 });
	m_player2.m_root->GetComponent<Transform>()->SetOrientation({ 0, 0, 120 });

    // add a camera and attach it to the players camera attach point
    auto camera = m_scene->AddEntity(m_player.m_cameraAttachPoint)->AddComponent<CameraComponent>();
    camera->GetEntity()->SetEntityName("camera");
	camera->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, 0, 0 });

	// add a camera and attach it to the players camera attach point
	auto startSceneCamera = m_startScene->AddEntity()->AddComponent<CameraComponent>();
	startSceneCamera->GetEntity()->SetEntityName("startSceneCamera");
	startSceneCamera->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, 0, 0 });

	// add a temporary floor
	auto floor_mat = std::make_shared<Material>(m_psxShader, false, false, true, true);
	floor_mat->GetUniforms()->SetTexture(1, Texture::LoadImage("res://checker.png"));
	auto floor = m_scene->AddEntity()->AddComponent<MeshRendererComponent>();
	floor->SetMaterial(floor_mat);
	floor->SetMesh(RenderServer::GetQuadMesh());
	floor->GetEntity()->GetComponent<Transform>()->SetScale({ 40, 40, 40 });
}