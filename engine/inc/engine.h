#pragma once
#include <common.h>
#include <entity.h>

namespace PEngine
{
	class Entity;
	class Scene;
	class Timer;
	class Engine
{

	friend class Input;
private:
	bool m_running = false;
	std::shared_ptr<Scene> m_currentScene;
	double m_deltaTime = 0.0f;
	double m_elapsedTime = 0.0f;
	double m_lastFrameTime = 0.0f;
	bool m_needsReinitInput = false;
	bool m_paused = false;

public:

	struct UpdateFunctions
	{
		std::function<void()> InitFunction;

		std::vector<std::function<void()>> UpdateFunctions;
		std::vector<std::function<void()>> LateUpdateFunctions;
		std::vector<std::function<void()>> FixedUpdateFunctions;

		std::vector <std::function<void()>> ImguiDebugDrawFunctions; 
	};

	DELETE_COPY_AND_MOVE(Engine);

	static Engine* GetInstance();

	static bool InitEngineComponents();

	static void Run(const UpdateFunctions& functionsToUpdate);


	static std::shared_ptr<Scene> GetCurrentScene();

	static void SetCurrentScene(const std::shared_ptr<Scene>& scene);

	static std::shared_ptr<Entity> GetEntityInCurrentScene(const std::string& objectName);
	static std::shared_ptr<Entity> GetEntityInChildren(const std::string& objectName, Hierarchy* parent);

	static std::shared_ptr<Scene> LoadSceneFromJson(const std::string& json_path);

	static bool GetPaused();

	static void SetPaused(bool paused);

	static void Cleanup();

	static void Quit();

	static double GetDeltaTime();

	static void OpenSteamVirtualKeyboard();

	static std::string GetSteamworksVirtualKeyboardInputText();

	static void SetSteamworksVirtualKeyboardInputText(std::string newVirtualKeyboardText);


private:
	Engine() = default;
	~Engine() = default;

	void GeneralUpdate();

	void PhysicsUpdate();

	void Render();

	void UpdateDeltaTime();

	void FullscreenToggle();

	static bool LoadSteamworksAPI();

	std::unique_ptr<Timer> m_engineTimer;

	UpdateFunctions m_updateFunctions;

	std::string m_steamworksVirtualKeyboardInput;

};

}
