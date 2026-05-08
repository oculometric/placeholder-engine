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

	SteamFriends()->ActivateGameOverlay("Friends");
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
	IconTranslator::SetControllerType(IconTranslator::ControllerType::VR);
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

std::shared_ptr<Scene> Engine::GetCurrentScene()
{
	return GetInstance()->m_currentScene;
}

std::shared_ptr<Entity> Engine::GetEntityInCurrentScene(const std::string& objectName)
{
	std::weak_ptr<Entity> foundEntity;
	if (GetCurrentScene() == nullptr)
	{
		LOG_ERROR("No current scene to get entity from!");
		return nullptr;
	}

	for (auto& entity : GetCurrentScene()->m_rootEntities)
	{

		if (entity->GetEntityName() == objectName)
		{
			foundEntity = entity;
		}
		else
		{
			foundEntity = GetEntityInChildren(objectName, entity->GetComponent<Hierarchy>());
		}

		//if the pointer is valid, then an entity has been found
		if (foundEntity.lock())
		{
			break;
		}
	}

	if (!foundEntity.lock())
	{
		LOG_ERROR("No entity with the name: " + objectName + " was found in the current scene!");
		return nullptr;
	}

	return foundEntity.lock();
}


std::weak_ptr<Entity> PEngine::Engine::GetEntityInChildren(const std::string& objectName, Hierarchy* parent)
{
	std::weak_ptr<Entity> foundChild;
	if (parent)
	{
		for (std::shared_ptr<Entity> child : parent->GetChildren())
		{
			if (child->GetEntityName() == objectName)
			{
				foundChild = child;
				break;
			}
			else
			{
				foundChild = GetEntityInChildren(objectName, child->GetComponent<Hierarchy>());
			}


		}

	}

	return foundChild;
}

std::shared_ptr<Scene> Engine::LoadSceneFromJson(const std::string& json_path)
{
	std::shared_ptr<Scene> loadedScene = std::make_shared<Scene>();

	std::vector<uint8_t> jsonFile = Filesystem::Load(json_path);

	if (jsonFile.empty())
	{
		LOG_ERROR("The Scene Json File is empty!");
		return nullptr;
	}

	json data = json::parse(jsonFile);

	if (data["scene"]["objects"].empty())
	{
		LOG_WARNING("The Scene Json File contains no objects!");
		return nullptr;
	}

	int objectsSize = static_cast<int>(data["scene"]["objects"].size());

	for (int i = 0; i < objectsSize; ++i)
	{
		std::string objectName = data["scene"]["objects"][i]["object name"].get<std::string>();

		if (objectName.empty())
		{
			LOG_WARNING("An object in the scene json file has an empty name! It is sad :(");
			objectName = "Unnamed Object " + std::to_string(i);
		}

		glm::vec3 objectPosition =
		{
			data["scene"]["objects"][i]["position"][0].get<float>(),
			data["scene"]["objects"][i]["position"][1].get<float>(),
			data["scene"]["objects"][i]["position"][2].get<float>()
		};

		glm::vec3 objectRotation =
		{
			data["scene"]["objects"][i]["rotation"][0].get<float>(),
			data["scene"]["objects"][i]["rotation"][1].get<float>(),
			data["scene"]["objects"][i]["rotation"][2].get<float>()
		};

		glm::vec3 objectScale =
		{
			data["scene"]["objects"][i]["scale"][0].get<float>(),
			data["scene"]["objects"][i]["scale"][1].get<float>(),
			data["scene"]["objects"][i]["scale"][2].get<float>()
		};

		std::shared_ptr<Entity> object = loadedScene->AddEntity();
		object->SetEntityName(objectName);
		object->GetComponent<Transform>()->SetLocalPosition(objectPosition);
		object->GetComponent<Transform>()->SetLocalOrientationEuler(objectRotation);
		object->GetComponent<Transform>()->SetLocalScale(objectScale);

		if (data["scene"]["objects"][i]["components"]["mesh renderer component"].get<bool>() == true)
		{
			auto mesh_component = object->AddComponent<MeshRendererComponent>();
			std::string texturePath = data["scene"]["objects"][i]["texture"].get<std::string>();

			if (texturePath.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a texture path! Using fallback texture.");
				texturePath = "res://textures/MissingTexture.png";
			}

			bool textureFilter = data["scene"]["objects"][i]["texture filtering"].get<bool>();

			std::string meshPath = data["scene"]["objects"][i]["mesh"].get<std::string>();

			if (meshPath.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a mesh path! Using fallback mesh.");
				meshPath = "res://models/MissingMesh.obj";

			}
			std::string pixelShader = data["scene"]["objects"][i]["pixel shader"].get<std::string>();

			if (pixelShader.empty())
			{
				LOG_WARNING("Mesh Renderer Component on object '" + objectName + "' is missing a pixel shader path! Using fallback shader.");
				pixelShader = "res://shaders/psx";
			}

			bool backFaceCulling = data["scene"]["objects"][i]["backface culling"].get<bool>();
			bool drawWireFrame = data["scene"]["objects"][i]["draw wireframe"].get<bool>();
			bool depthWriteEnable = data["scene"]["objects"][i]["depth write enable"].get<bool>();
			bool depthTestEnable = data["scene"]["objects"][i]["depth test enable"].get<bool>();
			auto psx_shader = std::make_shared<Shader>(pixelShader, sizeof(glm::vec3), 1);
			auto obj_material = std::make_shared<Material>(psx_shader, backFaceCulling, drawWireFrame, depthWriteEnable, depthTestEnable);
			auto obj_mesh = Mesh::LoadOBJ(meshPath);
			auto obj_texture = Texture::LoadImage(texturePath);


			obj_texture->SetFiltering(textureFilter);

			obj_material->GetUniforms()->SetTexture(1, obj_texture);

			mesh_component->SetMaterial(obj_material);
			mesh_component->SetMesh(obj_mesh);
		}

		if (data["scene"]["objects"][i]["components"]["camera component"].get<bool>() == true)
		{
			object->AddComponent<CameraComponent>();
			object->GetComponent<CameraComponent>()->m_fov = data["scene"]["objects"][i]["fov"].get<float>();
			object->GetComponent<CameraComponent>()->m_nearClip = data["scene"]["objects"][i]["near clip"].get<float>();
			object->GetComponent<CameraComponent>()->m_farClip = data["scene"]["objects"][i]["far clip"].get<float>();

		}

		if (data["scene"]["objects"][i]["components"]["audio component"].get<bool>() == true)
		{
			auto audio_component = object->AddComponent<AudioComponent>();
			std::string audioPath = data["scene"]["objects"][i]["audio wav"].get<std::string>();

			if (audioPath.empty())
			{
				LOG_WARNING("Audio Component on object '" + objectName + "' is missing an audio path! Using fallback audio.");
				audioPath = "res://audio/MissingAudio.wav";
			}

			auto soundMap = AudioServer::GetSoundMap();

			if (auto it = soundMap.find(audioPath); it != soundMap.end()) // multi-lined if statement :fire:
			{
			    audio_component->SetAudioClip(AudioServer::GetDefaultEngineSound(it->second));
			}
			else
			{
			    audio_component->SetAudioClip(audioPath);
			}

			audio_component->PlayOnAwake(data["scene"]["objects"][i]["play on awake"].get<bool>());
			audio_component->Spatial(data["scene"]["objects"][i]["spatial audio"].get<bool>());
			audio_component->SetMaxSpatialDistance(data["scene"]["objects"][i]["max spatial audio distance"].get<float>());
			audio_component->Loop(data["scene"]["objects"][i]["loop"].get<bool>());
			audio_component->SetPitchMultipler(data["scene"]["objects"][i]["pitch multiplier"].get<float>());
			audio_component->SetVolumeMultipler(data["scene"]["objects"][i]["volume multiplier"].get<float>());

		}

	}

	return loadedScene;
}



void Engine::SetCurrentScene(const std::shared_ptr<Scene>& scene)
{
	RenderServer::WaitIdle();
	AudioServer::ResetAudioQueue();
	GetInstance()->m_currentScene = scene;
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

	AudioServer::Update(GetCurrentScene()->GetSceneCameraTransform());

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