#include <PEngine.h>
#include <server_client.h>
#include <imgui/imgui.h>

ClientServer Networking;

using namespace PEngine;

class Game2D : public Application
{
	~Game2D() override {};

	std::shared_ptr<Entity> cube;
	std::shared_ptr<Entity> cube2;

	void Awake() override
	{
		std::shared_ptr<Scene> scene = std::make_shared<Scene>();

		//Camera set up
		auto camera = scene->AddEntity()->AddComponent<CameraComponent>();
		camera->GetEntity()->GetComponent<Transform>()->SetPosition({ -2, -2, 2 });
		camera->GetEntity()->GetComponent<Transform>()->SetOrientation({ 45, -55, 0 });

		cube = scene->AddEntity();
		auto mesh_component = cube->AddComponent<MeshRendererComponent>();
		auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
		auto cube_material = std::make_shared<Material>(psx_shader, true, false, true, true);
		auto cube_mesh = Mesh::LoadOBJ("res://models/cube.obj");
		mesh_component->SetMaterial(cube_material);
		mesh_component->SetMesh(cube_mesh);

		cube2 = scene->AddEntity();
		cube2->AddComponent<MeshRendererComponent>();
		cube2->GetComponent<Transform>()->SetPosition({ 5, 2, 0 });

		Networking.Start(60000);

		Engine::SetCurrentScene(scene);
	}


	void Update() override
	{
		float deltaTime = static_cast<float>(Engine::GetDeltaTime());

		//Mouse movement and controls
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
		} *deltaTime;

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

	
		Networking.Update();
	
		bool key[3] = { false, false, false };
		bool old_key[3] = { false, false, false };
		bool bQuit = false;

		key[0] = GetAsyncKeyState('4') & 0x8000;
		key[1] = GetAsyncKeyState('5') & 0x8000;
		key[2] = GetAsyncKeyState('3') & 0x8000;

		if (Networking.bHost)
		{
			if (key[0] && !old_key[0])
			{
				Networking.client.SendPlayerPos(1.0f, 1.0f);
			}
			
			if (key[1] && !old_key[1])
			{
				Networking.client.SendPlayerPos(2.0f, 2.0f);
			}

			for (int i = 0; i < 3; ++i) old_key[i] = key[i];
		}


		cube->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos ,Networking.client.pData.Ypos,1.0f });
		cube->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos,Networking.client.pData.Ypos,2.0f });
	}

};


int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	Engine::Run<Game2D>();
	Engine::Cleanup();
	Networking.DisconnectAndStopServer();
	return EXIT_SUCCESS;
}