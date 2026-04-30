#include "game2D.h"

void Game2D::Update()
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

	//Networking.client.ClientUpdate();

	//for ecah obj is obj = client id.
	//if (Networking.client.pData.m_UniqueID == 1 /* if equal obj id then can move*/)
	//{
	//	Networking.client.pData.Xpos = cube->GetComponent<Transform>()->GetPosition().x;
	//	Networking.client.pData.Ypos = cube->GetComponent<Transform>()->GetPosition().y;
	//	
	//	if (key[0] && !old_key[0])
	//	{
	//		cube->GetComponent<Transform>()->SetPosition({ 1,1,1 });
	//	}
	//	
	//	if (key[1] && !old_key[1])
	//	{
	//		cube->GetComponent<Transform>()->SetPosition({ 2,2,2 });
	//	}

	//	for (int i = 0; i < 3; ++i) old_key[i] = key[i];
	//}
	//else
	//{
	//	Networking.client.pData.Xpos = cube2->GetComponent<Transform>()->GetPosition().x;
	//	Networking.client.pData.Ypos = cube2->GetComponent<Transform>()->GetPosition().y;

	//	if (key[0] && !old_key[0])
	//	{
	//		cube2->GetComponent<Transform>()->SetPosition({ 3,3,3 });
	//	}

	//	if (key[1] && !old_key[1])
	//	{
	//		cube2->GetComponent<Transform>()->SetPosition({ 4,4,4 });
	//	}

	//	for (int i = 0; i < 3; ++i) old_key[i] = key[i];
	//}
	//
	////For each obj != this id update.

	//if (Networking.client.pData.m_UniqueID == 2)
	//{
	//	cube->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos ,Networking.client.pData.Ypos,1.0f });
	//	cube->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos,Networking.client.pData.Ypos,2.0f });
	//}
	//else
	//{
	//	cube2->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos ,Networking.client.pData.Ypos,3.0f });
	//	cube2->GetComponent<Transform>()->SetPosition({ Networking.client.pData.Xpos,Networking.client.pData.Ypos,4.0f });
	//}
}