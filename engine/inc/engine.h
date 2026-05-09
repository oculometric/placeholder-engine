#pragma once
#include <common.h>
#include <entity.h>
#include <variant>

class SteamCallbackHandler;

namespace PEngine
{

class Entity;
class Scene;
class Timer;
class Application;

class Engine
{
	friend class Input;
	friend SteamCallbackHandler;
	friend class RenderServer;
private:
	bool m_running = false;
	std::shared_ptr<Scene> m_currentScene;
	double m_deltaTime = 0.0f;
	double m_elapsedTime = 0.0f;
	double m_lastFrameTime = 0.0f;
	bool m_needsReinitInput = false;
	bool m_paused = false;
	std::shared_ptr<Application> m_application;
	bool m_showAxes = false;
	bool m_showImGui = false;

public:
	DELETE_COPY_AND_MOVE(Engine);

	static Engine* GetInstance();

	static bool InitEngineComponents();

	template<class T> static void Run();

	static std::shared_ptr<Scene> GetCurrentScene();

	static void SetCurrentScene(const std::shared_ptr<Scene>& scene);

	static std::shared_ptr<Entity> GetEntityInCurrentScene(const std::string& objectName);
	static std::weak_ptr<Entity> GetEntityInChildren(const std::string& objectName, Hierarchy* parent);

	static std::shared_ptr<Scene> LoadSceneFromJson(const std::string& json_path);

	static bool GetPaused();

	static void SetPaused(bool paused);

	static void Cleanup();

	static void Quit();

	static double GetDeltaTime();

	static void OpenSteamVirtualKeyboard();

	static bool OpenSteamOverlay();

	static std::string GetSteamworksVirtualKeyboardInputText();

	static bool GetShowDebugAxes() { return GetInstance()->m_showAxes; }
	static void SetShowDebugAxes(bool show) { GetInstance()->m_showAxes = show; }

	static void SetImGuiVisible(bool visible) { GetInstance()->m_showImGui = visible; }
	
	template<typename T, typename...VariantParams>
	static T GetTypeFromVariant(const std::variant<VariantParams...>& v)
	{
		return std::get<T>(v);
	}

private:
	Engine() = default;
	~Engine() = default;

	void RunInternal();

	void GeneralUpdate();

	void PhysicsUpdate();

	void Render();

	void UpdateDeltaTime();

	void FullscreenToggle();

	static bool LoadSteamworksAPI();

	static void SetSteamworksVirtualKeyboardInputText(const std::string& newVirtualKeyboardText);

	std::unique_ptr<Timer> m_engineTimer;

	std::string m_steamworksVirtualKeyboardInput;


};

template <class T>
inline void Engine::Run()
{
	static_assert(std::is_convertible_v<T*, Application*>, "Engine::Run can only be called with an Application subclass as the template argument.");
	GetInstance()->m_application = std::shared_ptr<Application>(reinterpret_cast<Application*>(new T()));
	GetInstance()->RunInternal();
}

}
