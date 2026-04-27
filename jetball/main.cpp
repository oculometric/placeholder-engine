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
			canvas->SetUIVisibility(false);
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

class JetballGame : public Application
{
	
	~JetballGame() override {};

	std::weak_ptr<Entity> front_wheels;
	std::weak_ptr<Entity> back_wheels;

	void Awake() override
	{
		RenderServer::SetWindowTitle("JETBALL");
		Filesystem::ImportDatabase("jetball.pack");
		
		std::shared_ptr<Scene> scene = std::make_shared<Scene>();

		{
			auto camera = scene->AddEntity()->AddComponent<CameraComponent>();
			camera->GetEntity()->GetComponent<Transform>()->SetPosition({ -2, -2, 2 });
			camera->GetEntity()->GetComponent<Transform>()->SetOrientation({ 45, -55, 0 });
		}

		{
			auto car = scene->AddEntity()->AddComponent<MeshRendererComponent>();
			auto car_material = std::make_shared<Material>(std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec4), 1), true, false, true, true);
			auto car_tex = Texture::LoadImage("res://fiat.png");
			car_tex->SetFiltering(false);
			car_material->GetUniforms()->SetTexture(1, car_tex);
			car->SetMaterial(car_material);
			car->SetMesh(Mesh::LoadOBJ("res://fiat.obj"));
			
			auto wheels_front = scene->AddEntity(car->GetEntity())->AddComponent<MeshRendererComponent>();
			wheels_front->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, -1, 0.26f });
			wheels_front->SetMaterial(car_material);
			wheels_front->SetMesh(Mesh::LoadOBJ("res://fiat_wheels.obj"));
			front_wheels = wheels_front->GetEntity();

			auto wheels_back = scene->AddEntity(car->GetEntity())->AddComponent<MeshRendererComponent>();
			wheels_back->GetEntity()->GetComponent<Transform>()->SetPosition({ 0, 0.83f, 0.26f });
			wheels_back->SetMaterial(car_material);
			wheels_back->SetMesh(Mesh::LoadOBJ("res://fiat_wheels.obj"));
			back_wheels = wheels_back->GetEntity();
		}

		Engine::SetCurrentScene(scene);
		SetupUi(scene);
	}

	void Update() override
	{
		float deltaTime = static_cast<float>(Engine::GetDeltaTime());

		// make the wheels spin
		front_wheels.lock()->GetComponent<Transform>()->Rotate({ 240 * deltaTime, 0, 0 });
		back_wheels.lock()->GetComponent<Transform>()->Rotate({ 240 * deltaTime, 0, 0 });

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

		Engine::GetCurrentScene()->GetSceneCameraTransform()->Rotate(glm::vec3(rotationVector, 0));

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

