#include <PEngine.h>
#if !defined(XR_RENDERING)
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_vulkan.h>
#endif
#include <steamworks/public/steam/steam_api.h>

using namespace PEngine;

static Engine* s_instance = nullptr;


Engine* Engine::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Engine();
	}
	return s_instance;
}

class SteamCallbackHandler
{
private:
	STEAM_CALLBACK(SteamCallbackHandler, OnGameOverlayActivated, GameOverlayActivated_t);
};

static SteamCallbackHandler* handler;

void SteamCallbackHandler::OnGameOverlayActivated(GameOverlayActivated_t* callback)
{
	LOG_SUCCESS(callback->m_bActive ? "steam overlay active!" : "steam overlay inactive :(");
	Engine::SetPaused(callback->m_bActive);
}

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

	auto temp_appid = Filesystem::Load("res://steam_appid.txt");
	Filesystem::StoreToDisk("steam_appid.txt", temp_appid);
	if (!SteamAPI_Init())
	{
		LOG_ERROR("failed to initialise steamworks API!");
	}
	else
	{
		LOG_SUCCESS("you have " + std::to_string(SteamFriends()->GetFriendCount(k_EFriendFlagAll)) + " friends!");
		SteamFriends()->ClearRichPresence();
		SteamFriends()->SetRichPresence("steam_display", "this player is running PEngine!");
		handler = new SteamCallbackHandler();
	}

	if (!RenderServer::Init())
	{
		return false;
	}

	if (!Input::Init())
	{
		return false;
	}

	if (!AudioServer::Init())
	{
		return false;
	}

	if (!UILoader::Init())
	{
		return false;
	}

	s_instance->m_engineTimer = std::make_unique<Timer>();

	PEngine::Timer::SetProgramStartPoint();

	LOG_SUCCESS("Succeeded to Init Engine Components");

	return true;
}

void Engine::Run(const UpdateFunctions& functionsToUpdate)
{
	s_instance->m_running = true;

	s_instance->m_updateFunctions = functionsToUpdate;

	if (s_instance->m_updateFunctions.InitFunction) s_instance->m_updateFunctions.InitFunction();

	while (s_instance->m_running)
	{
		if (handler)
			SteamAPI_RunCallbacks();

		s_instance->GeneralUpdate();

		s_instance->PhysicsUpdate();

		s_instance->Render();

	}
}

std::shared_ptr<Scene> Engine::GetCurrentScene()
{
	return s_instance->m_currentScene;
}

void Engine::SetCurrentScene(std::shared_ptr<Scene> scene)
{
	s_instance->m_currentScene = scene;
}

void Engine::Quit()
{
	s_instance->m_running = false;
}

void Engine::Cleanup()
{
	// must be before render server, otherwise we end up with GPU resources hanging around too late
	RenderServer::WaitIdle();

	// Clean the scene pointer
	s_instance->m_currentScene.reset();

	AudioServer::Destroy();

	Input::Destroy();

	if (handler)
	{
		SteamAPI_Shutdown();
		delete handler;
		handler = nullptr;
	}

	RenderServer::Destroy();

	Filesystem::Destroy();

	UILoader::Destroy();

	Logger::Destroy(); // This last please

	if (s_instance) // The Engine Instance itself.
	{
		delete s_instance;
		s_instance = nullptr;
	}
}

void Engine::GeneralUpdate()
{
	// Put things that don't need to be in the physics loop here

	Input::Update();

	AudioServer::Update(GetCurrentScene()->GetSceneCameraTransform());

	UpdateDeltaTime();

	if (m_currentScene) m_currentScene->Update(static_cast<float>(GetDeltaTime()));

	for (const auto& generalUpdateFunction : m_updateFunctions.UpdateFunctions)
	{
		generalUpdateFunction();
	}

	for (const auto& lateUpdateFunction : m_updateFunctions.LateUpdateFunctions)
	{
		lateUpdateFunction();
	}

	Input::EndFrame();
}

void Engine::PhysicsUpdate()
{
	for (const auto& fixedUpdateFunction : m_updateFunctions.FixedUpdateFunctions)
	{
		fixedUpdateFunction();
	}
	// Put things that need to be physics ticked here
}

void Engine::Render()
{
#if !defined(XR_RENDERING)
	// draw imgui first
    ImGui_ImplVulkan_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

	if (ImGui::Begin("diagnostics", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		ImGui::LabelText("delta time", "%3fms", static_cast<float>(Engine::GetDeltaTime()) * 1000.0f);
		ImGui::LabelText("fps", "%4f", 1.0f / static_cast<float>(Engine::GetDeltaTime()));
		ImGui::Spacing();
		bool vsync_enabled = RenderServer::GetVsyncEnabled();
		if (ImGui::Checkbox("V-sync enabled", &vsync_enabled))
			RenderServer::SetVsyncEnabled(vsync_enabled);
		bool fullscreen_enabled = RenderServer::GetFullscreen();
		if (ImGui::Checkbox("fullscreen", &fullscreen_enabled))
		{
			RenderServer::SetFullscreen(fullscreen_enabled);
			m_needsReinitInput = true;
		}
		bool wireframe_enabled = RenderServer::GetDrawWireframe();
		if (ImGui::Checkbox("wireframe", &wireframe_enabled))
			RenderServer::SetDrawWireframe(wireframe_enabled);
	}
	ImGui::End();

	for (const auto& imGuiDrawFunction : m_updateFunctions.ImguiTestDrawFunctions)
	{
		imGuiDrawFunction();
	}

    ImGui::Render();
#endif

	RenderServer::RenderFrame();

	if (RenderServer::ShouldWindowClose())
	{
		Quit();
		LOG_SUCCESS("Window Close Detected!");
	}

	if (s_instance->m_needsReinitInput)
	{
		s_instance->m_needsReinitInput = false;
		Input::ReloadCallbackBindings();
	}
}

double Engine::GetDeltaTime()
{
	return s_instance->m_deltaTime;
}

void Engine::UpdateDeltaTime()
{
	m_engineTimer->EndTimer(); //end counting it when we get back around to this function

	m_deltaTime = m_engineTimer->GetTimeBetweenStartAndEnd();
	m_elapsedTime = m_engineTimer->GetTimeSinceProgramStartPoint();

	m_engineTimer->StartTimer(); //start counting time here gordon
}

