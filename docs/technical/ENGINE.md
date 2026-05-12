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

# <b>namespace</b>: PEngine; <b>class</b>: <t>Engine</t>, <t>SteamCallbackHandler</t>;

> Section Owner: Ryan Moakes, m015485n@student.staffs.ac.uk | First Created: 20/03/2026 Last Updated: 12/05/2026.

## Overview

Functionality Overview - This should be a brief explanation of what the component does.

## Class Definition

|Class|Meaning|
|-|-|
|<t>Engine</t> <b>Class</b>|The main engine class, which manages the game loop, the current scene, and the application. It also provides static functions for accessing the engine's state and functionality, such as getting the delta time and opening the Steam overlay. All the main systems of the engine are accessed through this class, and it is responsible for initialising and updating these systems each frame. Call Engine::InitEngineComponents and Engine::Cleanup at the appropriate times. For the user all they need to do is create a subclass of Application and call Engine::Run with their application class as the template argument.|
|<t>SteamCallbackHandler</t> <b>Class</b>|The Steam callback handler class, which is used to handle callbacks from the Steamworks API,such as when the virtual keyboard is dismissed or when the overlay is activated. This class is used to update the engine's state based on these callbacks, such as updating the virtual keyboard input text or pausing the game when the overlay is activated.|

## Functions

### Engine

|<public>Public</public> <t>Engine</t> Functions|Job|
|-|-|
|<type>static <t>Engine</t>*</type> <function>GetInstance</function>()|Gets the current instance of the engine, which is a singleton object that manages the game loop and the current scene.|
|<type>static bool</type> <function>InitEngineComponents</function>()|Initialises all necessary components of the engine, such as the rendering server, input system, and audio server. Call this first!|
|<type>template<class T> static void</type> <function>Run</function>()|Runs the main game loop of the engine, which updates the current scene and application each frame, and handles rendering and input.|
|<type>static bool</type> <function>GetPaused</function>()|Gets whether the engine is currently paused.|
|<type>static void</type> <function>SetPaused</function>(<type>bool</type> paused)|Sets the paused state of the engine, which can be used to pause or unpause the game.|
|<type>static void</type> <function>Cleanup</function>()|Shuts down the engine and cleans up all resources used by the engine. Call this last!|
|<type>static void</type> <function>Quit</function>()|Quits the engine by setting the running state to false, which will cause the main game loop to exit.|
|<type>static double</type> <function>GetDeltaTime</function>()|Gets the delta time for the current frame, in seconds, which is used for time-based updates in the game logic.|
|<type>static void</type> <function>OpenSteamVirtualKeyboard</function>()|Tries to open the Steamworks virtual keyboard, which allows the user to input text using the Steam overlay.|
|<type>static bool</type> <function>OpenSteamOverlay</function>()|Opens the Steam overlay, which allows the user to access Steam features such as the friends list and achievements.|
|<type>static std::string</type> <function>GetSteamworksVirtualKeyboardInputText</function>()|Gets the current text input from the Steamworks virtual keyboard, which is updated when the virtual keyboard is dismissed.|
|<type>static bool</type> <function>GetShowDebugAxes</function>()|Gets whether the Debug axes are currently set to be shown in the engine for debugging purposes.|
|<type>static void</type> <function>SetShowDebugAxes</function>(<type>bool</type> show)|Sets whether to show the Debug axes in the engine for debugging purposes.|
|<type>static void</type> <function>SetImGuiVisible</function>(<type>bool</type> visible)|Sets whether the ImGui interface is currently set to be shown for debugging and development purposes.|
|<type>template<typename T, typename...VariantParams> static T</type> <function>GetTypeFromVariant</function>(<type>const std::variant<VariantParams...>&</type> v)|Gets the type T from a std::variant, which is used to retrieve the application class from the variant that holds the application instance.|
|<type>static void</type> <function>ExampleFunction</function>()|Static functions listed first|


|<private>Private</private> <t>Engine</t> Functions|Job|
|-|-|
|<type>void</type> <function>RunInternal</function>()|Runs the main game loop of the engine and application.|
|<type>void</type> <function>GeneralUpdate</function>()|A per frame update function that updates the current scene and application, and handles rendering and input.|
|<type>void</type> <function>PhysicsUpdate</function>()|A per frame update function that updates the physics simulation for the current scene.|
|<type>void</type> <function>Render</function>()|A per frame update function that handles rendering the current scene and application to the screen.|
|<type>void</type> <function>UpdateDeltaTime</function>()|Updates the delta time for the current frame by calculating the time that has passed since the last frame was rendered.|
|<type>static bool</type> <function>LoadSteamworksAPI</function>()|Tries to load the Steamworks API, which is necessary for using Steam features such as the virtual keyboard and overlay.|
|<type>static void</type> <function>SetSteamworksVirtualKeyboardInputText</function>(<type>const std::string&</type> newVirtualKeyboardText)|Sets the current text input from the Steamworks virtual keyboard, which is updated when the virtual keyboard is dismissed.|


### SteamCallbackHandler

|<public>Public</public> <t>Input</t> Functions|Job|
|-|-|
|<type>void</type> <function>OnGameOverlayActivated</function>(<type>GameOverlayActivated_t*</type> callback)|Called when the steam overlay is activated, sets the engine to be paused, unpauses when the overlay is dismissed|
|<type>void</type> <function>KeyBoardDismissed</function>(<type>GamepadTextInputDismissed_t*</type> callback)|Called when the steam virtual keyboard is dismissed. If the user wrote a message a string is pushed back into the engine.|

## Code Examples/Samples
See Below for some examples of main code snippets of how and where they are used:

### Update Functions

```c++
void Engine::GeneralUpdate()
{
	// Put things that don't need to be in the physics loop here

	Input::Update();

	AudioServer::Update(Scene::GetCurrentScene()->GetSceneCameraTransform());

	UpdateDeltaTime();

	if (m_currentScene) m_currentScene->Update(static_cast<float>(GetDeltaTime()));

	m_application->Update();

	m_application->LateUpdate();

	Input::EndFrame();
}
```
```c++
void Engine::PhysicsUpdate()
{
	m_application->FixedUpdate();
	// Put things that need to be physics ticked here
}
```
## Macros

|Macro Name|Definition|
|-|-|
|<macro>DELETE_COPY_AND_MOVE (</macro>name<macro>)</macro>|Macro used for deleting copy/move constructors/operators. Should be applied in all classes which are intended to be handled exclusively as pointers.|
|<macro>STEAM_CALLBACK (</macro><t>SteamCallbackHandler</t>,Function,Enum,<macro>)</macro>|Declares a callback member function plus a helper member variable which registers the callback on object creation and unregisters on destruction.|

## Engine Class Structure Diagram

See below for a basic structure diagram that lists the different layers and where the engine is used at which layer:

<p align="center">
  <img src="Engine Class Structure Diagram.png" alt="Diagram of the Engine Class" width="600">
</p>

## Revisions/Updates

|Revision|Description|
|-|-|
|\[05.03.26] Basic Framework with Kal|Constructed the initial engine architecture so that other engine developers can start to build around the engine class.|
|\[09.03.26] Delta Time implementation using Kyles Timer Class|Making a fixed time step so that physics and a whole lot of other stuff can happen.|
|\[16.04.26] Engine.cpp clean up|Cleaned up some rough and hard to read code to allow more efficient coding for everyone in the long run.|
|\[19.04.26] Basic Json Scene Parsing|Worked on basic json scene parsing so we do not need to recompile the engine each time the scene changes.|
|\[20.04.26] Moved Scene reading function out of Engine Class|I moved the scene function that were building up in the engine class to be statically called functions as part of the scene class as it makes more sense.|
|\[20.04.26] Steamworks Integration with Cassette|Worked on integrating steamworks for the steamdeck port.|
|\[25.04.26] Steamworks Virtual Keyboard|Worked on integrating steamworks virtual keyboard for the steamdeck port.|
|\[25.04.26] Steamworks screenshots|Worked on integrating steamworks screenshots.|
|\[28.04.26] Steamworks screenshots removed|Removed support for steamworks screenshots, couldn't replicate cross platform functionality.|

## Reflective Writings

Developing the "main" Engine class was fun, particularly in seeing how the starting architecture allowed other developers to build around the core framework as it evolved throughout the term. The initial design proved enough to accommodate adaptation and extension without major refactoring.

A significant portion of my architectural decisions were informed by The Cherno's[^1] approach to game engine design. His videos provided a foundation for understanding how to structure a main game loop, manage delta time, and organize engine subsystems as distinct components that could be initialized and updated independently. This influence is clear in the clean separation between RunInternal, GeneralUpdate, PhysicsUpdate, and Render functions.

The Steamworks integration was not "that" challenging. While I am happy with the implementation of the overlay and virtual keyboard functionality, there were issues that would have benefited from additional time. The cross-platform nature of Steamworks API introduced unexpected edge cases, more time to look into these issues would have been ideal. The decision to remove screenshot functionality after discovering cross-platform inconsistencies was one of these issues.

The engine pause system remains feature that requires further work. Currently, it sets the pause state but does not do anything to any other system. A complete implementation would require synchronizing the pause state with the physics system and other time-dependent systems.

Overall, I am happy with the foundational layout and how naturally the design adapted throughout development. Minor touchups would further polish the system, such as the pause functionality and the further work on the Steamworks integration. 

## Relevant Sources

List of sources/materials used:

[^1]: [The Cherno](https://www.youtube.com/@TheCherno)


