#include <PEngine.h>

using namespace PEngine;

void SetupUi(std::weak_ptr<Scene> scene)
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
	
	/*if (title)
	{
		auto text = title->GetComponent<TextComponent>();
		text->SetAppearance(false, false, { 1, 1, 1 }, { 20, -70 });
	}*/

	//	auto debugImage = Engine::GetEntityInCurrentScene("debugImage");

	//	if (debugImage)
	//	{
	//		//aligns with start
	//		auto image = debugImage->GetComponent<ImageComponent>();
	//		glm::ivec2 position = text->GetBoxComponent()->GetPosition();
	//		position.y -= text->GetBoxComponent()->GetContentSize().y / 2;
	//		image->GetBoxComponent()->SetAbsolutePosition(position);
	//		image->SetSize(text->GetBoxComponent()->GetContentSize());
	//		
	//	}
	//	

	//}
	
}

struct PlayerController
{
	std::shared_ptr<Entity> m_root;
	std::shared_ptr<Entity> m_cameraAttachPoint;
	std::shared_ptr<Entity> m_frontWheels;
	std::shared_ptr<Entity> m_backWheels;
};

class JetballGame : public Application
{
	~JetballGame() override {};

	std::shared_ptr<Shader> m_psxShader;
	std::shared_ptr<Texture> m_fiatTexture;
	std::shared_ptr<Mesh> m_fiatModel;
	std::shared_ptr<Mesh> m_fiatWheelsModel;

	std::shared_ptr<Scene> m_scene;
	PlayerController m_player;

	PlayerController CreatePlayer()
	{
		PlayerController pc;

		auto car_material = std::make_shared<Material>(m_psxShader, true, false, true, true);

		pc.m_root = m_scene->AddEntity();
		auto car_renderer = pc.m_root->AddComponent<MeshRendererComponent>();
		car_material->GetUniforms()->SetTexture(1, m_fiatTexture);
		car_renderer->SetMaterial(car_material);
		car_renderer->SetMesh(m_fiatModel);

		pc.m_frontWheels = m_scene->AddEntity(pc.m_root);
		auto wheel_renderer = pc.m_frontWheels->AddComponent<MeshRendererComponent>();
		pc.m_frontWheels->GetComponent<Transform>()->SetPosition({ 0, -1, 0.26f });
		wheel_renderer->SetMaterial(car_material);
		wheel_renderer->SetMesh(m_fiatWheelsModel);

		pc.m_backWheels = m_scene->AddEntity(pc.m_root);
		wheel_renderer = pc.m_backWheels->AddComponent<MeshRendererComponent>();
		pc.m_backWheels->GetComponent<Transform>()->SetPosition({ 0, 0.83f, 0.26f });
		wheel_renderer->SetMaterial(car_material);
		wheel_renderer->SetMesh(m_fiatWheelsModel);

		pc.m_cameraAttachPoint = m_scene->AddEntity(pc.m_root);
		pc.m_cameraAttachPoint->GetComponent<Transform>()->SetPosition({ 0, 8.6f, 4.4f });
		pc.m_cameraAttachPoint->GetComponent<Transform>()->SetOrientation({ 76, 0, 180 });

		return pc;
	}

	void LoadResources()
	{
		Filesystem::ImportDatabase("jetball.pack");

		m_psxShader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec4), 1);
		m_fiatTexture = Texture::LoadImage("res://fiat.png");
		m_fiatTexture->SetFiltering(false);
		m_fiatModel = Mesh::LoadOBJ("res://fiat.obj");
		m_fiatWheelsModel = Mesh::LoadOBJ("res://fiat_wheels.obj");
	}

	void Awake() override
	{
		RenderServer::SetWindowTitle("JETBALL");
		LoadResources();
		
		m_scene = std::make_shared<Scene>();
		Engine::SetCurrentScene(m_scene);
		SetupUi(m_scene);

		// create a player controller for the user to control
		m_player = CreatePlayer();

		// add a camera and attach it to the players camera attach point
		auto camera = m_scene->AddEntity(m_player.m_cameraAttachPoint)->AddComponent<CameraComponent>();
		camera->GetEntity()->SetEntityName("camera");
	}

	void Update() override
	{
		float deltaTime = static_cast<float>(Engine::GetDeltaTime());

		// make the wheels spin
		m_player.m_frontWheels->GetComponent<Transform>()->Rotate({ 240 * deltaTime, 0, 0 });
		m_player.m_backWheels->GetComponent<Transform>()->Rotate({ 240 * deltaTime, 0, 0 });

		// Mouse & Keyboard Camera Controls
		constexpr float mouseSensitivity = 0.1f;
		constexpr float cameraMoveSpeed = 10.0f;

		glm::vec2 rotationVector{ 0, 0 };
		if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
		{
			Input::HideAndLockCursor();
			glm::vec2 mouseVector = Input::GetMouseDelta();
			rotationVector += glm::vec2{ -mouseVector.y, -mouseVector.x } *mouseSensitivity;
		}
		else
			Input::ShowAndUnlockCursor();

		rotationVector += glm::vec2
		{
			(-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 50.0f),
			(-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 50.0f)
		} * deltaTime;

		Engine::GetCurrentScene()->GetSceneCameraTransform()->Rotate(glm::vec3(rotationVector.x, 0, rotationVector.y));

		glm::vec3 motion_vector = glm::vec3
		{
			(Input::IsKeyHeld(Input::KEY_A) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_D) ? 1.0f : 0.0f),
			(Input::IsKeyHeld(Input::KEY_Q) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_E) ? 1.0f : 0.0f),
			(Input::IsKeyHeld(Input::KEY_W) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_S) ? 1.0f : 0.0f)
		};

		motion_vector += glm::vec3
		{
			Input::GetGamepadAxis(Input::GAMEPAD_LX),
			(Input::IsGamepadButtonHeld(Input::GAMEPAD_RTRIGGER) ? 1.0f : 0.0f) + (Input::IsGamepadButtonHeld(Input::GAMEPAD_LTRIGGER) ? -1.0f : 0.0f),
			Input::GetGamepadAxis(Input::GAMEPAD_LY)
		};

		glm::mat4 camera_mat = Engine::GetCurrentScene()->GetSceneCameraTransform()->GetLocalTransformMatrix();

		if (glm::length(motion_vector) > 0.0f)
			Engine::GetCurrentScene()->GetSceneCameraTransform()->Translate(camera_mat * glm::vec4((glm::normalize(motion_vector) * cameraMoveSpeed) * deltaTime, 0));
	}
};

int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	Engine::Run<JetballGame>();
	Engine::Cleanup();

	return EXIT_SUCCESS;
}

