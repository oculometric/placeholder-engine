#include "AIBehaviour/ai_behaviour_tree_main.h"
#include "AIBehaviour/ai_behavior_blackboard.h"

#include "game.h"

void TriggerEvent_BallInPlayerGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(1);
	JetballGame::GetInstance()->ResetBall();
}

void TriggerEvent_BallInAIGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(-1);
	JetballGame::GetInstance()->ResetBall();
}

JetballGame* JetballGame::m_instance = nullptr;

JetballGame* JetballGame::GetInstance()
{
	return m_instance;
}

void JetballGame::SetupUI()
{
	SetupIconTranslations();

	UILoader::LoadUI(m_startScene, std::vector<std::string>{"res://json/UIStyles.json"},
		{ "res://json/UIStartScreen.json", "res://json/UIOptions.json"});

	UILoader::LoadUI(m_scene, {},
		{ "res://json/UIMainGame.json", "res://json/UIPauseMenu.json", "res://json/UIWinScreen.json" });

	DisableCanvasInScene("optionsScreen");


#pragma region Button Binding
	ButtonComponent* buttonComponent = nullptr;
	CheckboxComponent* checkboxComponent = nullptr;

	std::shared_ptr<Entity> button = Scene::GetEntityInCurrentScene("resumeButton");
	if (button)
	{
		//adds an on click event to switch to the main game screen
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToMainScene, this, std::placeholders::_1));
		}
	}

	button = Scene::GetEntityInCurrentScene("optionsButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::DisplayOptions, this, std::placeholders::_1));
		}
	}

	button = Scene::GetEntityInCurrentScene("quitButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::CloseGame, this, std::placeholders::_1));
		}
	}

	button = Scene::GetEntityInCurrentScene("backStartButton");
	if (button)
	{
		buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToStartScene, this, std::placeholders::_1));
		}
	}

	button = Scene::GetEntityInCurrentScene("fullscreenCheckbox");
	if (button)
	{
		checkboxComponent = button->GetComponent<CheckboxComponent>();
		if (checkboxComponent)
		{
			checkboxComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::ToggleFullScreen, this, std::placeholders::_1));
		}

		checkboxComponent->SetState(RenderServer::GetFullscreen());
	}

	button = Scene::GetEntityInCurrentScene("volume");
	if (button)
	{
		m_masterAudioText = button->GetComponent<TextComponent>();
		if (m_masterAudioText)
		{
			int convertedVolume = static_cast<int>(AudioServer::GetMasterEngineVolume() * 100.0f);
			m_masterAudioText->SetText(std::to_string(convertedVolume));
		}
	}

	//button is uninteractable
	//change state colour to disabled

	button = Scene::GetEntityInCurrentScene("audioDecreaseButton");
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

	button = Scene::GetEntityInCurrentScene("audioIncreaseButton");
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

void JetballGame::SetupIconTranslations()
{
	using enum IconTranslator::ButtonTypes;

	//sets up and adds default keyboard controls
	IconTranslator::ControllerInputData controllerData = IconTranslator::ControllerInputData();

	controllerData.atlas = "res://textures/t_keyboard_atlas.png";
	controllerData.atlasDimensions = { 16,16 };

	controllerData.iconAssignments[BUTTON_CONFIRM] = Input::KEY_E;
	controllerData.iconAssignments[BUTTON_CANCEL] = Input::KEY_Q;
	controllerData.iconAssignments[BUTTON_LEFT] = Input::KEY_A;
	controllerData.iconAssignments[BUTTON_RIGHT] = Input::KEY_D;
	controllerData.iconAssignments[BUTTON_EXIT] = Input::KEY_ESCAPE;

	controllerData.iconIds[Input::KEY_E] = 171;
	controllerData.iconIds[Input::KEY_Q] = 64;
	controllerData.iconIds[Input::KEY_A] = 230;
	controllerData.iconIds[Input::KEY_D] = 167;
	controllerData.iconIds[Input::KEY_ESCAPE] = 147;

	IconTranslator::AddControllerData(IconTranslator::ControllerType::KEYBOARD, controllerData);


	//resets for new control loading (steamdeck)
	controllerData = IconTranslator::ControllerInputData();

	controllerData.atlas = "res://textures/t_steamdeck_atlas.png";
	controllerData.atlasDimensions = { 11,11 };

	controllerData.iconAssignments[BUTTON_CONFIRM] = Input::GAMEPAD_A;
	controllerData.iconAssignments[BUTTON_CANCEL] = Input::GAMEPAD_B;
	controllerData.iconAssignments[BUTTON_LEFT] = Input::GAMEPAD_LEFT;
	controllerData.iconAssignments[BUTTON_RIGHT] = Input::GAMEPAD_RIGHT;
	controllerData.iconAssignments[BUTTON_EXIT] = Input::GAMEPAD_Y;

	controllerData.iconIds[Input::GAMEPAD_A] = 111;
	controllerData.iconIds[Input::GAMEPAD_B] = 113;
	controllerData.iconIds[Input::GAMEPAD_LEFT] = 84;
	controllerData.iconIds[Input::GAMEPAD_RIGHT] = 87;
	controllerData.iconIds[Input::GAMEPAD_Y] = 97;

	IconTranslator::AddControllerData(IconTranslator::ControllerType::STEAMDECK, controllerData);
}

#pragma region UI Button Callbacks

void JetballGame::SwitchToMainScene(const Event<ButtonEventTypes>& event)
{
	StartGame();
}

void JetballGame::ToggleFullScreen(const Event<ButtonEventTypes>& event)
{
	bool fullScreenStatus = !RenderServer::GetFullscreen();
	RenderServer::SetFullscreen(fullScreenStatus);
}

void JetballGame::OffsetAudio(const float offset)
{
	float serverVolume = AudioServer::GetMasterEngineVolume();
	serverVolume += offset;

	serverVolume = std::clamp(serverVolume, 0.0f, 1.0f);
	AudioServer::SetMasterEngineVolume(serverVolume);

	int convertedVolume = static_cast<int>(serverVolume * 100.0f);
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
	Input::ShowAndUnlockCursor();
	m_gameRunning = false;
	m_gameEnded = false;
	Scene::SetCurrentScene(m_startScene);
	m_inOptionsMenu = false;
	DisableCanvasInScene("optionsScreen");
	EnableCanvasInScene("startScreen");
	Scene::GetEntityInCurrentScene("mainMenuMusic")->GetComponent<AudioComponent>()->PlayAudioClipInstance();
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
	Input::ShowAndUnlockCursor();
	m_inOptionsMenu = true;
	EnableCanvasInScene("optionsScreen");
	DisableCanvasInScene("startScreen");
}

void JetballGame::CloseGame(const Event<ButtonEventTypes>& event)
{
	Engine::Quit();
}



#pragma endregion

void JetballGame::DisplayPauseScreen(const bool visible)
{
	if (visible)
	{
		Input::ShowAndUnlockCursor();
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
	Scene::SetCurrentScene(m_scene);
	m_gameRunning = true;
	m_gamePaused = false;
	m_gameEnded = false;
	ResetGame();
	Scene::GetEntityInCurrentScene("levelMusic")->GetComponent<AudioComponent>()->PlayAudioClipInstance();

#pragma region SetupUI

	DisableCanvasInScene("pauseScreen");
	DisableCanvasInScene("winScreen");
	EnableCanvasInScene("mainScreen"); //ensures the main screen ui is always loaded regardless of how the main game screen is reached
	Engine::SetPaused(false);

	auto entity = Scene::GetEntityInCurrentScene("timer");
	if (entity)
	{
		m_timerText = entity->GetComponent<TextComponent>();
	}
	else
	{
		LOG_ERROR("Timer was not found! Maybe it was given a different name?");
	}

	entity = Scene::GetEntityInCurrentScene("score");
	if (entity)
	{
		m_scoreText = entity->GetComponent<TextComponent>();
		UpdateScore(0);
	}
	else
	{
		LOG_ERROR("Score was not found! Maybe it was given a different name?");
	}

	entity = Scene::GetEntityInCurrentScene("pauseBackground");

	if (entity)
	{
		ImageComponent* image = entity->GetComponent<ImageComponent>();

		if (image)
		{
			image->ChangeStateColour(DEFAULT, { 0.0f, 0.0f, 0.0f }); //sets pause menu background to black
			image->ApplyStateColour();
		}
	}

	entity = Scene::GetEntityInCurrentScene("winTitleBlack");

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
	entity = Scene::GetEntityInCurrentScene("continueButton");

	if (entity)
	{
		//adds an on click event to switch to the main game screen
		button = entity->GetComponent<ButtonComponent>();
		if (button)
		{
			button->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::ResumeGame, this, std::placeholders::_1));
		}
	}

	entity = Scene::GetEntityInCurrentScene("backButton");
	if (entity)
	{
		button = entity->GetComponent<ButtonComponent>();
		if (button)
		{
			button->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::BackToStartScene, this, std::placeholders::_1));
		}
	}

	entity = Scene::GetEntityInCurrentScene("backToMenuButton");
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

void JetballGame::EndGame()
{
	m_gameEnded = true;
	EnableCanvasInScene("winScreen");
	DisableCanvasInScene("mainScreen");
	Input::ShowAndUnlockCursor();
	/*auto entity = Engine::GetEntityInCurrentScene("winTitle");
	TextComponent* text = nullptr;

	std::string winText = "";*/

	/*if (m_score >= k_winScore)

	if (entity)
	{
		text = entity->GetComponent<TextComponent>();

		if (text)
		{

		}
	}*/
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
    RenderServer::SetWindowTitle("JETBALL by Placeholder Studios");
    LoadResources();
	// Engine::SetShowDebugAxes(true);

	m_startScene = std::make_shared<Scene>();
	m_startScene->m_skyboxTexture = Texture::LoadImage("res://textures/nasa_goddard_gaia_dr2_deep_star_map.png");

	auto mainMenuMusic = m_startScene->AddEntity();
	mainMenuMusic->SetEntityName("mainMenuMusic");
	auto musicComp = mainMenuMusic->AddComponent<AudioComponent>();
	musicComp->SetAudioClip("res://audio/MainMenuMusic.wav");
	musicComp->Loop(true);
	musicComp->PlayOnAwake(true);

	m_scene = Scene::LoadSceneFromJson("res://json/game_scene.json");
	m_scene->m_skyboxTexture = m_startScene->m_skyboxTexture;
    Scene::SetCurrentScene(m_startScene);

	SetupUI();

	// physics setup
	CreateArenaCollision();

	// create a player controller for the user to control
	ResetGame();

	CreateTriggers();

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
	camera->GetEntity()->GetComponent<Transform>()->SetLocalPosition({ 0, 0, 0 });
	camera->m_farClip = 240;
	camera->m_fov = 99.0f;

	// add a camera and attach it to the players camera attach point
	auto startSceneCamera = m_startScene->AddEntity()->AddComponent<CameraComponent>();
	startSceneCamera->GetEntity()->SetEntityName("startSceneCamera");
	startSceneCamera->GetEntity()->GetComponent<Transform>()->SetLocalPosition({ 0, 0, 0 });

	auto levelMusic = m_scene->AddEntity();
	levelMusic->SetEntityName("levelMusic");
	auto levelMusicComp = levelMusic->AddComponent<AudioComponent>();
	levelMusicComp->SetAudioClip("res://audio/LevelMusic.wav");
	levelMusicComp->Loop(true);
	levelMusicComp->SetVolumeMultipler(0.4f);
}

void JetballGame::CreateTriggers()
{
    // create a test trigger
	auto triggerEnt = m_scene->AddEntity();
	triggerEnt->GetComponent<PEngine::Transform>()->SetLocalPosition({ -75, 0, 0 });

	auto triggerSys	= triggerEnt->AddComponent<PEngine::TriggerRecevier>();
	triggerSys->m_transmitterBoundingBox = glm::vec3(2, 8, 2);
	triggerSys->AddTriggerEvent({PEngine::TriggerIfType::TISOnEntry, TriggerEvent_BallInPlayerGoal, 0});

	auto triggerEntB = m_scene->AddEntity();
	triggerEntB->GetComponent<PEngine::Transform>()->SetLocalPosition({ 75, 0, 0 });

	auto triggerSysB = triggerEntB->AddComponent<PEngine::TriggerRecevier>();
	triggerSysB->m_transmitterBoundingBox = glm::vec3(2, 8, 2);
	triggerSysB->AddTriggerEvent({ PEngine::TriggerIfType::TISOnEntry, TriggerEvent_BallInAIGoal, 0 });


	 m_AiChaAgent = m_player2.m_root->AddComponent<game::AI::ai_nav_playerControlerAgent>();
	 auto blackboard = m_player2.m_root->AddComponent<game::AI::ai_behavior_blackboard>();
	 auto behaviour = m_player2.m_root->AddComponent<PEngine::AI::BehaviourTreeAgent>();

	 blackboard->m_ballEnt = m_ball.get(); //0
	 unsigned int ballEntBackboardId = 0;

	 blackboard->m_goalEnt = triggerEntB.get(); //1
	 unsigned int goalEntBlackboardId = 1;

	 blackboard->m_baddieEnt = m_player.m_root.get(); // 2
	 unsigned int baddieEntBlackboardId = 1;

	 behaviour->SetTree(game::AI::GetMainBehaviourTree(ballEntBackboardId, baddieEntBlackboardId, goalEntBlackboardId));
}
