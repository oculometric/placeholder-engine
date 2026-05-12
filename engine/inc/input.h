#pragma once
#include <common.h>
#include <set>
#include <map>
#include <glm/vec2.hpp>
#include <variant>

/*=====================================================================================\
*                     Input System Designed by Ryan Moakes, m015485n.                  *
*                   Note: Inspired From Hop Engine by Cassette Costen.				   *
*=====================================================================================*/

// Forward declaration of GLFWwindow to avoid including the GLFW header in this file, which is included in the .cpp file instead
struct GLFWwindow;

namespace PEngine
{

// Forward declaration of Engine class to avoid circular dependencies, as Input needs to access some private members of Engine.
class Engine;

/**
 *@brief The main input class for the engine, which provides static functions for checking the state of keyboard keys, mouse buttons, and gamepad buttons and axes.
 *Basically just trying to mirror the functionality of Unity's input system.
 *@author Ryan Moakes
 */
class Input
{
	friend Engine;

public: // Public Enums and Structs

	/**
	 *@brief An enum class to represent the keys on the keyboard, which can be used to check for key presses and holds in the input system.
	 *Very similar to unity's KeyCode enum.
	 *@author Ryan Moakes
	 */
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

	/**
	 *@brief An enum class to represent the buttons on a mouse, which can be used to check for button presses and holds in the input system.
	 *@author Ryan Moakes
	 */
	enum MouseButton : uint8_t
	{
		MOUSE_LEFT,
		MOUSE_RIGHT,
		MOUSE_MIDDLE,
	};

	/**
	 *@brief A struct to represent the state of a gamepad. Used to store the state of the buttons and axes on a gamepad.
	 *@author Ryan Moakes
	 */
	struct GamepadState
	{
		bool buttons[14] = { false };
		float axes[9] = { 0.0f };
	};

	/**
	 *@brief An enum class to represent the buttons on a gamepad, which includes the state of the buttons and axes on the gamepad.
	 *@author Ryan Moakes
	 */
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

	/**
	 *@brief An enum class to represent the axes on a gamepad, which can be used to check for axis values in the input system.
	 *@author Ryan Moakes
	 */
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

	/**
	 *@brief An enum class to represent whether an input should be consumed when checking for presses.
	 *This is used to prevent multiple press events from being registered when holding down a button or key.
	 *@author Ryan Moakes
	 */
	enum InputConsume : uint8_t
	{
		CONSUME_INPUT_FALSE,
		CONSUME_INPUT_TRUE
	};

public: // Public Functions

	DELETE_COPY_AND_MOVE(Input);

	/**
	 *@brief Checks if the specified keyboard key is currently pressed, and optionally consumes the input to prevent multiple press events from being registered the same frame.
	 *@param key The keyboard key to check for being pressed.
	 *@param consumeInput Whether to consume the input after checking for the press.
	 *@returns true if the key is currently pressed, false otherwise.
	 */
	static bool IsKeyPressed(KeyboardKey key, InputConsume consumeInput = CONSUME_INPUT_FALSE);

	/**
	 *@brief Checks if the specified keyboard key is currently held down (i.e. pressed for more than one frame).
	 *@param key The keyboard key to check for being held.
	 *@returns true if the key is currently held down, false otherwise.
	 */
	static bool IsKeyHeld(KeyboardKey key);

	/**
	 *@brief Checks if the specified mouse button is currently pressed, and optionally consumes the input to prevent multiple press events from being registered the same frame.
	 *@param button The mouse button to check for being pressed.
	 *@param consumeInput Whether to consume the input after checking for the press.
	 *@returns true if the button is currently pressed, false otherwise.
	 */
	static bool IsMousePressed(MouseButton button,InputConsume consumeInput = CONSUME_INPUT_FALSE);

	/**
	 *@brief Checks if the specified mouse button is currently held down (i.e. pressed for more than one frame).
	 *@param button The mouse button to check for being held.
	 *@returns true if the button is currently held down, false otherwise.
	 */
	static bool IsMouseHeld(MouseButton button);

	/**
	 *@brief Gets the current position of the mouse cursor in screen coordinates, where (0,0) is the top-left corner of the window and (windowWidth, windowHeight) is the bottom-right corner.
	 *@returns A glm::vec2 containing the x and y coordinates of the mouse cursor in screen space.
	 */
	static glm::vec2 GetMousePosition();

	/**
	 *@brief Gets the change in mouse position since the last frame, which can be used for mouse look and other mouse movement-based controls.
	 *This is calculated by storing the last mouse position and subtracting it from the current mouse position each frame.
	 *@returns A glm::vec2 containing the change in x and y coordinates of the mouse cursor since the last frame.
	 */
	static glm::vec2 GetMouseDelta();

	/**
	 *@brief Checks if the specified gamepad button is currently pressed for the given controller index, 
	 *and optionally consumes the input to prevent multiple press events from being registered the same frame.
	 *@param button The gamepad button to check for being pressed.
	 *@param controller The index of the controller to check for the button press (default is 0 for the first controller).
	 *@param consumeInput Whether to consume the input after checking for the press.
	 *@returns true if the button is currently pressed on the specified controller, false otherwise.
	 */
	static bool IsGamepadButtonPressed(GamepadButton button, uint8_t controller = 0,InputConsume consumeInput = CONSUME_INPUT_FALSE);

	/**
	 *@brief Checks if the specified gamepad button is currently held down (i.e. pressed for more than one frame) for the given controller index.
	 *@param button The gamepad button to check for being held.
	 *@param controller The index of the controller to check for the button hold (default is 0 for the first controller).
	 *@returns true if the button is currently held down on the specified controller, false otherwise.
	 */
	static bool IsGamepadButtonHeld(GamepadButton button, uint8_t controller = 0);

	/**
	 *
	 *@author Kal Ansah
	 */
	static bool IsControlPressed(std::variant<GamepadButton, KeyboardKey, MouseButton> control);

	/**
	 *
	 *@author Kal Ansah
	 */
	static bool IsControlHeld(std::variant<GamepadButton, KeyboardKey, MouseButton> control);

	/**
	 *@brief Gets the current value of the specified gamepad axis for the given controller index, 
	 *which is a float value typically in the range of -1.0 to 1.0 depending on the position of the stick or trigger.
	 *@param axis The gamepad axis to check for its current value.
	 *@param controller The index of the controller to check for the axis value (default is 0 for the first controller).
	 *@returns A float value representing the current position of the specified gamepad axis on the specified controller, in the range of -1.0 to 1.0.
	 */
	static float GetGamepadAxis(GamepadAxis axis, uint8_t controller = 0);

	/**
	 *@brief Hides the mouse cursor and locks it to the center of the window.
	 */
	static void HideAndLockCursor();

	/**
	 *@brief Shows the mouse cursor and unlocks it from the center of the window, allowing it to move freely.
	 */
	static void ShowAndUnlockCursor();

	/**
	 * @brief Gets the current dead zone values for the left and right sticks of the gamepad, which are used to determine the minimum input threshold for stick movement to be registered.
	 * @return returns a pair of float values representing the left and right stick dead zones, where the first value is the left stick dead zone and the second value is the right stick dead zone.
	 */
	static std::pair<float, float> GetControllerDeadZones();

	/**
	 * @brief Sets the dead zone values for the left and right sticks of the gamepad, which are used to determine the minimum input threshold for stick movement to be registered.
	 * @param leftDeadZone the new dead zone value for the left stick, which is a float in the range of 0.0 to 1.0 representing the percentage of the stick's range that should be considered a dead zone.
	 * @param rightDeadZone the new dead zone value for the right stick, which is a float in the range of 0.0 to 1.0 representing the percentage of the stick's range that should be considered a dead zone.
	 */
	static void SetControllerDeadZones(float leftDeadZone, float rightDeadZone);

	static void SetHandPose(glm::mat4 transform, size_t hand) {};
	static void SetGamepadState(const GamepadState& state);

private: // Private Functions

	// Not Going to comment the GLFW callback functions
	static void GLFWKeyCallback(GLFWwindow* window, const int key, const int scancode, const int action, const int mods);

	// Not Going to comment the GLFW callback functions
	static void GLFWMouseButtonCallback(GLFWwindow* window, const int button, const int action, const int mod);

	// Not Going to comment the GLFW callback functions
	static void GLFWJoystickCallBack(int joystickID, int action);

	/**
	 * @brief Updates the mouse delta value by calculating the difference between the current mouse position and the last mouse position,
	 * and then storing the current mouse position for the next frame's calculation.
	 */
	static void UpdateMouseDelta();

	/**
	 * @brief Updates the state of all connected gamepads by polling their button and axis states using GLFW functions, and storing the updated states in the m_gamepadStates map.
	 * This function is called each frame to ensure that the input system has the most up-to-date information on the state of all connected gamepads.
	 */
	static void UpdateGamepadStates();

	/**
	 * @brief Gets the singleton instance of the Input class, which is used to access the input system throughout the engine.
	 * @return The current singleton instance of the Input Class.
	 */
	static Input* GetInstance();

	/**
	 * @brief Initialises the input system by setting up the necessary GLFW callbacks for keyboard, mouse, and gamepad input, 
	 * and performing any other necessary setup for the input system to function properly.
	 * @return true if the initialization was successful, false otherwise.
	 */
	static bool Init();

	/**
	 *@brief Destroys the input system by cleaning up any resources used by the input system and
	 *resetting any necessary state to ensure that the input system can be safely re-initialized if needed.
	 */
	static void Destroy();

	/**
	 * @brief Updates the input system each frame by processing any new input events, updating the state of the mouse delta and gamepad states, and performing any other necessary per-frame updates for the input system.
	 * This function is called once per frame in the main engine loop to ensure that the input system is responsive and up-to-date with the latest input from the user.
	 */
	static void Update();

	/**
	 * @brief Ends the current frame for the input system by clearing any stored input events that should only be registered for a single frame (such as key presses and mouse button presses),
	 */
	static void EndFrame();

	/**
	 * @brief Reloads the input system's GLFW callbacks, which is necessary when the window is recreated (such as when toggling fullscreen mode) to ensure that the input system continues to receive input events properly.
	 * @return true if the callbacks were successfully reloaded, false otherwise.
	 */
	static bool ReloadCallbackBindings();

	/**
	 *@brief Toggles the window to fullscreen mode. This function just checks a key and then calls the graphics server's fullscreen toggle function.
	 */
	static void FullscreenToggle();

	// Defaulted Constructor and Destructor.
	Input() = default;
	~Input() = default;

private: // Private Member Variables
	
	// A pointer to the GLFW window, which is used to set up the necessary callbacks for input events and to query the state of the mouse cursor.
	GLFWwindow* m_window = nullptr;

	// A set to store the keyboard keys that were pressed in the current frame, which is used to check for key presses and to consume input when necessary.
	std::set<KeyboardKey> m_keyPressEvents;

	// A set to store the mouse buttons that were pressed in the current frame, which is used to check for button presses and to consume input when necessary.
	std::set<MouseButton> m_mousePressEvents;

	// A set to store the gamepad buttons that were pressed in the last frame, which is used to check for button presses and to consume input when necessary.
	std::set<std::pair<int, GamepadButton>> m_lastGamepadEvents;

	// A map to store the current state of each connected gamepad, where the key is the controller index and the value is a GamepadState struct containing the state of the buttons and axes on that gamepad.
	std::map<int, GamepadState> m_gamepadStates;

	// Variables to store the last mouse position for calculating mouse delta, which is updated each frame in the UpdateMouseDelta() function.
	double m_last_x = 0, m_last_y = 0;

	// Variables to store the dead zone values for the left and right sticks of the gamepad, which are used to determine the minimum input threshold for stick movement to be registered.
	float m_leftDeadZone = 0.1f, m_rightDeadZone = 0.1f;

	// A variable to store the calculated mouse delta value, which is updated each frame in the UpdateMouseDelta() function and can be accessed through the GetMouseDelta() function.
	 glm::vec2 m_difference = glm::vec2(0,0);
};
}