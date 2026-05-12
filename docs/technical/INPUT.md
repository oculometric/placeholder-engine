<style>
    t { color: #3aebc4ff }
    b { font-weight: inherit; color: #548efaff }
    y { color: #e6ffabff }
    g { color: #b3b3b3ff }
    struct {color: rgb(43, 255, 0)}
    enum {color: rgb(0, 255, 136)}
    macro{color: rgb(255, 0, 255)}
    type{color: rgb(255, 174, 0)}
    function{color: rgb(250, 100, 0)}
    public {color:rgb(143, 252, 176)}
    private {color:rgb(0, 75, 22)}
</style>

# <b>namespace</b>: PEngine; <b>class</b>: <t>Input</t>; <b>struct</b>: <struct>GamepadState</struct>; <b>enum</b>: <enum>KeyboardKey</enum>, <enum>MouseButton</enum>, <enum>GamepadButton</enum>, <enum>GamepadAxis</enum>, <enum>InputConsume</enum>

> Section Owner: Ryan Moakes, <m015485n@student.staffs.ac.uk> | First Created: 20/03/2026 Last Updated: 12/05/2026.
>
## Overview

The main **Input system** of the engine, which handles:

- *Mouse Movement*
- *Mouse Buttons*
- *Keyboard Input*
- *Controller (Gamepad) Input*
- *Controller (Gamepad) Movement*

Built off the back of GLFW using its various callbacks and functions.

 Closely resembling Unity's Input scripting system[^6].

 The main purpose of this system is to provide easy to code and implement input functions that game developers can use to quickly add input for various input mediums. <br>
The game developer can call the input class's static functions to quickly check for various input methods relatively quick.

See the sample code and class definitions below to see a further understanding of how and where the input system can be used.

## Class Definition

|Class|Meaning|
|-|-|
|<t>Input</t> <b>Class</b>|To handle and provide functions for anything pertaining to Mouse, Keyboard and Controller Input|

## Structs & Enums

|Structs & Enums|Meaning|
|-|-|
|<b>Struct</b> <struct>GamepadState</struct>|A struct to represent the state of a gamepad. Used to store the state of the buttons and axes on a gamepad.|
|<b>Enum</b> <enum>KeyboardKey</enum>|An enum class to represent the keys on the keyboard, which can be used to check for key presses and holds in the input system. Very similar to unity's KeyCode enum|
|<b>Enum</b> <enum>MouseButton</enum>|An enum class to represent the buttons on a mouse, which can be used to check for button presses and holds in the input system.|
|<b>Enum</b> <enum>GamepadButton</enum>|An enum class to represent the buttons on a gamepad, which includes the state of the buttons and axes on the gamepad.|
|<b>Enum</b> <enum>GamepadAxis</enum>|An enum class to represent the axes on a gamepad, which can be used to check for axis values in the input system.|
|<b>Enum</b> <enum>InputConsume</enum>|An enum class to represent whether an input should be consumed when checking for presses. This is used to prevent multiple press events from being registered when holding down a button or key.|

## Functions

|<public>Public</public> <t>Input</t> Functions|Job|
|-|-|
|<type>static bool</type> <function>IsKeyPressed</function>(<enum>KeyboardKey</enum> key, <enum>InputConsume</enum> consumeInput = <enum>CONSUME_INPUT_FALSE</enum>)|Checks if the specified keyboard key is currently pressed, and optionally consumes the input to prevent multiple press events from being registered the same frame.|
|<type>static bool</type> <function>IsKeyHeld</function>(<enum>KeyboardKey</enum> key)|Checks if the specified keyboard key is currently held down (i.e. pressed for more than one frame).|
|<type>static bool</type> <function>IsMousePressed</function>(<enum>MouseButton</enum> button, <enum>InputConsume</enum> consumeInput = <enum>CONSUME_INPUT_FALSE</enum>)|Checks if the specified mouse button is currently pressed, and optionally consumes the input to prevent multiple press events from being registered the same frame.|
|<type>static bool</type> <function>IsMouseHeld</function>(<enum>MouseButton</enum> button)|Checks if the specified mouse button is currently held down (i.e. pressed for more than one frame).|
|<type>static glm::vec2</type> <function>GetMousePosition</function>()|Gets the current position of the mouse cursor in screen coordinates, where (0,0) is the top-left corner of the window and (windowWidth, windowHeight) is the bottom-right corner.|
|<type>static glm::vec2</type> <function>GetMouseDelta</function>()|Gets the change in mouse position since the last frame, which can be used for mouse look and other mouse movement-based controls.|
|<type>static bool</type> <function>IsGamepadButtonPressed</function>(<enum>GamepadButton</enum> button, <type>uint8_t/type> controller = 0,<enum>InputConsume</enum> consumeInput = <enum>CONSUME_INPUT_FALSE</enum>)|Checks if the specified gamepad button is currently pressed for the given controller index, and optionally consumes the input to prevent multiple press events from being registered the same frame.|
|<type>static bool</type> <function>IsGamepadButtonHeld</function>(<enum>GamepadButton</enum> button, <type>uint8_t/type> controller = 0)|Checks if the specified gamepad button is currently held down (i.e. pressed for more than one frame) for the given controller index.|
|<type>static float</type> <function>GetGamepadAxis</function>(<enum>GamepadAxis</enum> axis, <type>uint8_t/type> controller = 0)|Gets the current value of the specified gamepad axis for the given controller index, which is a float value typically in the range of -1.0 to 1.0 depending on the position of the stick or trigger.|
|<type>static void</type> <function>HideAndLockCursor</function>()|Hides the mouse cursor and locks it to the center of the window.|
|<type>static void</type> <function>ShowAndUnlockCursor</function>()|Shows the mouse cursor and unlocks it from the center of the window, allowing it to move freely.|
|<type>static std::pair<float, float></type> <function>GetControllerDeadZones</function>()|Gets the current dead zone values for the left and right sticks of the gamepad, which are used to determine the minimum input threshold for stick movement to be registered.|
|<type>static void</type> <function>SetControllerDeadZones</function>()|Sets the dead zone values for the left and right sticks of the gamepad, which are used to determine the minimum input threshold for stick movement to be registered.|


|<private>Private</private> <t>Input</t> Functions|Job|
|-|-|
|<type>static void</type> <function>UpdateMouseDelta</function>()|Updates the mouse delta value by calculating the difference between the current mouse position and the last mouse position,|
|<type>static void</type> <function>UpdateGamepadStates</function>()|Updates the state of all connected gamepads by polling their button and axis states using GLFW functions, and storing the updated states in the m_gamepadStates map.This function is called each frame to ensure that the input system has the most up-to-date information on the state of all connected gamepads.|
|<type>static <t>Input*</t></type> <function>GetInstance</function>()|Gets the singleton instance of the Input class, which is used to access the input system throughout the engine.|
|<type>static bool</type> <function>Init</function>()|Initialises the input system by setting up the necessary GLFW callbacks for keyboard, mouse, and gamepad input, and performing any other necessary setup for the input system to function properly.|
|<type>static void</type> <function>Destroy</function>()|Destroys the input system by cleaning up any resources used by the input system and resetting any necessary state to ensure that the input system can be safely re-initialized if needed.|
|<type>static void</type> <function>Update</function>()|Updates the input system each frame by processing any new input events, updating the state of the mouse delta and gamepad states, and performing any other necessary per-frame updates for the input system.This function is called once per frame in the main engine loop to ensure that the input system is responsive and up-to-date with the latest input from the user.|
|<type>static void</type> <function>EndFrame</function>()|Ends the current frame for the input system by clearing any stored input events that should only be registered for a single frame (such as key presses and mouse button presses)|
|<type>static void</type> <function>ReloadCallbackBindings</function>()| Reloads the input system's GLFW callbacks, which is necessary when the window is recreated (such as when toggling fullscreen mode) to ensure that the input system continues to receive input events properly.|
|<type>static void</type> <function>FullscreenToggle</function>()|Toggles the window to fullscreen mode. This function just checks a key and then calls the graphics server's fullscreen toggle function.|


## Code Examples/Samples

See Below for some examples of main code snippets of how and where they are used:

### Init

```c++
bool Engine::InitEngineComponents()
{
	if (GetInstance() == nullptr)
	{
		std::cout << "Failed to create engine instance!" << '\n';
		return false;
	}

	if (!Logger::Init(true))
	{
		return false;
	}

	if (!Filesystem::Init())
	{
		return false;
	}

	if (!Filesystem::ImportDatabase("engine.pack"))
	{
		return false;
	}

	// If steamworks doesn't load we don't need to crash.
	if (LoadSteamworksAPI())
	{
		s_handler = new SteamCallbackHandler();
		LOG_SUCCESS("Steam API initialised.");
	}

	if (!RenderServer::Init())
	{
		return false;
	}

	if (!Input::Init()) 
	{
		return false; // return false if it does not init.
	}

// Further Init Code...
}
```

### Destroy

```c++
void Engine::Cleanup()
{
	s_instance->m_application->OnQuit();

	// must be before render server, otherwise we end up with GPU resources hanging around too late
	RenderServer::WaitIdle();

	AudioServer::ResetAudioQueue();

	// Clean the scene pointer
	s_instance->m_currentScene.reset();

	s_instance->m_application.reset();

	AudioServer::Destroy();

	Input::Destroy();

  // Further Destruction Code...
}
```

### IsKeyPressed & IsGamepadButtonPressed

```c++
// Put in a update loop
if (Input::IsKeyPressed(Input::KEY_ENTER) || Input::IsGamepadButtonPressed(Input::GAMEPAD_X)) // Can be used together
{
	if (Scene::GetCurrentScene() == test_scene)
	{
		Scene::SetCurrentScene(json_scene);

	}
	else
	{
		Scene::SetCurrentScene(test_scene);
	}

	AudioServer::GetDefaultEngineSound(AudioServer::Start)->Play();
}
```

### Mouse Delta & Show/Hide Cursor
```c++
	// Mouse & Keyboard Camera Controls
	constexpr float mouseSensitivity = 0.1f;
	constexpr float cameraMoveSpeed = 10.0f;

	glm::vec2 rotationVector{ 0, 0 };
	if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
	{
		Input::HideAndLockCursor(); // Hide the cursor and lock it so the player can move the mouse inside the window!
		glm::vec2 mouseVector = Input::GetMouseDelta(); // Use the mouse delta!
		rotationVector += glm::vec2{ -mouseVector.y, -mouseVector.x } *mouseSensitivity;
	}
	else
		Input::ShowAndUnlockCursor();
```

## Macros

|Macro Name|Definition|
|-|-|
|<macro>DELETE_COPY_AND_MOVE (</macro>name<macro>)</macro>|Macro used for deleting copy/move constructors/operators. Should be applied in all classes which are intended to be handled exclusively as pointers.|

## Input Class Structure Diagram

See below for a basic structure diagram that lists the different layers and where the input system is used at which layer. GLFW does a lot of work behind the scenes to provide most of the callbacks that the input gathers, so in some cases the callbacks don't have to go through the input update but rather get called when GLFW updates.

<p align="center">
  <img src="Input Class Structure Diagram.png" alt="Diagram of the Input Class"  width="600">
</p>

## Revisions/Updates

|Date|Description|
|-|-|
|\[05.03.26] Started Input Class|Created Input Singleton Class for future development.|
|\[09.03.26] Added PC Input|To be able to test development using the mouse and keyboard.|
|\[09.03.26] Added Single Press Controller Input|Stepping stone to create more controller input.|
|\[14.03.26] Input Tweaks|Optimized Input Class.|
|\[16.03.26] Finished Controller Input|For full controller functionality.|
|\[20.03.26] Added Mouse Movement / Delta |For camera movement with the mouse to better look around the scene more.|

## Reflective Writings

Developing the input system was an important step in making the engine usable for gameplay programming and testing. Early in development, I found that a lot of the team had no way to test some of the functionality that they were creating. To improve this, the system was designed into a centralised singleton-based input manager that exposed simple static helper functions for getting keyboard, mouse, and controller state. This approach was heavily inspired by the simplicity and usability of Unity’s input scripting system, particularly the ease of functions such as Input.GetKeyDown() and Input.GetMouseButton().[^6]

One of the earliest design challenges was deciding how input should persist between frames. GLFW itself provides callbacks and polling functions, but it does not directly provide higher-level concepts such as “pressed this frame” versus “held down”.[^1] To solve this, the system stores previous and current input states internally and compares them every frame during the Update() and EndFrame() stages. This allowed the implementation of functions such as IsKeyPressed() and IsKeyHeld() while still keeping the API straightforward for gameplay programmers.I looked into the some peoples approaches and how they were implementing their solutions, their GLFW input management helped shape this solution, particularly around separating single press states from continuous hold states.[^2] [^4]

Controller support introduced some amount of difficulty compared to keyboard and mouse input. GLFW exposes controller information through arrays of buttons and axis values rather than event callbacks, meaning the engine needed to continuously poll controller states every frame.[^3] The GamepadState struct was created to encapsulate this information in a cleaner and more maintainable format. During testing, one issue encountered was joystick drift caused by small analogue stick movements being detected even when untouched. This led to the implementation of configurable dead zones for controller axes, allowing developers to fine tune sensitivity and avoid unintended movement. The dead zone implementation significantly improved usability during testing and camera movement.[^5]

Overall, I found that the input system was one of the most bug-free and well maintained systems that I had created. I essentially created it and apart from one fix later down the line (that introduced me to input consumption issues) it worked pretty flawlessly and was easy to use!

## Relevant Sources

List of sources/materials used:

[^1]: [GLFW Input Guide](https://www.glfw.org/docs/3.3/input_guide.html)

[^2]: [Stack Overflow Post On GLFW Input](https://stackoverflow.com/questions/55573238/how-do-i-do-a-proper-input-class-in-glfw-for-a-game-engine)

[^3]: [GLFW Input Handling Function Defintions](https://www.glfw.org/docs/3.0/group__input.html)

[^4]: [GLFW User Input Tutorial](https://www.youtube.com/watch?v=VjnWSkRvUxE)

[^5]: [Full Featured Controller / Mouse / Keyboard Input in GLFW | Cross Platform Game Engine Development](https://www.youtube.com/watch?v=Ms9metbS2lU)

[^6]: [Unity Input Scripting System](https://docs.unity3d.com/6000.4/Documentation/ScriptReference/Input.GetKeyDown.html)