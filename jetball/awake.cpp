#include "game.h"

void JetballGame::SetupUI()
{
	UILoader::LoadUI(m_startScene, std::vector<std::string>{"res://json/UIStyles.json"},
		{ "res://json/UIStartScreen.json", "res://json/UIOptions.json"});

	UILoader::LoadUI(m_scene, {},
		{ "res://json/UIMainGame.json" });

	DisableCanvasInScene("optionsScreen");

	std::shared_ptr<Entity> icon = m_startScene->AddEntity();
	std::weak_ptr<IconComponent> iconComponent = icon->AddComponent<IconComponent>();
	iconComponent.lock()->SetTexture("res://textures/t_keyboard_atlas.png", { 16, 16 });
	iconComponent.lock()->GetBoxComponent()->SetAnchor(BoxAlignmentHorizontal::ALIGN_RIGHT, BoxAlignmentVertical::ALIGN_MIDDLE);

	std::shared_ptr<Entity> button = Engine::GetEntityInCurrentScene("resumeButton");
	ButtonComponent* buttonComponent = nullptr;
	CheckboxComponent* checkboxComponent = nullptr;

	if (button)
	{
		//adds an on click event to switch to the main game screen
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToMainScene, this, std::placeholders::_1));
		}


		Hierarchy* hierachy = icon->GetComponent<Hierarchy>();
		if (hierachy)
		{
			hierachy->SetParent(button);
		}

		//assigns an icon to load and parent's it to the top left of the resume button
		iconComponent.lock()->SetIconID(56); //space key icon
		iconComponent.lock()->SetImage();

	}

	icon = m_startScene->AddEntity();
	iconComponent = icon->AddComponent<IconComponent>();
	iconComponent.lock()->SetTexture("res://textures/t_keyboard_atlas.png", { 16, 16 });
	iconComponent.lock()->GetBoxComponent()->SetAnchor(BoxAlignmentHorizontal::ALIGN_RIGHT, BoxAlignmentVertical::ALIGN_MIDDLE);

	button = Engine::GetEntityInCurrentScene("optionsButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::DisplayOptions, this, std::placeholders::_1));
		}


		Hierarchy* hierachy = icon->GetComponent<Hierarchy>();
		if (hierachy)
		{
			hierachy->SetParent(button);
		}

		//assigns an icon to load and parent's it to the top left of the resume button
		iconComponent.lock()->SetIconID(32); //esc key icon
		iconComponent.lock()->SetImage();

	}

	icon = m_startScene->AddEntity();
	iconComponent = icon->AddComponent<IconComponent>();
	iconComponent.lock()->SetTexture("res://textures/t_keyboard_atlas.png", { 16, 16 });
	iconComponent.lock()->GetBoxComponent()->SetAnchor(BoxAlignmentHorizontal::ALIGN_RIGHT, BoxAlignmentVertical::ALIGN_MIDDLE);

	button = Engine::GetEntityInCurrentScene("quitButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::CloseGame, this, std::placeholders::_1));
		}


		Hierarchy* hierachy = icon->GetComponent<Hierarchy>();
		if (hierachy)
		{
			hierachy->SetParent(button);
		}

		//assigns an icon to load and parent's it to the top left of the resume button
		iconComponent.lock()->SetIconID(147); //esc key icon
		iconComponent.lock()->SetImage();

	}

	button = Engine::GetEntityInCurrentScene("backStartButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToStartScene, this, std::placeholders::_1));
		}
	}

	button = Engine::GetEntityInCurrentScene("fullscreenCheckbox");
	if (button)
	{
		checkboxComponent = button->GetComponent<CheckboxComponent>();
		if (checkboxComponent)
		{
			checkboxComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::ToggleFullScreen, this, std::placeholders::_1));
		}

		checkboxComponent->SetState(false);
	}

	button = Engine::GetEntityInCurrentScene("volume");
	if (button)
	{
		m_masterAudioText = button->GetComponent<TextComponent>();
		if (m_masterAudioText)
		{
			int convertedVolume = AudioServer::GetMasterEngineVolume() * 100;
			m_masterAudioText->SetText(std::to_string(convertedVolume));
		}
	}

	//button is uninteractable
	//change state colour to disabled

	button = Engine::GetEntityInCurrentScene("audioDecreaseButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::DecreaseAudio, this, std::placeholders::_1));
		}

		if (!m_masterAudioText)
		{
			buttonComponent->SetIsInteractable(false);
		}
	}

	button = Engine::GetEntityInCurrentScene("audioIncreaseButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::IncreaseAudio, this, std::placeholders::_1));
		}

		if (!m_masterAudioText)
		{
			buttonComponent->SetIsInteractable(false);
		}
	}

	

}

void JetballGame::ToggleFullScreen(const Event<ButtonEventTypes>& event)
{
	bool fullScreenStatus = RenderServer::GetFullscreen();
	RenderServer::SetFullscreen(!fullScreenStatus);
	
}

void JetballGame::IncreaseAudio(const Event<ButtonEventTypes>& event)
{
	float serverVolume = AudioServer::GetMasterEngineVolume();
	serverVolume += 0.01f;

	serverVolume = std::clamp(serverVolume, 0.0f, 1.0f);
	AudioServer::SetMasterEngineVolume(serverVolume);

	int convertedVolume = serverVolume * 100;
	if (m_masterAudioText)
	{
		m_masterAudioText->SetText(std::to_string(convertedVolume));
	}
}

void JetballGame::DecreaseAudio(const Event<ButtonEventTypes>& event)
{
	float serverVolume = AudioServer::GetMasterEngineVolume();
	serverVolume -= 0.01f;
	
	serverVolume = std::clamp(serverVolume, 0.0f, 1.0f);
	AudioServer::SetMasterEngineVolume(serverVolume);

	int convertedVolume = serverVolume * 100;

	if (m_masterAudioText)
	{
		m_masterAudioText->SetText(std::to_string(convertedVolume));
	}
}

void JetballGame::SwitchToStartScene(const Event<ButtonEventTypes>& event)
{
	DisableCanvasInScene("optionsScreen");
	EnableCanvasInScene("startScreen");
}

void JetballGame::SwitchToMainScene(const Event<ButtonEventTypes>& event)
{
	StartGame();
}

void JetballGame::DisplayOptions(const Event<ButtonEventTypes>& event)
{
	EnableCanvasInScene("optionsScreen");
	DisableCanvasInScene("startScreen");
	
}

void JetballGame::StartGame()
{
	Engine::SetCurrentScene(m_scene);
	m_gameRunning = true;

	auto entity = Engine::GetEntityInCurrentScene("timer");
	if (entity)
	{
		m_timerText = entity->GetComponent<TextComponent>();
	}
	else
	{
		LOG_ERROR("Timer was not found! Maybe it was given a different name?");
	}

	entity = Engine::GetEntityInCurrentScene("score");
	if (entity)
	{
		m_scoreText = entity->GetComponent<TextComponent>();
	}
	else
	{
		LOG_ERROR("Score was not found! Maybe it was given a different name?");
	}


	m_timer = std::make_shared<Timer>();
	m_timer->StartTimer();
}

void JetballGame::CloseGame(const Event<ButtonEventTypes>& event)
{
	Engine::Quit();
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
	SetupUI();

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