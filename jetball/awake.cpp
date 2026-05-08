#include "AIBehaviour/ai_behaviour_tree_main.h"
#include "AIBehaviour/ai_behavior_blackboard.h"

#include "game.h"

void TriggerEvent_BallInPlayerGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(1);
	transmitter->GetEntity()->GetComponent<PEngine::Transform>()->SetPosition({ 0,1,0 });
}

void TriggerEvent_BallInAIGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(-1);
	transmitter->GetEntity()->GetComponent<PEngine::Transform>()->SetPosition({ 0,1,0 });
}

JetballGame* JetballGame::m_instance = nullptr;

JetballGame* JetballGame::GetInstance()
{
	return m_instance;
}

void JetballGame::SetupUI()
{
	UILoader::LoadUI(m_startScene, std::vector<std::string>{"res://json/UIStyles.json"},
		{ "res://json/UIStartScreen.json", "res://json/UIOptions.json"});

	UILoader::LoadUI(m_scene, {},
		{ "res://json/UIMainGame.json", "res://json/UIPauseMenu.json", "res://json/UIWinScreen.json" });

	DisableCanvasInScene("optionsScreen");

	std::shared_ptr<Entity> icon = m_startScene->AddEntity();
	std::weak_ptr<IconComponent> iconComponent = icon->AddComponent<IconComponent>();
	iconComponent.lock()->SetTexture("res://textures/t_keyboard_atlas.png", { 16, 16 });
	iconComponent.lock()->GetBoxComponent()->SetAnchor(BoxAlignmentHorizontal::ALIGN_RIGHT, BoxAlignmentVertical::ALIGN_MIDDLE);

	std::shared_ptr<Entity> button = Engine::GetEntityInCurrentScene("resumeButton");
	ButtonComponent* buttonComponent = nullptr;
	CheckboxComponent* checkboxComponent = nullptr;

#pragma region Button Binding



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

#pragma endregion


}

#pragma region UI Button Callbacks

void JetballGame::SwitchToMainScene(const Event<ButtonEventTypes>& event)
{
	StartGame();
}

void JetballGame::ToggleFullScreen(const Event<ButtonEventTypes>& event)
{
	bool fullScreenStatus = RenderServer::GetFullscreen();
	RenderServer::SetFullscreen(!fullScreenStatus);

}

void JetballGame::OffsetAudio(const float offset)
{
	float serverVolume = AudioServer::GetMasterEngineVolume();
	serverVolume += offset;

	serverVolume = std::clamp(serverVolume, 0.0f, 1.0f);
	AudioServer::SetMasterEngineVolume(serverVolume);

	int convertedVolume = serverVolume * 100;
	if (m_masterAudioText)
	{
		m_masterAudioText->SetText(std::to_string(convertedVolume));
	}
}

void JetballGame::IncreaseAudio(const Event<ButtonEventTypes>& event)
{
	OffsetAudio(0.01f);
}

void JetballGame::DecreaseAudio(const Event<ButtonEventTypes>& event)
{
	OffsetAudio(-0.01f);
}

void JetballGame::SwitchToStartScene(const Event<ButtonEventTypes>& event)
{
	m_inOptionsMenu = false;
	DisableCanvasInScene("optionsScreen");
	EnableCanvasInScene("startScreen");
}

void JetballGame::BackToStartScene(const Event<ButtonEventTypes>& event)
{
	LoadStartScene();
}

void JetballGame::LoadStartScene()
{
	m_gameRunning = false;
	Engine::SetCurrentScene(m_startScene);
	m_inOptionsMenu = false;
	DisableCanvasInScene("optionsScreen");
	EnableCanvasInScene("startScreen");
}

void JetballGame::SwitchToGame(const Event<ButtonEventTypes>& event)
{
	DisplayPauseScreen(false);
}

void JetballGame::ResumeGame(const Event<ButtonEventTypes>& event)
{
	DisplayPauseScreen(false);
	Engine::SetPaused(false);
}

void JetballGame::DisplayOptions(const Event<ButtonEventTypes>& event)
{
	m_inOptionsMenu = true;
	EnableCanvasInScene("optionsScreen");
	DisableCanvasInScene("startScreen");
}

void JetballGame::DisplayPauseScreen(const bool visible)
{
	if (visible)
	{
		m_gamePaused = true;
		EnableCanvasInScene("pauseScreen");
		DisableCanvasInScene("mainScreen");


		m_timer->EndTimer();
		m_maxTime -= static_cast<int>(m_timer->GetTimeSinceTimerCreation());
	}
	else
	{
		m_gamePaused = false;
		EnableCanvasInScene("mainScreen");
		DisableCanvasInScene("pauseScreen");

		//remakes timer to set new start point
		m_timer.reset();
		m_timer = std::make_shared<Timer>();
		m_timer->StartTimer();
	}


}

void JetballGame::StartGame()
{
	PEngine::AI::NavigationSpatialParser::LoadFile("res://navmeshes/navmesh.nav");
	Engine::SetCurrentScene(m_scene);
	m_gameRunning = true;
	m_gamePaused = false;
	m_gameEnded = false;

#pragma region SetupUI

	DisableCanvasInScene("pauseScreen");
	DisableCanvasInScene("winScreen");
	EnableCanvasInScene("mainScreen"); //ensures the main screen ui is always loaded regardless of how the main game screen is reached
	Engine::SetPaused(false);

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

	entity = Engine::GetEntityInCurrentScene("pauseBackground");

	if (entity)
	{
		ImageComponent* image = entity->GetComponent<ImageComponent>();

		if (image)
		{
			image->ChangeStateColour(DEFAULT, { 0.0f, 0.0f, 0.0f }); //sets pause menu background to black
			image->ApplyStateColour();
		}
	}

	entity = Engine::GetEntityInCurrentScene("winTitleBlack");

	if (entity)
	{
		TextComponent* text = entity->GetComponent<TextComponent>();

		if (text)
		{
			text->ChangeStateColour(DEFAULT, BLACK); //sets pause menu background to black
			text->ApplyStateColour();
		}
	}

#pragma endregion

#pragma region Button Binding

	ButtonComponent* button = nullptr;
	entity = Engine::GetEntityInCurrentScene("continueButton");

	if (entity)
	{
		//adds an on click event to switch to the main game screen
		button = entity->GetComponent<ButtonComponent>();
		if (button)
		{
			button->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::ResumeGame, this, std::placeholders::_1));
		}
	}

	entity = Engine::GetEntityInCurrentScene("backButton");
	if (entity)
	{
		button = entity->GetComponent<ButtonComponent>();
		if (button)
		{
			button->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::BackToStartScene, this, std::placeholders::_1));
		}
	}

	entity = Engine::GetEntityInCurrentScene("backToMenuButton");
	if (entity)
	{
		button = entity->GetComponent<ButtonComponent>();
		if (button)
		{
			button->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::BackToStartScene, this, std::placeholders::_1));
		}
	}

#pragma endregion
	m_timer = std::make_shared<Timer>();
	m_timer->StartTimer();
}

void JetballGame::CloseGame(const Event<ButtonEventTypes>& event)
{
	Engine::Quit();
}

#pragma endregion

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
    RenderServer::SetWindowTitle("JETBALL By PlaceHolder Studios");
    LoadResources();
	// Engine::SetShowDebugAxes(true);
    
	m_startScene = std::make_shared<Scene>();
	m_startScene->m_skyboxTexture = Texture::LoadImage("res://textures/nasa_goddard_gaia_dr2_deep_star_map.png");

	auto mainMenuMusic = m_startScene->AddEntity();
	auto musicComp = mainMenuMusic->AddComponent<AudioComponent>();
	musicComp->SetAudioClip("res://audio/MainMenuMusic.wav");
	musicComp->Loop(true);
	musicComp->PlayOnAwake(true);

	m_scene = Engine::LoadSceneFromJson("res://json/game_scene.json"); //std::make_shared<Scene>();
	m_scene->m_skyboxTexture = m_startScene->m_skyboxTexture;
    // Engine::SetCurrentScene(m_startScene);
    Engine::SetCurrentScene(m_startScene);

	SetupUI();
	
	//create the ball
	auto ballMat = std::make_shared<Material>(m_psxShader, false, false, true, true);
	ballMat->GetUniforms()->SetTexture(1, Texture::LoadImage("res://textures/balls_tex.png"));

	// physics setup
	auto collider_object = m_scene->AddEntity();
	collision_handler_component = collider_object->AddComponent<CollisionHandlerComponent>();
	auto plane = collider_object->AddComponent<ColliderComponent>();
	plane->SetPlaneCollider(0.0f, glm::vec3(0.0f, 0.0f, 1.0f), collision_handler_component.get());
	
	auto ballEnt = m_scene->AddEntity();
	auto ballObj = ballEnt->AddComponent<MeshRendererComponent>();
	ballObj->SetMaterial(ballMat);
	ballObj->SetMesh(Mesh::LoadOBJ("res://models/balls.obj"));
	ballEnt->GetComponent<Transform>()->SetScale({ 0.04f, 0.04f, 0.04f });
	ballEnt->GetComponent<Transform>()->SetPosition({ 0, 0, 2.0f });

	auto ballTrigger = ballEnt->AddComponent<PEngine::TriggerTransmitter>(); //m_player.m_root->AddComponent<PEngine::TriggerTransmitter>();
	ballTrigger->m_transmitterBoundingBox = glm::vec3(0.04f);

	//create a test trigger
	auto triggerEnt = m_scene->AddEntity();
	triggerEnt->GetComponent<PEngine::Transform>()->SetPosition({-37,0,0});

	auto triggerSys	= triggerEnt->AddComponent<PEngine::TriggerRecevier>();
	triggerSys->m_transmitterBoundingBox = glm::vec3(2, 8, 2);
	triggerSys->AddTriggerEvent({PEngine::TriggerIfType::TISOnEntry, TriggerEvent_BallInPlayerGoal, 0});


	auto triggerEntB = m_scene->AddEntity();
	triggerEntB->GetComponent<PEngine::Transform>()->SetPosition({ 37,0,0 });

	auto triggerSysB = triggerEntB->AddComponent<PEngine::TriggerRecevier>();
	triggerSysB->m_transmitterBoundingBox = glm::vec3(2, 8, 2);
	triggerSysB->AddTriggerEvent({ PEngine::TriggerIfType::TISOnEntry, TriggerEvent_BallInAIGoal, 0 });


	// create a player controller for the user to control
	m_player = CreatePlayer();

	if (true)
	{
		m_player2 = CreatePlayer();
		m_player2.m_root->GetComponent<Transform>()->SetPosition({ 33, 0, 0 });
		m_player2.m_root->GetComponent<Transform>()->SetOrientation({ 0, 0, 0 });
	}
	// m_AiChaAgent = m_player2.m_root->AddComponent<game::AI::ai_nav_playerControlerAgent>();
	// auto blackboard = m_player2.m_root->AddComponent<game::AI::ai_behavior_blackboard>();
	// auto behaviour = m_player2.m_root->AddComponent<PEngine::AI::BehaviourTreeAgent>();

	// blackboard->m_ballEnt = ballEnt.get(); //0
	// unsigned int ballEntBackboardId = 0;

	// blackboard->m_goalEnt = triggerEntB.get(); //1
	// unsigned int goalEntBlackboardId = 1;

	// blackboard->m_baddieEnt = m_player.m_root.get(); // 2
	// unsigned int baddieEntBlackboardId = 1;

	// behaviour->SetTree(game::AI::GetMainBehaviourTree(ballEntBackboardId, goalEntBlackboardId, baddieEntBlackboardId));

    // add a camera and attach it to the players camera attach point
    auto camera = m_scene->AddEntity(m_player.m_cameraAttachPoint)->AddComponent<CameraComponent>();
    camera->GetEntity()->SetEntityName("camera");
	camera->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, 0, 0 });
	camera->m_farClip = 240;

	// add a camera and attach it to the players camera attach point
	auto startSceneCamera = m_startScene->AddEntity()->AddComponent<CameraComponent>();
	startSceneCamera->GetEntity()->SetEntityName("startSceneCamera");
	startSceneCamera->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, 0, 0 });
}