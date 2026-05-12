#pragma once
#include <common.h>
#include <set>
#include <map>
#include <glm/vec2.hpp>
#include <variant>


struct GLFWwindow;

namespace PEngine
{

class Engine;

class Input
{
	friend Engine;

public:

	enum KeyboardKey : uint16_t
	{
		KEY_NUMBER_0 = 48,
		KEY_NUMBER_1 = 49,
		KEY_NUMBER_2 = 50,
		KEY_NUMBER_3 = 51,
		KEY_NUMBER_4 = 52,
		KEY_NUMBER_5 = 53,
		KEY_NUMBER_6 = 54,
		KEY_NUMBER_7 = 55,
		KEY_NUMBER_8 = 56,
		KEY_NUMBER_9 = 57,
		KEY_R = 82,
		KEY_Q = 81,
		KEY_E = 69,
		KEY_W = 87,
		KEY_A = 65,
		KEY_S = 83,
		KEY_D = 68,
		KEY_K = 75,
		KEY_O = 79,
		KEY_F = 70,
		KEY_SPACE = 32,
		KEY_ESCAPE = 256,
		KEY_ENTER = 257,
		KEY_TAB = 258,
		KEY_BACKSPACE = 259,
		KEY_INSERT = 260,
		KEY_DELETE = 261,
		KEY_RIGHT = 262,
		KEY_LEFT = 263,
		KEY_DOWN = 264,
		KEY_UP = 265,
		KEY_PAGE_UP = 266,
		KEY_PAGE_DOWN = 267,
		KEY_HOME = 268,
		KEY_END = 269,
		KEY_CAPS_LOCK = 280,
		KEY_SCROLL_LOCK = 281,
		KEY_NUM_LOCK = 282,
		KEY_PRINT_SCREEN = 283,
		KEY_PAUSE = 284,
		KEY_F1 = 290,
		KEY_F2 = 291,
		KEY_F3 = 292,
		KEY_F4 = 293,
		KEY_F5 = 294,
		KEY_F6 = 295,
		KEY_F7 = 296,
		KEY_F8 = 297,
		KEY_F9 = 298,
		KEY_F10 = 299,
		KEY_F11 = 300,
		KEY_F12 = 301,
		KEY_F13 = 302,
		KEY_F14 = 303,
		KEY_F15 = 304,
		KEY_F16 = 305,
		KEY_F17 = 306,
		KEY_F18 = 307,
		KEY_F19 = 308,
		KEY_F20 = 309,
		KEY_F21 = 310,
		KEY_F22 = 311,
		KEY_F23 = 312,
		KEY_F24 = 313,
		KEY_F25 = 314,
		KEY_KP_0 = 320,
		KEY_KP_1 = 321,
		KEY_KP_2 = 322,
		KEY_KP_3 = 323,
		KEY_KP_4 = 324,
		KEY_KP_5 = 325,
		KEY_KP_6 = 326,
		KEY_KP_7 = 327,
		KEY_KP_8 = 328,
		KEY_KP_9 = 329,
		KEY_KP_DECIMAL = 330,
		KEY_KP_DIVIDE = 331,
		KEY_KP_MULTIPLY = 332,
		KEY_KP_SUBTRACT = 333,
		KEY_KP_ADD = 334,
		KEY_KP_ENTER = 335,
		KEY_KP_EQUAL = 336,
		KEY_LEFT_SHIFT = 340,
		KEY_LEFT_CONTROL = 341,
		KEY_LEFT_ALT = 342,
		KEY_LEFT_SUPER = 343,
		KEY_RIGHT_SHIFT = 344,
		KEY_RIGHT_CONTROL = 345,
		KEY_RIGHT_ALT = 346,
		KEY_RIGHT_SUPER = 347,
		KEY_MENU = 348
	};

	enum MouseButton : uint8_t
	{
		MOUSE_LEFT,
		MOUSE_RIGHT,
		MOUSE_MIDDLE,
	};

	struct GamepadState
	{
		bool buttons[14] = { false };
		float axes[9] = { 0.0f };
	};

	enum GamepadButton : uint8_t
	{
		GAMEPAD_RTRIGGER,
		GAMEPAD_LTRIGGER,

		GAMEPAD_A,
		GAMEPAD_B,
		GAMEPAD_X,
		GAMEPAD_Y,

		GAMEPAD_UP,
		GAMEPAD_DOWN,
		GAMEPAD_LEFT,
		GAMEPAD_RIGHT,

		GAMEPAD_RBUTTON,
		GAMEPAD_LBUTTON,

		GAMEPAD_RSTICK,
		GAMEPAD_LSTICK,
		GAMEPAD_LAST,
	};

	enum GamepadAxis : uint8_t
	{
		GAMEPAD_RX = 2,
		GAMEPAD_RY,

		GAMEPAD_LX,
		GAMEPAD_LY,

		GAMEPAD_BX,
		GAMEPAD_BY,

		GAMEPAD_BUTTONS
	};

	enum InputConsume : uint8_t
	{
		CONSUME_INPUT_FALSE,
		CONSUME_INPUT_TRUE
	};

public:

	DELETE_COPY_AND_MOVE(Input);

	static bool IsKeyPressed(KeyboardKey key, InputConsume consumeInput = CONSUME_INPUT_FALSE);
	static bool IsKeyHeld(KeyboardKey key);
	static bool IsMousePressed(MouseButton button,InputConsume consumeInput = CONSUME_INPUT_FALSE);
	static bool IsMouseHeld(MouseButton button);
	static glm::vec2 GetMousePosition();
	static glm::vec2 GetMouseDelta();
	static bool IsGamepadButtonPressed(GamepadButton button, uint8_t controller = 0,InputConsume consumeInput = CONSUME_INPUT_FALSE);
	static bool IsGamepadButtonHeld(GamepadButton button, uint8_t controller = 0);
	static bool IsControlPressed(std::variant<GamepadButton, KeyboardKey, MouseButton> control);
	static bool IsControlHeld(std::variant<GamepadButton, KeyboardKey, MouseButton> control);
	static float GetGamepadAxis(GamepadAxis axis, uint8_t controller = 0);
	static void HideAndLockCursor();
	static void ShowAndUnlockCursor();
	static std::pair<float, float> GetControllerDeadZones();
	static void SetControllerDeadZones(float leftDeadZone, float rightDeadZone);

	static void SetHandPose(glm::mat4 transform, size_t hand) {};
	static void SetGamepadState(const GamepadState& state);

private:

	static void GLFWKeyCallback(GLFWwindow* window, const int key, const int scancode, const int action, const int mods);
	static void GLFWMouseButtonCallback(GLFWwindow* window, const int button, const int action, const int mod);
	static void GLFWJoystickCallBack(int joystickID, int action);
	static void UpdateMouseDelta();
	static void UpdateGamepadStates();
	static Input* GetInstance();
	static bool Init();
	static void Destroy();
	static void Update();
	static void EndFrame();
	static bool ReloadCallbackBindings();
	static void FullscreenToggle();
	GLFWwindow* m_window = nullptr;
	Input() = default;
	~Input() = default;

	std::set<KeyboardKey> m_keyPressEvents;

	std::set<MouseButton> m_mousePressEvents;
	std::set<std::pair<int, GamepadButton>> m_lastGamepadEvents;
	std::map<int, GamepadState> m_gamepadStates;
	double m_last_x = 0, m_last_y = 0;
	float m_leftDeadZone = 0.1f, m_rightDeadZone = 0.1f;
	 glm::vec2 m_difference = glm::vec2(0,0);
};
}