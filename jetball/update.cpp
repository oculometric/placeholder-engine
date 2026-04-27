#include "game.h"

void JetballGame::Update()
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