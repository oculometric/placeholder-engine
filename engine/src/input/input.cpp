#include <input.h>
#include <logger.h>
#include <graphics.h>
#include <engine.h>
#if !defined(XR_RENDERING)
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#endif

static PEngine::Input* s_instance = nullptr;

PEngine::Input* PEngine::Input::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Input();
	}

	return s_instance;
}

bool PEngine::Input::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Input Failed To Init");
		return false;
	}

#if !defined(XR_RENDERING)

	s_instance->m_window = static_cast<GLFWwindow*>(RenderServer::GetWindow());

	if (s_instance->m_window == nullptr)
	{
		LOG_ERROR("Input Class cannot find window handle! Has it been created yet?");
	}
	try
	{
		glfwSetKeyCallback(s_instance->m_window, GLFWKeyCallback);
		glfwSetMouseButtonCallback(s_instance->m_window, GLFWMouseButtonCallback);
		glfwSetJoystickCallback(GLFWJoystickCallBack);
		ImGui_ImplGlfw_InstallCallbacks(s_instance->m_window);
	}
	catch(std::exception exeception)
	{
		LOG_ERROR("GLFW Key or Mouse Callbacks could not be set, Exception: " + std::string(exeception.what()));
	}
#endif

	LOG_SUCCESS("Input Init Success");

	return true;
}

bool PEngine::Input::ReloadCallbackBindings()
{
#if !defined(XR_RENDERING)
	s_instance->m_window = static_cast<GLFWwindow*>(RenderServer::GetWindow());

	if (s_instance->m_window == nullptr)
	{
		LOG_ERROR("Input Class cannot find window handle! Has it been created yet?");
		return false;
	}
	try
	{
		glfwSetKeyCallback(s_instance->m_window, GLFWKeyCallback);
		glfwSetMouseButtonCallback(s_instance->m_window, GLFWMouseButtonCallback);
		glfwSetJoystickCallback(GLFWJoystickCallBack);
		ImGui_ImplGlfw_InstallCallbacks(s_instance->m_window);
	}
	catch (std::exception exeception)
	{
		LOG_ERROR("GLFW Key, Mouse, Joystick or Imgui Callbacks could not be set, Exception: " + std::string(exeception.what()));
		return false;
	}
#endif
	LOG_SUCCESS("Input Callbacks Reloaded!");
	return true;
}

void PEngine::Input::Destroy()
{
	if (Input::GetInstance() == nullptr)
	{
		LOG_WARNING("Input has already been shutdown! Did you mean to call destroy?");
		return;
	}

	s_instance->m_window = nullptr;

	delete s_instance;
	s_instance = nullptr;

	LOG_SUCCESS("Input Has Been Shut Down!");
}

void PEngine::Input::Update()
{
#if !defined(XR_RENDERING)
	glfwPollEvents();
#endif

	UpdateGamepadStates();

	UpdateMouseDelta();

	FullscreenToggle();

	if (Input::IsKeyPressed(Input::KEY_F10))
		RenderServer::SetDrawWireframe(!RenderServer::GetDrawWireframe());

	if (Input::IsKeyHeld(Input::KEY_LEFT_CONTROL) && Input::IsKeyHeld(Input::KEY_K) || Input::IsGamepadButtonPressed(Input::GAMEPAD_LEFT))
		Engine::OpenSteamVirtualKeyboard();

	if (Input::IsKeyPressed(Input::KEY_LEFT_CONTROL) && Input::IsKeyPressed(Input::KEY_O) || Input::IsGamepadButtonPressed(Input::GAMEPAD_DOWN))
	{
		Engine::OpenSteamOverlay();
	}
}

void PEngine::Input::EndFrame()
{
	s_instance->m_keyPressEvents.clear();
	s_instance->m_mousePressEvents.clear();
	s_instance->m_lastGamepadEvents.clear();
}

std::pair<float, float> PEngine::Input::GetControllerDeadZones()
{
	return {s_instance->m_leftDeadZone,s_instance->m_rightDeadZone};
}

void PEngine::Input::SetControllerDeadZones(float leftDeadZone, float rightDeadZone)
{
	s_instance->m_leftDeadZone = leftDeadZone;
	s_instance->m_rightDeadZone = rightDeadZone;
}

void PEngine::Input::SetGamepadState(const GamepadState& state)
{
	if (s_instance)
	{
		s_instance->m_gamepadStates[0] = state;
	}
}

void PEngine::Input::FullscreenToggle()
{
	if (Input::IsKeyPressed(Input::KEY_F11))
	{
		RenderServer::SetFullscreen(!RenderServer::GetFullscreen());
		Engine::GetInstance()->m_needsReinitInput = true;
	}
}

void PEngine::Input::UpdateGamepadStates()
{
	for (int i = 0; i <= 
#if !defined(XR_RENDERING)
		GLFW_JOYSTICK_LAST
#else
		0
#endif
		; ++i)
	{

#if !defined(XR_RENDERING)
		GLFWgamepadstate state;

		if (glfwGetGamepadState(i, &state))
		{
			GamepadState last_frame_state = s_instance->m_gamepadStates[i];
			GamepadState states;
			states.buttons[GAMEPAD_RTRIGGER] = state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER] > 0.0f;
			states.buttons[GAMEPAD_LTRIGGER] = state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER] > 0.0f;
			states.buttons[GAMEPAD_A] = state.buttons[GLFW_GAMEPAD_BUTTON_A];
			states.buttons[GAMEPAD_B] = state.buttons[GLFW_GAMEPAD_BUTTON_B];
			states.buttons[GAMEPAD_X] = state.buttons[GLFW_GAMEPAD_BUTTON_X];
			states.buttons[GAMEPAD_Y] = state.buttons[GLFW_GAMEPAD_BUTTON_Y];
			states.buttons[GAMEPAD_UP] = state.buttons[GLFW_GAMEPAD_BUTTON_DPAD_UP];
			states.buttons[GAMEPAD_DOWN] = state.buttons[GLFW_GAMEPAD_BUTTON_DPAD_DOWN];
			states.buttons[GAMEPAD_LEFT] = state.buttons[GLFW_GAMEPAD_BUTTON_DPAD_LEFT];
			states.buttons[GAMEPAD_RIGHT] = state.buttons[GLFW_GAMEPAD_BUTTON_DPAD_RIGHT];
			states.buttons[GAMEPAD_RBUTTON] = state.buttons[GLFW_GAMEPAD_BUTTON_RIGHT_BUMPER];
			states.buttons[GAMEPAD_LBUTTON] = state.buttons[GLFW_GAMEPAD_BUTTON_LEFT_BUMPER];
			states.buttons[GAMEPAD_RSTICK] = state.buttons[GLFW_GAMEPAD_BUTTON_RIGHT_THUMB];
			states.buttons[GAMEPAD_LSTICK] = state.buttons[GLFW_GAMEPAD_BUTTON_LEFT_THUMB];
			states.axes[GAMEPAD_RTRIGGER] = state.axes[GLFW_GAMEPAD_AXIS_RIGHT_TRIGGER];
			states.axes[GAMEPAD_LTRIGGER] = state.axes[GLFW_GAMEPAD_AXIS_LEFT_TRIGGER];
			states.axes[GAMEPAD_RX] = state.axes[GLFW_GAMEPAD_AXIS_RIGHT_X];
			states.axes[GAMEPAD_RY] = state.axes[GLFW_GAMEPAD_AXIS_RIGHT_Y];
			states.axes[GAMEPAD_LX] = state.axes[GLFW_GAMEPAD_AXIS_LEFT_X];
			states.axes[GAMEPAD_LY] = state.axes[GLFW_GAMEPAD_AXIS_LEFT_Y];
#else
			GamepadState last_frame_state = s_instance->m_gamepadStates[i];
			GamepadState states;
#endif
			states.axes[GAMEPAD_BX] = static_cast<float>(states.buttons[GAMEPAD_RIGHT]) - static_cast<float>(states.buttons[GAMEPAD_LEFT]);
			states.axes[GAMEPAD_BY] = static_cast<float>(states.buttons[GAMEPAD_UP]) - static_cast<float>(states.buttons[GAMEPAD_DOWN]);
			states.axes[GAMEPAD_BUTTONS] = static_cast<float>(states.buttons[GAMEPAD_RBUTTON]) - static_cast<float>(states.buttons[GAMEPAD_LBUTTON]);

			{
				float magnitude = std::sqrt(states.axes[GAMEPAD_LX] * states.axes[GAMEPAD_LX] + states.axes[GAMEPAD_LY] * states.axes[GAMEPAD_LY]);

				if (magnitude < s_instance->m_leftDeadZone)
				{
					states.axes[GAMEPAD_LX] = 0.0f;
					states.axes[GAMEPAD_LY] = 0.0f;
				}
				else
				{
					states.axes[GAMEPAD_LX] = (states.axes[GAMEPAD_LX] / magnitude) * ((magnitude - s_instance->m_leftDeadZone) / (1.0f - s_instance->m_leftDeadZone));
					states.axes[GAMEPAD_LY] = (states.axes[GAMEPAD_LY] / magnitude) * ((magnitude - s_instance->m_leftDeadZone) / (1.0f - s_instance->m_leftDeadZone));
				}
			}

			{
				float magnitude = std::sqrt(states.axes[GAMEPAD_RX] * states.axes[GAMEPAD_RX] + states.axes[GAMEPAD_RY] * states.axes[GAMEPAD_RY]);


				if (magnitude < s_instance->m_rightDeadZone)
				{
					states.axes[GAMEPAD_RX] = 0.0;
					states.axes[GAMEPAD_RY] = 0.0f;
				}
				else
				{
					states.axes[GAMEPAD_RX] = (states.axes[GAMEPAD_RX] / magnitude) * ((magnitude - s_instance->m_rightDeadZone) / (1.0f - s_instance->m_rightDeadZone));
					states.axes[GAMEPAD_RY] = (states.axes[GAMEPAD_RY] / magnitude) * ((magnitude - s_instance->m_rightDeadZone) / (1.0f - s_instance->m_rightDeadZone));
				}
			}

			s_instance->m_gamepadStates[i] = states;


			for (int j = 0; j < GamepadButton::GAMEPAD_LAST; j++)
			{
				if (last_frame_state.buttons[static_cast<GamepadButton>(j)] != states.buttons[static_cast<GamepadButton>(j)] && states.buttons[static_cast<GamepadButton>(j)])
				{
					s_instance->m_lastGamepadEvents.emplace(i, static_cast<GamepadButton>(j));
				}
			}
#if !defined(XR_RENDERING)
		}
		else
			s_instance->m_gamepadStates.erase(i);
#endif
	}
}

bool PEngine::Input::IsGamepadButtonPressed(GamepadButton button, uint8_t controller,InputConsume consumeInput)
{
	if (consumeInput == CONSUME_INPUT_TRUE)
	{
		const auto it = s_instance->m_lastGamepadEvents.find({ static_cast<int>(controller), button });
		if (it == s_instance->m_lastGamepadEvents.end()) return false;
		s_instance->m_lastGamepadEvents.erase(it); return true;
	}

	return s_instance->m_lastGamepadEvents.contains({ static_cast<int>(controller), button });
}
bool PEngine::Input::IsGamepadButtonHeld(GamepadButton button, uint8_t controller)
{
	return s_instance->m_gamepadStates[controller].buttons[button];
}

bool PEngine::Input::IsControlPressed(std::variant<GamepadButton, KeyboardKey, MouseButton> control)
{
	if (std::holds_alternative<KeyboardKey>(control))
	{
		return Input::IsKeyPressed(Engine::GetTypeFromVariant<KeyboardKey>(control));
	}
	else if (std::holds_alternative<GamepadButton>(control))
	{
		return Input::IsGamepadButtonPressed(Engine::GetTypeFromVariant<GamepadButton>(control));
	}
	else if (std::holds_alternative<MouseButton>(control))
	{
		return Input::IsMousePressed(Engine::GetTypeFromVariant<MouseButton>(control));
	}
	else
	{
		LOG_ERROR("ERROR! Should not be happening. The control passed into the function is neither a button, mouse or keyboard label");
	}

	return false;
}

bool PEngine::Input::IsControlHeld(std::variant<GamepadButton, KeyboardKey, MouseButton> control)
{
	if (std::holds_alternative<KeyboardKey>(control))
	{
		return Input::IsKeyHeld(Engine::GetTypeFromVariant<KeyboardKey>(control));
	}
	else if (std::holds_alternative<GamepadButton>(control))
	{
		return Input::IsGamepadButtonHeld(Engine::GetTypeFromVariant<GamepadButton>(control));
	}
	else if (std::holds_alternative<MouseButton>(control))
	{
		return Input::IsMouseHeld(Engine::GetTypeFromVariant<MouseButton>(control));
	}
	else
	{
		LOG_ERROR("ERROR! Should not be happening. The control passed into the function is neither a button, mouse or keyboard label");
	}

	return false;
}
float PEngine::Input::GetGamepadAxis(GamepadAxis axis, uint8_t controller)
{
	return s_instance->m_gamepadStates[controller].axes[axis];
}

void PEngine::Input::HideAndLockCursor()
{
#if !defined(XR_RENDERING)
	glfwSetInputMode(s_instance->m_window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
#endif
}

void PEngine::Input::ShowAndUnlockCursor()
{
#if !defined(XR_RENDERING)
	glfwSetInputMode(s_instance->m_window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
#endif
}

void PEngine::Input::GLFWKeyCallback(GLFWwindow* window, const int key, const int scancode, const int action, const int mods)
{
#if !defined(XR_RENDERING)
	if (ImGui::GetIO().WantTextInput)
		return;

	if (action == GLFW_PRESS )
	{
		s_instance->m_keyPressEvents.insert(static_cast<KeyboardKey>(key));
		return;
	}

#endif
}

void PEngine::Input::GLFWMouseButtonCallback(GLFWwindow* window, const int button, const int action, const int mod)
{
#if !defined(XR_RENDERING)
	if (ImGui::GetIO().WantCaptureMouse)
		return;
	if (action == GLFW_PRESS)
		s_instance->m_mousePressEvents.insert(static_cast<MouseButton>(button));


#endif
}


bool PEngine::Input::IsKeyPressed(KeyboardKey key,InputConsume consumeInput)
{
	if (consumeInput == CONSUME_INPUT_TRUE)
	{
		const auto it = s_instance->m_keyPressEvents.find(key);
		if (it == s_instance->m_keyPressEvents.end()) return false;
		s_instance->m_keyPressEvents.erase(it); return true;
	}

    return s_instance->m_keyPressEvents.contains(key);
}

bool PEngine::Input::IsKeyHeld(KeyboardKey key)
{
#if !defined(XR_RENDERING)
	if (ImGui::GetIO().WantTextInput)
		return false;

	return glfwGetKey(s_instance->m_window, key) == GLFW_PRESS;
#else
	return false;
#endif
}

bool PEngine::Input::IsMousePressed(MouseButton button,InputConsume consumeInput)
{
	if (consumeInput == CONSUME_INPUT_TRUE)
	{
		const auto it = s_instance->m_mousePressEvents.find(button);
		if (it == s_instance->m_mousePressEvents.end()) return false;
		s_instance->m_mousePressEvents.erase(it); return true;
	}

	return s_instance->m_mousePressEvents.contains(button);
}

bool PEngine::Input::IsMouseHeld(MouseButton button)
{
#if !defined(XR_RENDERING)
	if (ImGui::GetIO().WantCaptureMouse)
		return false;
	return glfwGetMouseButton(s_instance->m_window, button) == GLFW_PRESS;
#else
	return false;
#endif
}

glm::vec2 PEngine::Input::GetMousePosition()
{
#if !defined(XR_RENDERING)
	double new_x, new_y;
	glfwGetCursorPos(s_instance->m_window, &new_x, &new_y);
	return glm::vec2{ static_cast<float>(new_x), static_cast<float>(new_y) };
#else
	return glm::vec2{ 0, 0 };
#endif
}

glm::vec2 PEngine::Input::GetMouseDelta()
{
	return s_instance->m_difference;
}

void PEngine::Input::GLFWJoystickCallBack(int joystickID, int action)
{
#if !defined(XR_RENDERING)
	if (action == GLFW_CONNECTED)
	{
		LOG_SUCCESS("Controllor ID:" + std::to_string(joystickID) + " " + "Action: " + "Controller Has Been Connected");
	}

	if (action == GLFW_DISCONNECTED)
	{
		LOG_SUCCESS("Controllor ID:" + std::to_string(joystickID) + " " + "Action: " + "Controller Has Been Disconnected");
	}
#endif
}

void PEngine::Input::UpdateMouseDelta()
{
#if !defined(XR_RENDERING)
	double new_x, new_y;
	glfwGetCursorPos(s_instance->m_window, &new_x, &new_y);
	 glm::vec2 difference = { new_x - s_instance->m_last_x, new_y - s_instance->m_last_y };
	s_instance->m_last_x = new_x;
	s_instance->m_last_y = new_y;
	s_instance->m_difference = difference;
#endif
}