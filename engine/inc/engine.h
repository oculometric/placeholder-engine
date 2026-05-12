#pragma once
#include <common.h>
#include <entity.h>
#include <variant>

/*=====================================================================================\
*                     Engine System Designed by Ryan Moakes, m015485n.                 *
*                            Note: Co-author Cassette Costen.				           *
*=====================================================================================*/

/**
 *@brief The Steam callback handler class, which is used to handle callbacks from the Steamworks API,
 *such as when the virtual keyboard is dismissed or when the overlay is activated. 
 *This class is used to update the engine's state based on these callbacks, such as updating the virtual keyboard input text or pausing the game when the overlay is activated.
 *@authors Ryan Moakes and Cassette Costen
 */
class SteamCallbackHandler;


struct GLFWimage;

namespace PEngine
{
// Forward declarations to avoid circular dependencies
class Entity;
class Scene;
class Timer;
class Application;

/**
 *@brief The main engine class, which manages the game loop, the current scene, and the application.
 *It also provides static functions for accessing the engine's state and functionality, such as getting the delta time and opening the Steam overlay.
 *All the main systems of the engine are accessed through this class, and it is responsible for initialising and updating these systems each frame.
 *Call Engine::InitEngineComponents and Engine::Cleanup at the appropriate times.
 *For the user all they need to do is create a subclass of Application and call Engine::Run with their application class as the template argument, 
 *@authors Ryan Moakes
 */
class Engine
{
	friend class Input;
	friend SteamCallbackHandler;
	friend class RenderServer;
	friend class Scene;


public: // Public Functions

	DELETE_COPY_AND_MOVE(Engine);

	/**
	 * @brief Get the current instance of the engine, which is a singleton object that manages the game loop and the current scene. 
	 * @return The current instance of the engine.
	 */
	static Engine* GetInstance();

	/**
	 * The initialisation function for the engine, which initializes all the necessary components of the engine, such as the rendering server, input system, and audio server.
	 * Call this first!
	 * @return true if the engine was successfully initialized, false otherwise.
	 */
	static bool InitEngineComponents();

	/**
	 * @brief Runs the main game loop of the engine, which updates the current scene and application each frame, and handles rendering and input.
	 * @tparam T The overriding application class, which must be a subclass of Application. 
	 * This is the class that contains the user's game logic and is where the user will implement their game.
	 */
	template<class T> static void Run();
	
	/**
	*@brief Gets whether the engine is currently paused.
	*@return A boolean value indicating whether the engine is currently paused (true) or not (false).
	*/
	static bool GetPaused();

	/**
	 * @brief Sets the paused state of the engine, which can be used to pause or unpause the game.
	 * @param paused A boolean value indicating whether to pause (true) or unpause (false) the engine.
	 */
	static void SetPaused(bool paused);

	/**
	 * @brief Shuts down the engine and cleans up all resources used by the engine, such as the rendering server, input system, and audio server.
	 * Call this Last!
	 */
	static void Cleanup();

	/**
	 * @brief Quits the engine by setting the running state to false, which will cause the main game loop to exit and the engine to shut down.
	 */
	static void Quit();

	/**
	 * @brief Gets the delta time for the current frame, which is the time that has passed since the last frame was rendered. This is used for time-based updates in the game logic.
	 * @return The delta time for the current frame, in seconds.
	 */
	static double GetDeltaTime();

	/**
	 * Tries to open the Steamworks virtual keyboard, which allows the user to input text using the Steam overlay. This can be used for text input in the engine, such as for UI elements or chat.
	 */
	static void OpenSteamVirtualKeyboard();

	/**
	 * @brief Opens the Steam overlay, which allows the user to access Steam features such as the friends list, achievements, and a web browser.
	 * @return true if the Steam overlay was successfully opened, false otherwise.
	 */
	static bool OpenSteamOverlay();

	/**
	 * @brief Gets the current text input from the Steamworks virtual keyboard, which is updated when the virtual keyboard is dismissed. This can be used to retrieve user input from the virtual keyboard for use in the engine.
	 * @return The current text input from the Steamworks virtual keyboard.
	 */
	static std::string GetSteamworksVirtualKeyboardInputText();

	/**
	 * @brief Gets whether the Debug axes are currently set to be shown in the engine, which can be used to toggle the visibility of the debug axes in the scene for debugging purposes.
	 * @return true if the Debug axes are currently set to be shown, false otherwise.
	 */
	static bool GetShowDebugAxes() { return GetInstance()->m_showAxes; }

	/**
	 *@brief Sets whether to show the Debug axes in the engine, which can be used to toggle the visibility of the debug axes in the scene for debugging purposes.
	 */
	static void SetShowDebugAxes(bool show) { GetInstance()->m_showAxes = show; }

	/**
	 * @brief Sets whether the ImGui interface is currently set to be shown in the engine, which can be used to toggle the visibility of the ImGui interface for debugging and development purposes.
	 */
	static void SetImGuiVisible(bool visible) { GetInstance()->m_showImGui = visible; }

	/**
	 * @brief Gets the type T from a std::variant, which is used to retrieve the application class from the variant that holds the application instance in the engine.
	 * @tparam T The application overridden class
	 * @return The application instance of type T retrieved from the variant.
	 */
	template<typename T, typename...VariantParams>
	static T GetTypeFromVariant(const std::variant<VariantParams...>& v)
	{
		return std::get<T>(v);
	}

private: // Private Functions

	/**
	 * @brief Runs the main game loop of the engine and application.
	 */
	void RunInternal();

	/**
	 * @brief A per frame update function that updates the current scene and application, and handles rendering and input. 
	 * This is called each frame in the main game loop to ensure that the engine is responsive and up-to-date with the latest game logic and user input.
	 */
	void GeneralUpdate();

	/**
	 * @brief A per frame update function that updates the physics simulation for the current scene.
	 */
	void PhysicsUpdate();

	/**
	 * @brief A per frame update function that handles rendering the current scene and application to the screen.
	 */
	void Render();

	/*
	 *@brief Updates the delta time for the current frame by calculating the time that has passed since the last frame was rendered, 
	 *and stores it in the m_deltaTime member variable for use in time-based updates in the game logic.
	 */
	void UpdateDeltaTime();

	/**
	 *@brief Tries to load the Steamworks API, which is necessary for using Steam features such as the virtual keyboard and overlay.
	 *This function checks if the Steamworks API is available and initialises it if it is.
	 *@return true if the Steamworks API was successfully loaded and initialised, false otherwise.
	 */
	static bool LoadSteamworksAPI();

	/**
	 * @brief Sets the current text input from the Steamworks virtual keyboard, which is updated when the virtual keyboard is dismissed.
	 * @param newVirtualKeyboardText The new text input from the Steamworks virtual keyboard to be set in the engine.
	 */
	static void SetSteamworksVirtualKeyboardInputText(const std::string& newVirtualKeyboardText);

	// Defaulted Constructor and Destructor.
	Engine() = default;
	~Engine() = default;

private: // Private Member Variables

	// A unique pointer to the engine's main timer, which is used to track the time that has passed since the engine was started and to calculate the delta time for each frame.
	std::unique_ptr<Timer> m_engineTimer;

	// A string to store the current text input from the Steamworks virtual keyboard, which is updated when the virtual keyboard is dismissed and can be retrieved for use in the engine.
	std::string m_steamworksVirtualKeyboardInput;

	// A boolean value to track whether the engine is currently running, which is used to control the main game loop and to determine when to shut down the engine.
	bool m_running = false;

	// A shared pointer to the current scene being rendered and updated in the engine, which is used to manage the game world and to update and render the entities in the scene.
	std::shared_ptr<Scene> m_currentScene;

	// The delta time for the current frame, which is the time that has passed since the last frame was rendered.
	double m_deltaTime = 0.0f;

	// The elapsed time since the engine was started, which is updated each frame and can be used for time-based updates in the game logic.
	double m_elapsedTime = 0.0f;

	// The time at which the last frame was rendered, which is used to calculate the delta time for the current frame.
	double m_lastFrameTime = 0.0f;

	// A boolean value to track if the engine needs to reinitialise the input system, 
	// which is set to true when the window is recreated (such as when toggling fullscreen mode) 
	// and is used to trigger the reinitialization of the input system in the next frame.
	bool m_needsReinitInput = false;

	// Okay figure it out.
	bool m_paused = false;

	// A shared pointer to the application instance, which is used to manage the user's game logic and to call the appropriate update functions in the application each frame.
	std::shared_ptr<Application> m_application;

	// A boolean value to track whether the debug axes are currently set to be shown in the engine.
	bool m_showAxes = false;

	// A boolean value to track whether the ImGui interface is currently set to be shown in the engine.
	bool m_showImGui = false;

};

template <class T>
inline void Engine::Run()
{
	static_assert(std::is_convertible_v<T*, Application*>, "Engine::Run can only be called with an Application subclass as the template argument.");
	GetInstance()->m_application = std::shared_ptr<Application>(reinterpret_cast<Application*>(new T()));
	GetInstance()->RunInternal();
}

}
