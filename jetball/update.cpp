#include "game.h"
#include "AINavagation/ai_nav_playerControlerAgent.h"

void JetballGame::Update()
{
    if (!m_gameRunning)
    {
        MainMenuUpdate();
    }
    else
    {
        GameUpdate();
        GameMenuUpdate();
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


    if (m_inOptionsMenu)
    {
        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_RIGHT)))
        {
            OffsetAudio(0.01f);
        }

        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_LEFT)))
        {
            OffsetAudio(-0.01f);
        }

        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_EXIT)))
        {
            DisableCanvasInScene("optionsScreen");
            EnableCanvasInScene("startScreen");
            m_inOptionsMenu = false;
        }

        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_CONFIRM)))
        {
            RenderServer::SetFullscreen(!RenderServer::GetFullscreen());
        }

    }
    else
    {
        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_CONFIRM)))
        {
            StartGame();
        }

        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_EXIT)))
        {
            Engine::Quit();
        }

        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_CANCEL)))
        {
            EnableCanvasInScene("optionsScreen");
            DisableCanvasInScene("startScreen");
            m_inOptionsMenu = true;
        }

    }

   
}

void JetballGame::GameMenuUpdate()
{
    if (m_gameEnded) //if game is running AND on win screen
    {
        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_EXIT)))
        {
            LoadStartScene();
        }
    }
    else //if game is running and not on win screen
    {
        if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_EXIT)))
        {
            if (Engine::GetPaused())
            {
                DisplayPauseScreen(false);
                Engine::SetPaused(false);
            }
            else
            {
                DisplayPauseScreen(true);
                Engine::SetPaused(true);
            }

        }

        //inputs that should only work on the pause menu
        if (m_gamePaused)
        {
            if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(IconTranslator::BUTTON_CONFIRM)))
            {
                LoadStartScene();
            }
        }
        else
        {
            if (Input::IsKeyPressed(Input::KEY_O))
            {
                m_gameEnded = true;
                EnableCanvasInScene("winScreen");
                DisableCanvasInScene("mainScreen");
            }

        }

    }
    
   

}

void JetballGame::GameUpdate()
{
    float deltaTime = static_cast<float>(Engine::GetDeltaTime());

    if (!m_gamePaused || !m_gameEnded)
    {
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

        steering.m_boost |= Input::IsKeyPressed(Input::KEY_F);
        steering.m_boost |= Input::IsGamepadButtonPressed(Input::GAMEPAD_A);

        steering.m_jump |= Input::IsKeyPressed(Input::KEY_SPACE);
        steering.m_jump |= Input::IsGamepadButtonPressed(Input::GAMEPAD_B);

        SteerPlayer(m_player, steering, deltaTime);

        if (m_player2.m_root)
        {
            if (m_AiChaAgent != nullptr && Engine::GetCurrentScene() == m_scene)
            {
                PlayerSteering steering2;
                steering2.m_accelerator = m_AiChaAgent->m_getStearing.m_accelerator;
                steering2.m_leftRightSteer = m_AiChaAgent->m_getStearing.m_leftRightSteer;
                steering2.m_brake = m_AiChaAgent->m_getStearing.m_brake;

                // m_player2.m_root->GetComponent<PEngine::ParticleComponent>()->SetVelocity(m_player2.m_root->GetComponent<PEngine::ParticleComponent>()->GetVelocity() * (1.0f - (m_AiChaAgent->m_getStearing.m_brake * deltaTime)));

                SteerPlayer(m_player2, steering2, deltaTime);
            }
            else
            {
                PlayerSteering steering2;
                steering2.m_accelerator = 0.2f;
                steering2.m_leftRightSteer = 1.0f;
                SteerPlayer(m_player2, steering2, deltaTime);
            }
        }

        //PlayerSteering AIStearing = m_player2.m_root->GetComponent<game::AI::ai_nav_playerControlerAgent>().m_getStearing;
        //SteerPlayer(m_player2, AIStearing, deltaTime);

        // // Mouse & Keyboard Camera Controls
        // constexpr float mouseSensitivity = 0.1f;
        // constexpr float cameraMoveSpeed = 10.0f;

        // glm::vec2 rotationVector{ 0, 0 };
        // if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
        // {
        //     Input::HideAndLockCursor();
        //     glm::vec2 mouseVector = Input::GetMouseDelta();
        //     rotationVector += glm::vec2{ -mouseVector.y, -mouseVector.x } *mouseSensitivity;
        // }
        // else
        //     Input::ShowAndUnlockCursor();

        // rotationVector += glm::vec2
        // {
        //     (-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 50.0f),
        //     (-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 50.0f)
        // } * deltaTime;

        // Engine::GetCurrentScene()->GetSceneCameraTransform()->Rotate(glm::vec3(rotationVector.x, 0, rotationVector.y));

        // glm::vec3 motion_vector = glm::vec3
        // {
        //     (Input::IsKeyHeld(Input::KEY_A) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_D) ? 1.0f : 0.0f),
        //     (Input::IsKeyHeld(Input::KEY_Q) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_E) ? 1.0f : 0.0f),
        //     (Input::IsKeyHeld(Input::KEY_W) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_S) ? 1.0f : 0.0f)
        // };

        // motion_vector += glm::vec3
        // {
        //     Input::GetGamepadAxis(Input::GAMEPAD_LX),
        //     (Input::IsGamepadButtonHeld(Input::GAMEPAD_RTRIGGER) ? 1.0f : 0.0f) + (Input::IsGamepadButtonHeld(Input::GAMEPAD_LTRIGGER) ? -1.0f : 0.0f),
        //     Input::GetGamepadAxis(Input::GAMEPAD_LY)
        // };

        // glm::mat4 camera_mat = Engine::GetCurrentScene()->GetSceneCameraTransform()->GetLocalTransformMatrix();

        // if (glm::length(motion_vector) > 0.0f)
        //     Engine::GetCurrentScene()->GetSceneCameraTransform()->Translate(camera_mat * glm::vec4((glm::normalize(motion_vector) * cameraMoveSpeed) * deltaTime, 0));
        static glm::vec2 cameraRotation{ 0.0f, 0.0f };

        if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
        {
            Input::HideAndLockCursor();
            glm::vec2 mouseVector = Input::GetMouseDelta();
            cameraRotation += glm::vec2{ -mouseVector.y, -mouseVector.x } *0.1f;
        }
        else
            Input::ShowAndUnlockCursor();

        cameraRotation += glm::vec2
        {
            (-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 200.0f),
            (-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 200.0f)
        } *deltaTime;


        if (!Input::IsMouseHeld(Input::MOUSE_RIGHT))
        {
            float lerpSpeed = 5.0f; // tweak this idk
            cameraRotation = glm::mix(cameraRotation, { 0.0f, 0.0f }, lerpSpeed * deltaTime);
        }

        Engine::GetCurrentScene()->GetSceneCameraTransform()->SetOrientation(glm::vec3(cameraRotation.x, cameraRotation.y, 0));
    }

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

        if (timeRemaining == 5) //changes timer text to red if during "last stretch" time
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
        m_scoreText->SetText(std::format("SCORE {:+>2}", m_score));
    }
}
