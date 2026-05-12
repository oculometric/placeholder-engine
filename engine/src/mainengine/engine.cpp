#include <PEngine.h>
#if !defined(XR_RENDERING)
#include <GLFW/glfw3.h>
#include <imgui/imgui.h>
#include <imgui/backends/imgui_impl_glfw.h>
#include <imgui/backends/imgui_impl_vulkan.h>
#endif
#include <fstream>
#include <json/json.hpp>
#include <application.h>

using json = nlohmann::json;

#include <steamworks/public/steam/steam_api.h>

class SteamCallbackHandler
{
private:
	STEAM_CALLBACK(SteamCallbackHandler, OnGameOverlayActivated, GameOverlayActivated_t);
	STEAM_CALLBACK(SteamCallbackHandler, KeyBoardDismissed, GamepadTextInputDismissed_t);

	std::vector<char> m_enteredText;
};

using namespace PEngine;

static Engine* s_instance = nullptr;

static SteamCallbackHandler* s_handler = nullptr;


void SteamCallbackHandler::OnGameOverlayActivated(GameOverlayActivated_t* callback)
{
	LOG_SUCCESS(callback->m_bActive ? "Steam Overlay Active!" : "Steam Overlay Inactive");
	Engine::SetPaused(callback->m_bActive);
}

void SteamCallbackHandler::KeyBoardDismissed(GamepadTextInputDismissed_t* callback)
{
	if (!callback->m_bSubmitted)
	{
		Engine::SetPaused(false);
		return;
	}

	m_enteredText.clear();
	m_enteredText.resize(SteamUtils()->GetEnteredGamepadTextLength());
	SteamUtils()->GetEnteredGamepadTextInput(m_enteredText.data(), static_cast<uint32>(m_enteredText.size()));

	std::string newText(m_enteredText.begin(),m_enteredText.end());

	Engine::GetSteamworksVirtualKeyboardInputText().clear();
	Engine::SetSteamworksVirtualKeyboardInputText(newText);
	Engine::SetPaused(false);

	LOG_SUCCESS("Steam Virtual Keyboard Input Received! Text: " + Engine::GetSteamworksVirtualKeyboardInputText());
}

bool Engine::OpenSteamOverlay()
{
	if (!s_handler)
	{
		LOG_WARNING("Steam is not Init! Cant Open Game Overlay");
		return false;
	}

	SteamFriends()->ActivateGameOverlayToWebPage("https://ryanlabs.my.canva.site/");
	return true;
}

// Have to open the engine through steam (and in big picture or steamdeck) and then this will work
void Engine::OpenSteamVirtualKeyboard()
{
	if (!s_handler)
	{
		LOG_WARNING("Steam is not Init! Cant Open Virtual Keyboard");
		return;
	}

	//RenderServer::WaitIdle();
	if (SteamUtils()->IsSteamRunningOnSteamDeck() || SteamUtils()->IsSteamInBigPictureMode())
	{
		Engine::SetPaused(true);
		if (!SteamUtils()->ShowGamepadTextInput(k_EGamepadTextInputModeNormal, k_EGamepadTextInputLineModeSingleLine, "Enter a Test String", 32, "Test String Here!"))
		{
			LOG_WARNING("Something is Wrong with the steam virtual keyboard!");
		}
	}
	else
	{
		LOG_WARNING("Unable to open Steam Virtual Keyboard! Please be in big picture mode or be on a steamdeck. (and open the engine through Steam)");
	}
}

std::string Engine::GetSteamworksVirtualKeyboardInputText()
{
	return GetInstance()->m_steamworksVirtualKeyboardInput;
}

void Engine::SetSteamworksVirtualKeyboardInputText(const std::string& newVirtualKeyboardText)
{
	GetInstance()->m_steamworksVirtualKeyboardInput = newVirtualKeyboardText;
}

bool Engine::LoadSteamworksAPI()
{
	auto temp_appid = Filesystem::Load("res://steam_appid.txt");
	Filesystem::StoreToDisk("steam_appid.txt", temp_appid);

	if (!SteamAPI_Init())
	{
		LOG_ERROR("Failed to initialise steamworks API! Try opening/signing into steam");
		return false;
	}

	//LOG_SUCCESS("you have " + std::to_string(SteamFriends()->GetFriendCount(k_EFriendFlagAll)) + " friends!");
	SteamFriends()->ClearRichPresence();
	SteamFriends()->SetRichPresence("steam_display", "This player is running PEngine!");
	SteamInput()->Init(true);

	return true;
}

Engine* Engine::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new Engine();
	}
	return s_instance;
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

	if (!IconTranslator::Init())
	{
		return false;
	}


#if defined(XR_RENDERING)
	IconTranslator::SetControllerType(IconTranslator::ControllerType::STEAMDECK);
#else
	IconTranslator::SetControllerType(IconTranslator::ControllerType::KEYBOARD);
#endif

	if (s_handler)
	{
		if (SteamUtils()->IsSteamRunningOnSteamDeck() || SteamUtils()->IsSteamInBigPictureMode())
		{
			RenderServer::SetFullscreen(true);
			IconTranslator::SetControllerType(IconTranslator::ControllerType::STEAMDECK);
		}
	}


	LOG_SUCCESS("Succeeded to Init Engine Components");

	return true;
}

void Engine::RunInternal()
{
	m_running = true;
	m_application->Awake();

	while (m_running)
	{
		if (s_handler) SteamAPI_RunCallbacks();
		GeneralUpdate();
		PhysicsUpdate();
		Render();
	}
}


void Engine::Quit()
{
	GetInstance()->m_running = false;
}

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

	if (s_handler)
	{
		SteamInput()->Shutdown();
		SteamAPI_Shutdown();
		delete s_handler;
		s_handler = nullptr;
	}

	UILoader::Destroy();

	RenderServer::Destroy();

	Filesystem::Destroy();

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

	AudioServer::Update(Scene::GetCurrentScene()->GetSceneCameraTransform());

	UpdateDeltaTime();

	if (m_currentScene) m_currentScene->Update(static_cast<float>(GetDeltaTime()));

	m_application->Update();

	m_application->LateUpdate();

	Input::EndFrame();
}

void Engine::PhysicsUpdate()
{
	m_application->FixedUpdate();
	// Put things that need to be physics ticked here
}
void Engine::SetPaused(bool paused)
{
	GetInstance()->m_paused = paused;
}

bool Engine::GetPaused()
{
	 return GetInstance()->m_paused;
}

void Engine::Render()
{
#if !defined(XR_RENDERING)
	// draw imgui first
	if (m_showImGui)
	{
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
			}
			bool wireframe_enabled = RenderServer::GetDrawWireframe();
			if (ImGui::Checkbox("wireframe", &wireframe_enabled))
				RenderServer::SetDrawWireframe(wireframe_enabled);
		}
		ImGui::End();

		m_application->ImGuiDebugDraw();

		ImGui::Render();
	}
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