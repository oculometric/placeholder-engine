#include <PEngine.h>

#include <imgui/imgui.h>

using namespace PEngine;

class DemoGame;

static DemoGame* game;

static std::shared_ptr <Entity> collision_object;

static std::shared_ptr <Entity> test_object;

static std::shared_ptr <Entity> audio_Test_Object;

static std::shared_ptr <Entity> force_object;


//static std::shared_ptr <Entity> ui_object;
//
//static std::shared_ptr<TextComponent> text_component;
static std::shared_ptr<TextComponent> paused_component;
//static std::shared_ptr<OutlineComponent> outline_component;
static std::shared_ptr<AudioComponent> audio_component;
static std::shared_ptr<AudioComponent> play_on_awake_audio;
//static std::shared_ptr<BoxTransformComponent> box_component;
//static std::shared_ptr<ImageComponent> image_component;
//static std::shared_ptr<ButtonComponent> button_component;
//static BoxTransformComponent* image_box_component;

//void TestChangeText(const Event<ButtonEventTypes>& event)
//{
//	button_component->GetTargetImage()->SetSize(button_component->GetTargetImage()->GetSize() * 2);
//	/*time_t timestamp = time(NULL);
//	std::string time = std::string(std::ctime(&timestamp));
//	text_component->SetText(time);*/
//}
//
//void TestEvent(const Event<ButtonEventTypes>& event)
//{
//	button_component->GetTargetImage()->SetSize(button_component->GetTargetImage()->GetSize() / 2);
//	/*time_t timestamp = time(NULL);
//	std::string time = std::string(std::ctime(&timestamp));
//	text_component->SetText(time);*/
//}

	std::shared_ptr<Scene> test_scene;
	std::shared_ptr<Scene> json_scene;

	std::shared_ptr<Entity> test_object;

	std::shared_ptr<Entity> audio_Test_Object;

	std::shared_ptr<Entity> force_object;

	std::shared_ptr<Entity> ui_object;

	std::shared_ptr<TextComponent> text_component;
	std::shared_ptr<TextComponent> paused_component;
	std::shared_ptr<OutlineComponent> outline_component;
	std::shared_ptr<AudioComponent> audio_component;
	std::shared_ptr<AudioComponent> play_on_awake_audio;
	std::shared_ptr<BoxTransformComponent> box_component;
	std::shared_ptr<ImageComponent> image_component;
	std::shared_ptr<ButtonComponent> button_component;
	BoxTransformComponent* image_box_component;

	void Awake() override
	{
		game = this;

	//if (Input::IsGamepadButtonPressed(Input::GAMEPAD_X) || Input::IsKeyPressed((Input::KEY_ENTER)))
	//{
	//	ButtonEvent event(ButtonEventTypes::OTHER_CLICKED, ""); //normally you'd just pre-create the event on start and call the same one (since it's just basically a tag)
	//	button_component->GetDispatcher()->TriggerEvent(event);
	//}

		json_scene = Engine::LoadSceneFromJson("res://json/TestingScene.json");

		// create a scene
		test_scene = std::make_shared<Scene>();
		// create an entity
		test_object = test_scene->AddEntity();
		// give it a mesh renderer comp
		{ // putting this in an enclosed scope means that the asha_material etc don't hang around
			auto mesh_component = test_object->AddComponent<MeshRendererComponent>();

			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto asha_material = std::make_shared<Material>(psx_shader, false, false, true, true);
			auto asha_mesh = Mesh::LoadOBJ("res://models/asha.obj");
			auto asha_texture = Texture::LoadImage("res://textures/asha.png");
			asha_texture->SetFiltering(false);
			asha_material->GetUniforms()->SetTexture(1, asha_texture);

			mesh_component->SetMaterial(asha_material);
			mesh_component->SetMesh(asha_mesh);

			auto particle = test_object->AddComponent<ParticleComponent>();
			particle->SetOffset(glm::vec3(0, 0, 0.9));


			play_on_awake_audio = test_object->AddComponent<AudioComponent>();
			play_on_awake_audio->SetAudioClip(AudioServer::GetDefaultEngineSound(AudioServer::Start));
			play_on_awake_audio->PlayOnAwake(true);

		}

		{
			audio_Test_Object = test_scene->AddEntity();
			audio_Test_Object->SetEntityName("Audio Cube");
			audio_Test_Object->GetComponent<Transform>()->SetPosition({ -2,5,0 });
			auto mesh_component = audio_Test_Object->AddComponent<MeshRendererComponent>();
			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto cube_material = std::make_shared<Material>(psx_shader, true, false, true, true);
			auto cube_mesh = Mesh::LoadOBJ("res://models/cube.obj");
			auto cube_texture = Texture::LoadImage("res://textures/albedo_textures/test_albedo.png");
			cube_texture->SetFiltering(false);
			cube_material->GetUniforms()->SetTexture(1, cube_texture);
			mesh_component->SetMaterial(cube_material);
			mesh_component->SetMesh(cube_mesh);
			audio_component = audio_Test_Object->AddComponent<AudioComponent>();
			audio_component->SetAudioClip("res://audio/PianoTestSound.wav");
		}

		// FIXME: there should definitely be a scene->Start() function, to call start on all the objects!!!

		force_object = test_scene->AddEntity();
		{
			auto force_registry_component = force_object->AddComponent<ForceRegistryComponent>();
			auto spring_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
			spring_gen_component->SetSpringGenerator(25.f, 0.f, glm::vec3(1.f, 2.f, 10.f), glm::vec3(0.f, 0.f, 0.8f));
			auto torque_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
			torque_gen_component->SetTorqueGenerator(glm::vec3(-0.f, 5.f, 0.f));
			auto drag_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
			drag_gen_component->SetDragGenerator(0.5f, 0.25f);
			force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), spring_gen_component->GetGenerator());
			//force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), torque_gen_component->GetGenerator());
			force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), drag_gen_component->GetGenerator());
		}

		// create another entity (for the camera)
		std::shared_ptr<Entity> camera_object = test_scene->AddEntity();
		// give it a transform, TODO: make it lookAt the origin
		{
			auto camera_trans = camera_object->GetComponent<Transform>();
			camera_trans->SetPosition({ 0, -2, 2 });
			camera_trans->SetOrientation({ 65, 0, 0 });
		}
		camera_object->AddComponent<CameraComponent>();

//void ImguiTextDebugControls()
//{
//	if (ImGui::Begin("Text Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
//	{
//		static std::string text = text_component->GetText();
//		char textBacking[512] = { 0 };
//		memcpy(textBacking, text.data(), glm::min(static_cast<size_t>(511), text.size()));
//		if (ImGui::InputTextMultiline("text", textBacking, 511))
//		{
//			text = textBacking;
//			text_component->SetText(text);
//		}
//		static TextGenerator::TextAlign align = TextGenerator::ALIGN_CENTER;
//		if (ImGui::Combo("align", reinterpret_cast<int*>(&align), "LEFT\0CENTER\0RIGHT\0"))
//			text_component->SetTextAlignmentType(align);
//
//		static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;
//
//		if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
//			box_component->SetAnchor(ALIGN_DEFAULT_HORIZ, vertBoxAlign);
//
//		static bool bold = text_component->IsBold();;
//		static bool italic = text_component->IsItalic();;
//		static bool wrapText = false;
//		static glm::vec3 colour = { 0, 0, 0 };
//		static glm::ivec2 spacing = { 0, 0 };
//		static glm::ivec2 wrapBox = { 0, 0 };
//		static int lineSpacing = 0;
//
//		bold = text_component->IsBold();
//		italic = text_component->IsItalic();
//		wrapText = text_component->IsTextWrapped();
//		colour = text_component->GetColour();
//		spacing = text_component->GetCharacterSpacing();
//		wrapBox = box_component->GetDimensions();
//		lineSpacing = text_component->GetLineSpacing();
//
//		bool appearanceChanged =
//			ImGui::Checkbox("Bold", &bold) ||
//			ImGui::Checkbox("Italic", &italic) ||
//			ImGui::ColorEdit3("Colour", reinterpret_cast<float*>(&colour)) ||
//			ImGui::DragInt2("Spacing", reinterpret_cast<int*>(&spacing));
//
//
//		static PositionTypes posType = PositionTypes::PIXEL;
//		posType = box_component->GetPositionType();
//
//		if (ImGui::Combo("Position Type", reinterpret_cast<int*>(&posType), "PIXEL\0PERCENTAGE"))
//		{
//			box_component->SetPositionType(posType);
//		}
//
//
//		static glm::ivec2 boxPosition = VEC2_ZERO;
//
//		switch (box_component->GetPositionType())
//		{
//		case PEngine::PIXEL:
//			boxPosition = box_component->GetPositionPix();
//			break;
//
//		case PEngine::PERCENTAGE:
//			boxPosition = box_component->GetPositionPerc();
//			break;
//
//		default:
//			break;
//		}
//
//		bool positionChanged = false;
//		positionChanged |= ImGui::DragInt2("Position Offset", reinterpret_cast<int*>(&boxPosition));
//
//		if (positionChanged)
//		{
//			box_component->SetPosition(boxPosition);
//			text_component->SetText(text);
//		}
//
//		bool wrapChanged = false;
//		wrapChanged |= ImGui::Checkbox("Wrap Text", &wrapText);
//
//		bool boxChanged = false;
//		boxChanged |= ImGui::DragInt2("Wrap Box Dimensions", reinterpret_cast<int*>(&wrapBox));
//
//		if (boxChanged)
//			box_component->SetDimensions(wrapBox);
//
//		if (wrapChanged)
//			text_component->SetTextWrap(wrapText);
//
//		if (appearanceChanged)
//			text_component->SetAppearance(italic, bold, colour, spacing);
//
//		static bool dirtyTextInitFlag = true;
//		if (dirtyTextInitFlag)
//		{
//			text_component->SetAppearance(italic, bold, colour, spacing);
//			dirtyTextInitFlag = false;
//		}
//	}
//
//	ImGui::End();
//}
//
//void ImguiImageDebugControls()
//{
//	if (ImGui::Begin("Image Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
//	{
//		static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;
//		static BoxAlignmentHorizontal horzBoxAlign = BoxAlignmentHorizontal::ALIGN_CENTER;
//
//		vertBoxAlign = image_box_component->GetVerticalAligment();
//		horzBoxAlign = image_box_component->GetHoriztonalAligment();
//
//		if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
//		{
//			image_box_component->SetAnchorVert(vertBoxAlign);
//			image_box_component->SnapToAnchorVert(image_component->GetSize());
//			image_component->SetImage();
//		}
//
//		if (ImGui::Combo("horizontal align", reinterpret_cast<int*>(&horzBoxAlign), "LEFT\0CENTER\0RIGHT\0"))
//		{
//			image_box_component->SetAnchorHorz(horzBoxAlign);
//			image_box_component->SnapToAnchorHorz(image_component->GetSize());
//			image_component->SetImage();
//		}
//
//		//static glm::vec3 colour = text_component->GetColour();
//		static glm::ivec2 size = VEC2_ZERO;
//		size = image_component->GetSize();
//		bool sizeChanged = false;
//		sizeChanged |= ImGui::DragInt2("Image Size", reinterpret_cast<int*>(&size));
//
//		if (sizeChanged)
//			image_component->SetSize(size);
//
//		static PositionTypes posType = PositionTypes::PIXEL;
//
//		posType = image_box_component->GetPositionType();
//
//		if (ImGui::Combo("Position Type", reinterpret_cast<int*>(&posType), "PIXEL\0PERCENTAGE"))
//		{
//			image_box_component->SetPositionType(posType);
//		}
//
//
//		static glm::ivec2 imagePosition = VEC2_ZERO;
//
//		switch (image_box_component->GetPositionType())
//		{
//		case PEngine::PIXEL:
//			imagePosition = image_box_component->GetPositionPix();
//			break;
//
//		case PEngine::PERCENTAGE:
//			imagePosition = image_box_component->GetPositionPerc();
//			break;
//
//		default:
//			break;
//		}
//
//		bool positionChangedPix = false;
//		positionChangedPix |= ImGui::DragInt2("Image Pixel Position Offset", reinterpret_cast<int*>(&imagePosition));
//
//		if (positionChangedPix)
//		{
//			image_component->SetPosition(imagePosition);
//		}
//
//
//		static glm::ivec2 boxDimensions = VEC2_ZERO;
//		boxDimensions = image_box_component->GetDimensions();
//		bool dimensionsChanged = false;
//		dimensionsChanged |= ImGui::DragInt2("Box Dimensions", reinterpret_cast<int*>(&boxDimensions));
//
//		if (dimensionsChanged)
//			image_box_component->SetDimensions(boxDimensions);
//	}
//
//	ImGui::End();
//}

void ImguiAudioCubeDebugControls()
{
	if (ImGui::Begin("Audio Cube Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		auto audioCube = Engine::GetEntityInCurrentScene("Audio Cube");

		if (!audioCube)
		{
			static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;
			static BoxAlignmentHorizontal horzBoxAlign = BoxAlignmentHorizontal::ALIGN_CENTER;

			vertBoxAlign = image_box_component->GetVerticalAligment();
			horzBoxAlign = image_box_component->GetHoriztonalAligment();

			if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
			{
				image_box_component->SetAnchorVert(vertBoxAlign);
				image_box_component->SnapToAnchorVert(image_component->GetSize());
				image_component->SetImage();
			}

			if (ImGui::Combo("horizontal align", reinterpret_cast<int*>(&horzBoxAlign), "LEFT\0CENTER\0RIGHT\0"))
			{
				image_box_component->SetAnchorHorz(horzBoxAlign);
				image_box_component->SnapToAnchorHorz(image_component->GetSize());
				image_component->SetImage();
			}

			//static glm::vec3 colour = text_component->GetColour();
			static glm::ivec2 size = VEC2_ZERO;
			size = image_component->GetSize();
			bool sizeChanged = false;
			sizeChanged |= ImGui::DragInt2("Image Size", reinterpret_cast<int*>(&size));

			if (sizeChanged)
				image_component->SetSize(size);

			static PositionTypes posType = PositionTypes::PIXEL;

			posType = image_box_component->GetPositionType();

			if (ImGui::Combo("Position Type", reinterpret_cast<int*>(&posType), "PIXEL\0PERCENTAGE"))
			{
				image_box_component->SetPositionType(posType);
			}


			static glm::ivec2 imagePosition = VEC2_ZERO;

			switch (image_box_component->GetPositionType())
			{
			case PEngine::PIXEL:
				imagePosition = image_box_component->GetPositionPix();
				break;

			case PEngine::PERCENTAGE:
				imagePosition = image_box_component->GetPositionPerc();
				break;

			default:
				break;
			}

			bool positionChangedPix = false;
			positionChangedPix |= ImGui::DragInt2("Image Pixel Position Offset", reinterpret_cast<int*>(&imagePosition));

			if (positionChangedPix)
			{
				image_component->SetPosition(imagePosition);
			}


			static glm::ivec2 boxDimensions = VEC2_ZERO;
			boxDimensions = image_box_component->GetDimensions();
			bool dimensionsChanged = false;
			dimensionsChanged |= ImGui::DragInt2("Box Dimensions", reinterpret_cast<int*>(&boxDimensions));

			if (dimensionsChanged)
				image_box_component->SetDimensions(boxDimensions);
		}

		ImGui::End();
	}

	void ImguiAudioCubeDebugControls()
	{
		if (ImGui::Begin("Audio Cube Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			std::shared_ptr<Entity> audioCube = Engine::GetEntityInCurrentScene("Audio Cube");

			if (!audioCube)
			{
				ImGui::Text("No Testing Audio Cube in scene");
				ImGui::End();
				return;
			}

			AudioComponent* audioComponent = audioCube->GetComponent<AudioComponent>();

	// create a scene
	 test_scene = std::make_shared<Scene>();

	 collision_object = test_scene->AddEntity();
	 {

		 auto collision_component = collision_object->AddComponent<CollisionHandlerComponent>();
		 auto plane = collision_object->AddComponent<ColliderComponent>();
		 plane->SetPlaneCollider(-10.f, glm::vec3(0.f, 0.f, 1.f), collision_component.get());
	 }

	// create an entity
	test_object = test_scene->AddEntity();
	// give it a mesh renderer comp
	{ // putting this in an enclosed scope means that the asha_material etc don't hang around
		auto mesh_component = test_object->AddComponent<MeshRendererComponent>();

			glm::vec3 pos = audioCube->GetComponent<Transform>()->GetPosition();

			if (ImGui::DragFloat3("Audio Cube Position", &pos.x,0.1f))
			{
				audioCube->GetComponent<Transform>()->SetPosition(pos);
			}

		auto particle = test_object->AddComponent<ParticleComponent>();
		particle->SetOffset(glm::vec3(0, 0, 0.9));
		auto sphere = test_object->AddComponent<ColliderComponent>();
		sphere->SetSphereCollider(particle, glm::dmat4(1), 0.5f, collision_object->GetComponent<CollisionHandlerComponent>());

			}

			if (ImGui::Button("Stop Sound"))
			{
				audioComponent->Stop();
			}

			if (ImGui::Button("Pause/Unpause Sound"))
			{
				if (audioComponent->IsClipInAudioQueue())
				{
					if (audioComponent->IsPaused())
					{
						audioComponent->Pause(false);
					}
					else
					{
						audioComponent->Pause(true);
					}
				}
			}

			bool looping = audioComponent->IsLooping();
			if (ImGui::Checkbox("Loop Sound", &looping))
			{
				audioComponent->Loop(looping);
			}

			bool spatial = audioComponent->IsSpatial();
			if (ImGui::Checkbox("Toggle Spatial",&spatial))
			{
				audioComponent->Spatial(spatial);
			}

	force_object = test_scene->AddEntity();
	{
		auto force_registry_component = force_object->AddComponent<ForceRegistryComponent>();
		auto spring_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
		spring_gen_component->SetSpringGenerator(25.f, 0.f, glm::vec3(1.f, 2.f, 10.f), glm::vec3(0.f, 0.f, 0.8f));
		auto torque_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
		torque_gen_component->SetTorqueGenerator(glm::vec3(-0.f, 5.f, 0.f));
		auto drag_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
		drag_gen_component->SetDragGenerator(0.5f, 0.25f);
		//force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), spring_gen_component->GetGenerator());
		//force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), torque_gen_component->GetGenerator());
		force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), drag_gen_component->GetGenerator());
	}

	// create another entity (for the camera)
	auto camera_object = test_scene->AddEntity();
	// give it a transform, TODO: make it lookAt the origin
	{
		auto camera_trans = camera_object->GetComponent<Transform>();
		camera_trans->SetPosition({ 0, -2, 2 });
		camera_trans->SetOrientation({ 65, 0, 0 });
	}
	camera_object->AddComponent<CameraComponent>();

	/*{
		ui_object = test_scene->AddEntity();
		ui_object->AddComponent<CanvasComponent>();
	}*/

	//{

	//	auto textEntity = test_scene->AddEntity();
	//	ui_object->GetComponent<Hierarchy>()->AddChild(textEntity);
	//	//box_component->SetDimensions({ 600, 600 });
	//	text_component = textEntity->AddComponent<TextComponent>();
	//	text_component->SetFont(std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png"));
	//	text_component->SetText("Lorem ipsum dolor sit amet!\n Consectetur adipiscing elit!");
	//	//text_component->SetTextWrap(true);
	//	text_component->SetAppearance(false, false, Colour::WHITE, { -20, 20 });
	//	text_component->SetTextAlignmentType(TextGenerator::ALIGN_CENTER);
	//	text_component->SetLineSpacing(50);
	//	text_component->Disable();
	//	box_component = text_component->GetBoxComponent();
	//	/*outline_component = ui_object->AddComponent<OutlineComponent>();
	//	outline_component->SetTexture("res://textures/t_rectangle_64px.png");
	//	outline_component->SetColour(YELLOW);
	//	outline_component->SetThickness(1);*/

	//	//testUI->GetComponent<Transform>()->SetScale({ 0.002f, 0.002f, 0.002f });
	//}

	void ImguiMasterVolumeSlider()
	{
		if (ImGui::Begin("Master Volume Slider Debug Control", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			float masterVolume = AudioServer::GetMasterEngineVolume();
			if (ImGui::DragFloat("Master Volume Slider", &masterVolume, 0.01f, 0.0f, 2.0f))
			{
				AudioServer::SetMasterEngineVolume(masterVolume);
			}
		}
		ImGui::End();
	}

	/*{
		auto image = test_scene->AddEntity();
		ui_object->GetComponent<Hierarchy>()->AddChild(image);
		image_component = image->AddComponent<ImageComponent>();
		image_box_component = image->GetComponent<BoxTransformComponent>();

		image_component->UpdateStateColour(ColourState::DEFAULT, Colour::RED);
		image_component->SetTexture("res://textures/t_rectangle_grey_64px.png");
		image_component->SetSize({ 100, 100 });
		image_component->Disable();
	}*/

	//{
	//	auto button = test_scene->AddEntity();
	//	ui_object->GetComponent<Hierarchy>()->AddChild(button);
	//	button_component = button->AddComponent<ButtonComponent>();
	//	button_component->GetTargetImage()->SetTexture("res://textures/t_rectangle_grey_64px.png"); //sets the default button texture to grey for colour changes
	//	image_component->UpdateStateColour(ColourState::DEFAULT, Colour::BLACK);
	//	image_component->UpdateStateColour(ColourState::HOVERED, Colour::WHITE);
	//	button_component->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, TestChangeText);
	//	button_component->GetDispatcher()->Subscribe(ButtonEventTypes::OTHER_CLICKED, TestEvent);
	//	button_component->Disable();
	//	button_component->GetTargetImage()->SetSize({ 0,0 });
	//}

void TestEvent(const Event<ButtonEventTypes>& event)
{
	game->button_component->GetTargetImage()->SetSize(game->button_component->GetTargetImage()->GetSize() / 2);
	/*time_t timestamp = time(NULL);
	std::string time = std::string(std::ctime(&timestamp));
	text_component->SetText(time);*/
}

int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	Engine::UpdateFunctions GameCode;
	GameCode.InitFunction = TestGameInitFunction;
	GameCode.UpdateFunctions.emplace_back(TestGameUpdateLoop);
	GameCode.LateUpdateFunctions.emplace_back(TestGameLateUpdateLoop);
	GameCode.FixedUpdateFunctions.emplace_back(TestGameFixedUpdateLoop);
	/*GameCode.ImguiDebugDrawFunctions.emplace_back(ImguiTextDebugControls);
	GameCode.ImguiDebugDrawFunctions.emplace_back(ImguiImageDebugControls);*/
	GameCode.ImguiDebugDrawFunctions.emplace_back(ImguiAudioCubeDebugControls);
	GameCode.ImguiDebugDrawFunctions.emplace_back(ImguiMasterVolumeSlider);

	Engine::Run(GameCode); // Main Engine Loop

	// Graphics Stuff needs to be cleaned up before the engine is closed.
	// TODO: Figure out a automatic way to do this.
	paused_component.reset();
	/*text_component.reset();
	outline_component.reset();
	image_component.reset();
	button_component.reset();*/
	test_scene.reset();
	json_scene.reset();


	Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

