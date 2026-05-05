#include "game.h"

void JetballGame::Update()
{
    if (!m_gameRunning)
    {
        MainMenuUpdate();
    }
    else
    {
        GameUpdate();
    }

    UpdateTimer();

    if (Input::IsKeyPressed(Input::KEY_NUMBER_2) || Input::IsGamepadButtonPressed(Input::GAMEPAD_RBUTTON))
    {
        UpdateScore(1);
    }

    if (Input::IsKeyPressed(Input::KEY_NUMBER_1) || Input::IsGamepadButtonPressed(Input::GAMEPAD_LBUTTON))
    {
        UpdateScore(-1);
    }
}

void JetballGame::MainMenuUpdate()
{
    if (Input::IsKeyPressed(Input::KEY_SPACE) || Input::IsGamepadButtonPressed(Input::GAMEPAD_A))
    {
        StartGame();
    }

    if (Input::IsKeyPressed(Input::KEY_ESCAPE) || Input::IsGamepadButtonPressed(Input::GAMEPAD_B))
    {
        Engine::Quit();
    }

    if (Input::IsKeyPressed(Input::KEY_ENTER) || Input::IsGamepadButtonPressed(Input::GAMEPAD_X))
    {
        RenderServer::SetFullscreen(!RenderServer::GetFullscreen());
    }

    if (Input::IsKeyPressed(Input::KEY_W) || Input::IsGamepadButtonPressed(Input::GAMEPAD_UP))
    {
        OffsetAudio(0.01f);
    }

    if (Input::IsKeyPressed(Input::KEY_S) || Input::IsGamepadButtonPressed(Input::GAMEPAD_DOWN))
    {
        OffsetAudio(-0.01f);
    }
}

void JetballGame::GameUpdate()
{

    float deltaTime = static_cast<float>(Engine::GetDeltaTime());

    PlayerSteering steering;

    steering.m_accelerator += Input::IsKeyHeld(Input::KEY_W);
    steering.m_accelerator += Input::IsGamepadButtonHeld(Input::GAMEPAD_RTRIGGER);

    steering.m_leftRightSteer += Input::IsKeyHeld(Input::KEY_D);
    steering.m_leftRightSteer -= Input::IsKeyHeld(Input::KEY_A);
    steering.m_leftRightSteer += Input::GetGamepadAxis(Input::GAMEPAD_LX);

    steering.m_pitchSteer += Input::IsKeyHeld(Input::KEY_UP);
    steering.m_pitchSteer -= Input::IsKeyHeld(Input::KEY_DOWN);
    steering.m_pitchSteer += Input::GetGamepadAxis(Input::GAMEPAD_LY);

    steering.m_rollSteer += Input::IsKeyHeld(Input::KEY_RIGHT);
    steering.m_rollSteer -= Input::IsKeyHeld(Input::KEY_LEFT);
    steering.m_rollSteer += Input::GetGamepadAxis(Input::GAMEPAD_BUTTONS);

    steering.m_brake += Input::IsKeyHeld(Input::KEY_S);
    steering.m_brake += Input::IsGamepadButtonHeld(Input::GAMEPAD_LTRIGGER);

    steering.m_boost |= Input::IsKeyPressed((Input::KeyboardKey)'F');
    steering.m_boost |= Input::IsGamepadButtonPressed(Input::GAMEPAD_A);

    steering.m_jump |= Input::IsKeyPressed(Input::KEY_SPACE);
    steering.m_jump |= Input::IsGamepadButtonPressed(Input::GAMEPAD_B);

    SteerPlayer(m_player, steering, deltaTime);

	static glm::vec2 cameraRotation{ 0.0f, 0.0f };

	if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
     {
         Input::HideAndLockCursor();
         glm::vec2 mouseVector = Input::GetMouseDelta();
         cameraRotation += glm::vec2{ -mouseVector.y, -mouseVector.x } * 0.1f;
     }
     else
         Input::ShowAndUnlockCursor();

	cameraRotation += glm::vec2
     {
         (-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 50.0f),
         (-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 50.0f)
     } * deltaTime;


    if (!Input::IsMouseHeld(Input::MOUSE_RIGHT))
	{
    	float lerpSpeed = 5.0f; // tweak this idk
    	cameraRotation = glm::mix(cameraRotation,{0.0f, 0.0f},lerpSpeed * deltaTime);
	}

	Engine::GetCurrentScene()->GetSceneCameraTransform()->SetOrientation(glm::vec3(cameraRotation.x, cameraRotation.y, 0));

    PlayerSteering steering2;
    steering2.m_accelerator = 0.2f;
    steering2.m_leftRightSteer = 1.0f;
    SteerPlayer(m_player2, steering2, deltaTime);

}


void JetballGame::UpdateTimer()
{
    if (m_timerText && m_timer)
    {
        int timeRemaining = m_maxTime - static_cast<int>(m_timer->GetTimeSinceTimerCreation());

        std::string formattedTime = "0:00";

        //formats any remaining time on the clock
        if (timeRemaining > 0)
        {

            formattedTime = std::to_string(timeRemaining / 60) + ":" + std::format("{:02}", timeRemaining % 60);
        }

        if (timeRemaining == m_maxTime / 2) //changes timer text to red if during "last stretch" time
        {
            m_timerText->ChangeStateColour(DEFAULT, Colour::RED);
            m_timerText->ApplyStateColour();
        }



        m_timerText->SetText(formattedTime);
    }
}

void JetballGame::UpdateScore(int scoreOffset)
{
    m_score += scoreOffset;
    if (m_scoreText)
    {
        m_scoreText->SetText(std::to_string(m_score));
    }
}
