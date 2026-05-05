#include "AIBehaviour/ai_behaviour_tree_main.h"
#include "AIBehaviour/ai_behavior_blackboard.h"

#include "game.h"

void TriggerEvent_BallInPlayerGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(1);
	transmitter->GetEntity()->GetComponent<PEngine::Transform>()->SetPosition({ 0,1,0 });

	//LOG_SUCCESS("TRIGGERRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR");
}

void TriggerEvent_BallInAIGoal(PEngine::TriggerTransmitter* transmitter, PEngine::TriggerRecevier* recevier, TriggerIfType eventType)
{
	JetballGame::GetInstance()->UpdateScore(-1);
	transmitter->GetEntity()->GetComponent<PEngine::Transform>()->SetPosition({ 0,1,0 });

	//LOG_SUCCESS("TRIGGERRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRRR");
}

JetballGame* JetballGame::m_instance = nullptr;

JetballGame* JetballGame::GetInstance()
{
	return m_instance;
}

void JetballGame::SetupUI()
{
	UILoader::LoadUI(m_startScene, std::vector<std::string>{"res://json/UIStyles.json"},
		{ "res://json/UIStartScreen.json" });

	UILoader::LoadUI(m_scene, {},
		{ "res://json/UIMainGame.json" });

	std::shared_ptr<Entity> button = Engine::GetEntityInCurrentScene("resumeButton");
	if (button)
	{
		ButtonComponent* buttonComponent = button->GetComponent<ButtonComponent>();

		if (buttonComponent)
		{

			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::SwitchToMainScene, this, std::placeholders::_1));
		}
	}

	button = Engine::GetEntityInCurrentScene("quitButton");
	if (button)
	{
		ButtonComponent* buttonComponent = button->GetComponent<ButtonComponent>();
		if (buttonComponent)
		{
			buttonComponent->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, std::bind(&JetballGame::CloseGame, this, std::placeholders::_1));
		}
	}
}

void JetballGame::SwitchToMainScene(const Event<ButtonEventTypes>& event)
{
	PEngine::AI::NavigationSpatialParser::LoadFile("res://navmeshes/navmesh.nav");

	Engine::SetCurrentScene(m_scene);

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
	m_timer->EndTimer();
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
	m_scene = Engine::LoadSceneFromJson("res://json/game_scene.json"); //std::make_shared<Scene>();
    Engine::SetCurrentScene(m_startScene);
	SetupUI();


	//create the ball
	auto ballMat = std::make_shared<Material>(m_psxShader, false, false, true, true);
	ballMat->GetUniforms()->SetTexture(1, Texture::LoadImage("res://textures/balls_tex.png"));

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

	m_player2 = CreatePlayer();
	m_player2.m_root->GetComponent<Transform>()->SetPosition({ 33, 0, 0 });
	m_player2.m_root->GetComponent<Transform>()->SetOrientation({ 0, 0, 0 });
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

	// add a temporary floor
	/*auto floor_mat = std::make_shared<Material>(m_psxShader, false, false, true, true);
	floor_mat->GetUniforms()->SetTexture(1, Texture::LoadImage("res://checker.png"));
	auto floor = m_scene->AddEntity()->AddComponent<MeshRendererComponent>();
	floor->SetMaterial(floor_mat);
	floor->SetMesh(RenderServer::GetQuadMesh());
	floor->GetEntity()->GetComponent<Transform>()->SetScale({ 40, 40, 40 });*/
}