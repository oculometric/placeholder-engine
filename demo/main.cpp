#include <PEngine.h>

#include <imgui/imgui.h>

using namespace PEngine;

class DemoGame;

static DemoGame* game;

void TestChangeText(const Event<ButtonEventTypes>& event);

void TestEvent(const Event<ButtonEventTypes>& event);

class DemoGame : public Application
{
public:
	~DemoGame() override
	{
		LOG_SUCCESS("demo game shutdown");
	};

	std::shared_ptr<Scene> test_scene;
	std::shared_ptr<Scene> json_scene;

	std::shared_ptr<Entity> collider_object;

	std::shared_ptr<Entity> test_object;
	std::shared_ptr<Entity> test_object2;

	std::shared_ptr<Entity> hierarchy_test_object_parent;
	std::shared_ptr<Entity> hierarchy_test_object_child;
	std::shared_ptr<Entity> hierarchy_test_object_grandchild;

	std::shared_ptr<Entity> audio_Test_Object;

	std::shared_ptr<Entity> force_object;

	std::shared_ptr<Entity> ui_object;

	TextComponent* text_component;
	std::shared_ptr<TextComponent> paused_component;
	std::shared_ptr<OutlineComponent> outline_component;
	std::shared_ptr<AudioComponent> audio_component;
	std::shared_ptr<AudioComponent> play_on_awake_audio;
	BoxTransformComponent* box_component;
	ImageComponent* image_component;
	ButtonComponent* button_component;
	BoxTransformComponent* image_box_component = nullptr;

	void Awake() override
	{
		Engine::SetShowDebugAxes(true);
		Engine::SetImGuiVisible(false);

		game = this;

		RenderServer::SetWindowTitle("The Window Title");

		json_scene = Scene::LoadSceneFromJson("res://json/TestingScene.json");

		// create a scene
		test_scene = std::make_shared<Scene>();


		hierarchy_test_object_parent = test_scene->AddEntity();
		{
			auto mesh_component = hierarchy_test_object_parent->AddComponent<MeshRendererComponent>();

			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto asha_material = std::make_shared<Material>(psx_shader, false, false, true, true);
			auto asha_mesh = Mesh::LoadOBJ("res://models/asha.obj");
			auto asha_texture = Texture::LoadImage("res://textures/asha.png");
			asha_texture->SetFiltering(false);
			asha_material->GetUniforms()->SetTexture(1, asha_texture);

			mesh_component->SetMaterial(asha_material);
			mesh_component->SetMesh(asha_mesh);

			auto obj_transform = hierarchy_test_object_parent->GetComponent<Transform>();
			obj_transform->ScaleLocal(glm::vec3(0.5f, 0.5f, 0.5f));
		}

		hierarchy_test_object_child = test_scene->AddEntity(hierarchy_test_object_parent);
		{
			auto mesh_component = hierarchy_test_object_child->AddComponent<MeshRendererComponent>();

			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto asha_material = std::make_shared<Material>(psx_shader, false, false, true, true);
			auto asha_mesh = Mesh::LoadOBJ("res://models/asha.obj");
			auto asha_texture = Texture::LoadImage("res://textures/asha.png");
			asha_texture->SetFiltering(false);
			asha_material->GetUniforms()->SetTexture(1, asha_texture);

			mesh_component->SetMaterial(asha_material);
			mesh_component->SetMesh(asha_mesh);

			auto obj_transform = hierarchy_test_object_child->GetComponent<Transform>();
			obj_transform->ScaleLocal(glm::vec3(0.75f, 0.75f, 0.75f));
			obj_transform->TranslateLocal(glm::vec3(1.0f, 0.0f, 0.0f));
			
		}

		hierarchy_test_object_grandchild = test_scene->AddEntity(hierarchy_test_object_child);
		{
			auto mesh_component = hierarchy_test_object_grandchild->AddComponent<MeshRendererComponent>();

			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto asha_material = std::make_shared<Material>(psx_shader, false, false, true, true);
			auto asha_mesh = Mesh::LoadOBJ("res://models/asha.obj");
			auto asha_texture = Texture::LoadImage("res://textures/asha.png");
			asha_texture->SetFiltering(false);
			asha_material->GetUniforms()->SetTexture(1, asha_texture);

			mesh_component->SetMaterial(asha_material);
			mesh_component->SetMesh(asha_mesh);

			auto obj_transform = hierarchy_test_object_grandchild->GetComponent<Transform>();
			obj_transform->ScaleLocal(glm::vec3(0.75f, 0.75f, 0.75f));
			obj_transform->TranslateLocal(glm::vec3(1.0f, 0.0f, 0.0f));
		}


		collider_object = test_scene->AddEntity();
		{
			auto collision_handler_component = collider_object->AddComponent<CollisionHandlerComponent>();
			auto plane = collider_object->AddComponent<ColliderComponent>();
			plane->SetPlaneCollider(-2.f, glm::vec3(0.f, 0.f, 1.f), collision_handler_component.get());

			auto plane2 = collider_object->AddComponent<ColliderComponent>();
			plane2->SetPlaneCollider(-40.f, glm::vec3(0.f, 0.f, -1.f), collision_handler_component.get());

			auto plane3 = collider_object->AddComponent<ColliderComponent>();
			plane3->SetPlaneCollider(-30.f, glm::vec3(1.f, 0.f, 0.f), collision_handler_component.get());

			auto plane4 = collider_object->AddComponent<ColliderComponent>();
			plane4->SetPlaneCollider(-30.f, glm::vec3(-1.f, 0.f, 0.f), collision_handler_component.get());

			auto plane5 = collider_object->AddComponent<ColliderComponent>();
			plane5->SetPlaneCollider(-30.f, glm::vec3(0.f, 1.f, 0.f), collision_handler_component.get());

			auto plane6 = collider_object->AddComponent<ColliderComponent>();
			plane6->SetPlaneCollider(-30.f, glm::vec3(0.f, -1.f, 0.f), collision_handler_component.get());
		}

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

			auto particle = test_object->AddComponent<RigidbodyComponent>();
			particle->SetOffset(glm::vec3(0.f, 0.f, 0.9f));
			test_object->GetComponent<Transform>()->SetLocalPosition({ 1.1f, 5.f, 10.f });
			//test_object->GetComponent<Transform>()->SetLocalOrientationEuler({ 15.f, 0.f, 0.f });
			particle->SetMass(40.f);
			particle->SetCuboidInertiaTensor(glm::vec3(0.8f, 0.8f, 1.6f));
			//particle->SetInverseMass(0.f);
			particle->SetAcceleration(glm::vec3(0.f,0.f,-3.f));

			auto box = test_object->AddComponent<ColliderComponent>();
			box->SetOBBCollider(particle, glm::dmat4(1.f), glm::vec3(0.4f, 0.4f, 0.8f), collider_object->GetComponent<CollisionHandlerComponent>());


			play_on_awake_audio = test_object->AddComponent<AudioComponent>();
			play_on_awake_audio->SetAudioClip(AudioServer::GetDefaultEngineSound(AudioServer::Start));
			play_on_awake_audio->PlayOnAwake(true);

		}

		// create an entity
		test_object2 = test_scene->AddEntity();
		// give it a mesh renderer comp
		{ // putting this in an enclosed scope means that the asha_material etc don't hang around
			auto mesh_component = test_object2->AddComponent<MeshRendererComponent>();

			auto psx_shader = std::make_shared<Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
			auto asha_material = std::make_shared<Material>(psx_shader, false, false, true, true);
			auto asha_mesh = Mesh::LoadOBJ("res://models/asha.obj");
			auto asha_texture = Texture::LoadImage("res://textures/asha.png");
			asha_texture->SetFiltering(false);
			asha_material->GetUniforms()->SetTexture(1, asha_texture);

			mesh_component->SetMaterial(asha_material);
			mesh_component->SetMesh(asha_mesh);

			auto particle = test_object2->AddComponent<RigidbodyComponent>();
			particle->SetOffset(glm::vec3(0, 0, 0.9));
			test_object2->GetComponent<Transform>()->SetLocalPosition({ 1.1f, 5.f, -1.6f });
			particle->SetMass(40.f);
			particle->SetCuboidInertiaTensor(glm::vec3(0.8f, 0.8f, 1.6f));
			//particle->SetInverseMass(0.f);
			particle->SetAcceleration(glm::vec3(0.f, 0.f, -1.f));

			auto sphere = test_object2->AddComponent<ColliderComponent>();
			sphere->SetOBBCollider(particle, glm::dmat4(1.f), glm::vec3(0.4f, 0.4f, 0.8f), collider_object->GetComponent<CollisionHandlerComponent>());

		}

		{
			audio_Test_Object = test_scene->AddEntity();
			audio_Test_Object->SetEntityName("Audio Cube");
			audio_Test_Object->GetComponent<Transform>()->SetLocalPosition({ -2,5,0 });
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
			//force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), spring_gen_component->GetGenerator());
			//force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), torque_gen_component->GetGenerator());
			force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), drag_gen_component->GetGenerator());
			force_registry_component->Add(test_object2->GetComponent<ParticleComponent>()->GetParticle(), drag_gen_component->GetGenerator());
		}

		// create another entity (for the camera)
		std::shared_ptr<Entity> camera_object = test_scene->AddEntity();
		// give it a transform, TODO: make it lookAt the origin
		{
			auto camera_trans = camera_object->GetComponent<Transform>();
			camera_trans->SetLocalPosition({ 0, -2, 2 });
			camera_trans->SetLocalOrientationEuler({ 65, 0, 0 });
		}
		camera_object->AddComponent<CameraComponent>();

		{
			ui_object = test_scene->AddEntity();
			ui_object->AddComponent<CanvasComponent>();
		}

		//{

		//	auto textEntity = test_scene->AddEntity(ui_object); //AddEntity supports adding it as a child, and AddChild is now deprecated. feel free to delete comment
		//	//ui_object->GetComponent<Hierarchy>()->AddChild(textEntity);
		//	//box_component->SetDimensions({ 600, 600 });
		//	text_component = textEntity->AddComponent<TextComponent>();
		//	text_component->SetFont(std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png"));
		//	text_component->SetText("Lorem ipsum dolor sit amet!\n Consectetur adipiscing elit!");
		//	//text_component->SetTextWrap(true);
		//	text_component->SetAppearance(false, false, Colour::WHITE, { 20, 20 });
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

		{
			auto textEntity = test_scene->AddEntity();
			paused_component = textEntity->AddComponent<TextComponent>();
			paused_component->SetFont(std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png"));
			paused_component->SetText("THE GAME IS PAUSED");
			paused_component->SetAppearance(true, true, Colour::BLACK, { -20, 50 });
			paused_component->SetTextAlignmentType(TextGenerator::ALIGN_CENTER);
			//paused_component->SetLineSpacing(50);
		}

		//{
		//	auto image = test_scene->AddEntity(ui_object);
		//	//ui_object->GetComponent<Hierarchy>()->AddChild(image);
		//	image->GetComponent<Hierarchy>()->SetParent(ui_object);
		//	image_component = image->AddComponent<ImageComponent>();
		//	image_box_component = image->GetComponent<BoxTransformComponent>();

		//	image_component->UpdateStateColour(ColourState::DEFAULT, Colour::RED);
		//	image_component->SetTexture("res://textures/t_rectangle_grey_64px.png");
		//	image_component->SetSize({ 100, 100 });
		//	image_component->Disable();
		//}

		//{
		//	auto button = test_scene->AddEntity(ui_object);
		//	//ui_object->GetComponent<Hierarchy>()->AddChild(button);
		//	button_component = button->AddComponent<ButtonComponent>();
		//	button_component->GetTargetImage()->SetTexture("res://textures/t_rectangle_grey_64px.png"); //sets the default button texture to grey for colour changes
		//	image_component->UpdateStateColour(ColourState::DEFAULT, Colour::BLACK);
		//	image_component->UpdateStateColour(ColourState::HOVERED, Colour::WHITE);
		//	button_component->GetDispatcher()->Subscribe(ButtonEventTypes::CLICKED, TestChangeText);
		//	button_component->GetDispatcher()->Subscribe(ButtonEventTypes::OTHER_CLICKED, TestEvent);
		//	button_component->Disable();
		//	button_component->GetTargetImage()->SetSize({ 0,0 });
		//}

		Scene::SetCurrentScene(test_scene);

		/*UILoader::LoadUI(test_scene,
			std::vector<std::string>{"res://json/UITestClasses.json"},
			{ "res://json/UITestContent.json" });*/

		//auto entity = Engine::GetEntityInCurrentScene("text");
		//text_component = entity->GetComponent<TextComponent>();
		//box_component = entity->GetComponent<BoxTransformComponent>();
		//entity = Engine::GetEntityInCurrentScene("image1");
		//image_component = entity->GetComponent<ImageComponent>();
		//image_box_component = entity->GetComponent<BoxTransformComponent>();

		//entity = Engine::GetEntityInCurrentScene("button");
		//button_component = entity->GetComponent<ButtonComponent>();

	}

	void Update() override
	{
		if (Engine::GetPaused())
			paused_component->Enable();
		else
			paused_component->Disable();

		float deltaTime = static_cast<float>(Engine::GetDeltaTime());

		if (Input::IsGamepadButtonHeld(Input::GAMEPAD_RBUTTON) || Input::IsKeyHeld(Input::KEY_SPACE))
		{
			test_object->GetComponent<ParticleComponent>()->AddForce({ 0, 0, 15.0f });
		}

		if (Input::IsGamepadButtonPressed(Input::GAMEPAD_X) || Input::IsKeyPressed((Input::KEY_ENTER)))
		{
			ButtonEvent event(ButtonEventTypes::CLICKED, ""); //normally you'd just pre-create the event on start and call the same one (since it's just basically a tag)
			button_component->GetDispatcher()->TriggerEvent(event);
		}

		/*if (Input::IsKeyHeld((Input::KeyboardKey::KEY_UP)))
		{
			image_component->SetPosition({ 0,1 });
		}
		if (Input::IsKeyHeld((Input::KeyboardKey::KEY_DOWN)))
		{
			image_component->OffsetPosition({ 0,-1 });
		}
		if (Input::IsKeyHeld((Input::KeyboardKey::KEY_LEFT)))
		{
			image_component->OffsetPosition({ -1,0 });
		}
		if (Input::IsKeyHeld((Input::KeyboardKey::KEY_RIGHT)))
		{
			image_component->OffsetPosition({ 1,0 });
		}*/

		hierarchy_test_object_parent->GetComponent<Transform>()->TranslateLocal(glm::vec3(0.0f, 0.01f, 0.0f));
		hierarchy_test_object_parent->GetComponent<Transform>()->RotateLocal(glm::vec3(0.0f, 0.1f, 0.0f));
		//hierarchy_test_object_child->GetComponent<Transform>()->ScaleLocal(glm::vec3(0.99f, 0.99f, 0.99f));
		hierarchy_test_object_child->GetComponent<Transform>()->TranslateLocal(glm::vec3(0.0f, 0.0f, 0.03f));

		// Mouse & Keyboard Camera Controls
		constexpr float mouseSensitivity = 0.1f;
		constexpr float cameraMoveSpeed = 10.0f;

		glm::vec2 rotationVector{ 0, 0 };
		if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
		{
			Input::HideAndLockCursor();
			glm::vec2 mouseVector = Input::GetMouseDelta();
			rotationVector += glm::vec2{ -mouseVector.y, -mouseVector.x } *mouseSensitivity;
		}
		else
			Input::ShowAndUnlockCursor();

		rotationVector += glm::vec2
		{
			(-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 50.0f),
			(-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 50.0f)
		} *deltaTime;

		Scene::GetCurrentScene()->GetSceneCameraTransform()->RotateLocal(glm::vec3(rotationVector.x, 0, rotationVector.y));

		glm::vec3 motion_vector = glm::vec3
		{
			(Input::IsKeyHeld(Input::KEY_A) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_D) ? 1.0f : 0.0f),
			(Input::IsKeyHeld(Input::KEY_Q) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_E) ? 1.0f : 0.0f),
			(Input::IsKeyHeld(Input::KEY_W) ? -1.0f : 0.0f) + (Input::IsKeyHeld(Input::KEY_S) ? 1.0f : 0.0f)
		};

		motion_vector += glm::vec3
		{
			Input::GetGamepadAxis(Input::GAMEPAD_LX),
			(Input::IsGamepadButtonHeld(Input::GAMEPAD_RTRIGGER) ? 1.0f : 0.0f) + (Input::IsGamepadButtonHeld(Input::GAMEPAD_LTRIGGER) ? -1.0f : 0.0f),
			Input::GetGamepadAxis(Input::GAMEPAD_LY)
		};

		//std::cout << std::to_string(Input::GetGamepadAxis(Input::GAMEPAD_LX)) << std::endl;


		glm::mat4 camera_mat = Scene::GetCurrentScene()->GetSceneCameraTransform()->GetLocalTransformMatrix();

		if (glm::length(motion_vector) > 0.0f)
			Scene::GetCurrentScene()->GetSceneCameraTransform()->TranslateLocal(camera_mat * glm::vec4((glm::normalize(motion_vector) * cameraMoveSpeed) * deltaTime, 0));

		if (Input::IsGamepadButtonPressed(Input::GAMEPAD_Y) || Input::IsKeyPressed(Input::KEY_R))
		{
			AudioServer::GetDefaultEngineSound(AudioServer::ResetCamera)->Play();
			Scene::GetCurrentScene()->GetSceneCameraTransform()->SetLocalPosition({ 0.0f, -2.0f, 2.0f });
			Scene::GetCurrentScene()->GetSceneCameraTransform()->SetLocalOrientationEuler({ 65.0f, 0.0f, 0.0 });
		}

		if (Input::IsKeyPressed(Input::KEY_ENTER) || Input::IsGamepadButtonPressed(Input::GAMEPAD_X))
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

		if (Input::IsGamepadButtonPressed(Input::GAMEPAD_A) && Input::IsGamepadButtonHeld(Input::GAMEPAD_B)
			|| Input::IsKeyPressed(Input::KEY_ESCAPE))
		{
			Engine::Quit();
		}
	}

	void ImguiTextDebugControls()
	{
		if (ImGui::Begin("Text Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			static std::string text = text_component->GetText();
			char textBacking[512] = { 0 };
			memcpy(textBacking, text.data(), glm::min(static_cast<size_t>(511), text.size()));
			if (ImGui::InputTextMultiline("text", textBacking, 511))
			{
				text = textBacking;
				text_component->SetText(text);
			}
			static TextGenerator::TextAlign align = TextGenerator::ALIGN_CENTER;
			if (ImGui::Combo("align", reinterpret_cast<int*>(&align), "LEFT\0CENTER\0RIGHT\0"))
				text_component->SetTextAlignmentType(align);

			static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;

			if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
				box_component->SetAnchor(BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ, vertBoxAlign);

			static bool bold = text_component->IsBold();;
			static bool italic = text_component->IsItalic();;
			static bool wrapText = false;
			static glm::vec3 colour = { 0, 0, 0 };
			static glm::ivec2 spacing = { 0, 0 };
			static glm::ivec2 wrapBox = { 0, 0 };
			static int lineSpacing = 0;

			bold = text_component->IsBold();
			italic = text_component->IsItalic();
			wrapText = text_component->IsTextWrapped();
			colour = text_component->GetColour();
			spacing = text_component->GetCharacterSpacing();
			wrapBox = box_component->GetDimensions();
			lineSpacing = text_component->GetLineSpacing();

			bool appearanceChanged =
				ImGui::Checkbox("Bold", &bold) ||
				ImGui::Checkbox("Italic", &italic) ||
				ImGui::ColorEdit3("Colour", reinterpret_cast<float*>(&colour)) ||
				ImGui::DragInt2("Spacing", reinterpret_cast<int*>(&spacing));


			static PositionTypes posType = PositionTypes::PIXEL;
			posType = box_component->GetPositionType();

			if (ImGui::Combo("Position Type", reinterpret_cast<int*>(&posType), "PIXEL\0PERCENTAGE"))
			{
				box_component->SetPositionType(posType);
			}


			static glm::ivec2 boxPosition = VEC2_ZERO;

			switch (box_component->GetPositionType())
			{
			case PEngine::PIXEL:
				boxPosition = box_component->GetPositionPix();
				break;

			case PEngine::PERCENTAGE:
				boxPosition = box_component->GetPositionPerc();
				break;

			default:
				break;
			}

			bool positionChanged = false;
			positionChanged |= ImGui::DragInt2("Position Offset", reinterpret_cast<int*>(&boxPosition));

			if (positionChanged)
			{
				box_component->SetPosition(boxPosition);
				text_component->SetText(text);
			}

			bool wrapChanged = false;
			wrapChanged |= ImGui::Checkbox("Wrap Text", &wrapText);

			bool boxChanged = false;
			boxChanged |= ImGui::DragInt2("Wrap Box Dimensions", reinterpret_cast<int*>(&wrapBox));

			if (boxChanged)
				box_component->SetDimensions(wrapBox);

			if (wrapChanged)
				text_component->SetTextWrap(wrapText);

			if (appearanceChanged)
				text_component->SetAppearance(italic, bold, colour, spacing);

			static bool dirtyTextInitFlag = true;
			if (dirtyTextInitFlag)
			{
				text_component->SetAppearance(italic, bold, colour, spacing);
				dirtyTextInitFlag = false;
			}
		}

		ImGui::End();
	}

	void ImguiImageDebugControls()
	{
		if (ImGui::Begin("Image Debug Controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
		{
			static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;
			static BoxAlignmentHorizontal horzBoxAlign = BoxAlignmentHorizontal::ALIGN_CENTER;

			vertBoxAlign = image_box_component->GetVerticalAligment();
			horzBoxAlign = image_box_component->GetHoriztonalAligment();

			if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
			{
				image_box_component->SetAnchorVert(vertBoxAlign);
				image_box_component->SnapToAnchorVert();
				image_component->SetImage();
			}

			if (ImGui::Combo("horizontal align", reinterpret_cast<int*>(&horzBoxAlign), "LEFT\0CENTER\0RIGHT\0"))
			{
				image_box_component->SetAnchorHorz(horzBoxAlign);
				image_box_component->SnapToAnchorHorz();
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
			std::shared_ptr<Entity> audioCube = Scene::GetEntityInCurrentScene("Audio Cube");

			if (!audioCube)
			{
				ImGui::Text("No Testing Audio Cube in scene");
				ImGui::End();
				return;
			}

			AudioComponent* audioComponent = audioCube->GetComponent<AudioComponent>();

			if (!audioComponent)
			{
				ImGui::Text("No Audio Component on Testing Audio Cube, I have a really bad feeling about this");
				ImGui::End();
				return;
			}

			glm::vec3 pos = audioCube->GetComponent<Transform>()->GetWorldPosition();

			if (ImGui::DragFloat3("Audio Cube Position", &pos.x, 0.1f))
			{
				audioCube->GetComponent<Transform>()->SetLocalPosition(pos);
			}

			if (ImGui::Button("Play Sound"))
			{
				if (!audioComponent->IsClipInAudioQueue()) audioComponent->PlayAudioClipInstance();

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
			if (ImGui::Checkbox("Toggle Spatial", &spatial))
			{
				audioComponent->Spatial(spatial);
			}

			float maxDistance = audioComponent->GetMaxSpatialDistance();
			if (ImGui::DragFloat("Max Spatial Distance", &maxDistance, 1.0f, 0.0f, 1000.0f))
			{
				audioComponent->SetMaxSpatialDistance(maxDistance);
			}

			float volumeMult = audioComponent->GetVolumeMultipler();
			if (ImGui::DragFloat("Volume Multiplier", &volumeMult, 0.1f, 0.0f, 5.0f))
			{
				audioComponent->SetVolumeMultipler(volumeMult);
			}

			float pitchMult = audioComponent->GetPitchMultipler();
			if (ImGui::DragFloat("Set Pitch Multiplier", &pitchMult, 0.1f, 0.0f, 5.0f))
			{
				audioComponent->SetPitchMultipler(pitchMult);
			}

		}
		ImGui::End();
	}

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

	void ImGuiDebugDraw() override
	{
		ImguiTextDebugControls();
		ImguiImageDebugControls();
		ImguiAudioCubeDebugControls();
		ImguiMasterVolumeSlider();
	}
};

void TestChangeText(const Event<ButtonEventTypes>& event)
{
	game->button_component->GetTargetImage()->SetSize(game->button_component->GetTargetImage()->GetSize() * 2);
	/*time_t timestamp = time(NULL);
	std::string time = std::string(std::ctime(&timestamp));
	text_component->SetText(time);*/
}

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

	Engine::Run<DemoGame>(); // Main Engine Loop

	Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

