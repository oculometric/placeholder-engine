#include <PEngine.h>

#include <imgui.h>

using namespace PEngine;

static Entity* test_object;

static Entity* force_object;

static Entity* camera_object;
static std::shared_ptr<TextComponent> text_component;
static std::shared_ptr<OutlineComponent> outline_component;
static std::shared_ptr<BoxTransformComponent> box_component;

void TestGameUpdateLoop()
{
	float deltaTime = static_cast<float>(Engine::GetDeltaTime());

	if (Input::IsGamepadButtonHeld(Input::GAMEPAD_RBUTTON) || Input::IsKeyHeld((Input::KeyboardKey)' '))
	{
		test_object->GetComponent<ParticleComponent>()->AddForce({ 0, 0, 5000.0f * deltaTime });
		test_object->GetComponent<ParticleComponent>()->SetVelocity({ 0, 0, 35.0f * deltaTime });
	}



	// Mouse & Keyboard Camera Controls
	constexpr float mouseSensitivity = 0.1f;

	glm::vec2 rotationVector{ 0, 0 };
	if (Input::IsMouseHeld(Input::MOUSE_RIGHT))
	{
		Input::HideAndLockCursor();
		glm::vec2 mouseVector = Input::GetMouseDelta();
		rotationVector += glm::vec2{ -mouseVector.y, -mouseVector.x } * mouseSensitivity;
	}
	else
		Input::ShowAndUnlockCursor();

	rotationVector += glm::vec2
	{
		(-Input::GetGamepadAxis(Input::GAMEPAD_RY) * 50.0f),
		(-Input::GetGamepadAxis(Input::GAMEPAD_RX) * 50.0f)
	} * deltaTime;

	camera_object->GetComponent<Transform>()->Rotate(glm::vec3(rotationVector, 0));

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

	glm::mat4 camera_mat = camera_object->GetComponent<Transform>()->GetLocalTransformMatrix();

	if (glm::length(motion_vector) > 0.0f)
		camera_object->GetComponent<Transform>()->Translate(camera_mat * glm::vec4(glm::normalize(motion_vector) * deltaTime, 0));

	if (Input::IsGamepadButtonPressed(Input::GAMEPAD_Y) || Input::IsKeyPressed(Input::KEY_R) )
	{
		camera_object->GetComponent<Transform>()->SetPosition({ 0.0f, -2.0f, 2.0f });
		camera_object->GetComponent<Transform>()->SetOrientation({ 65.0f, 0.0f, 0.0 });
	}

	if (Input::IsGamepadButtonPressed(Input::GAMEPAD_A) && Input::IsGamepadButtonHeld(Input::GAMEPAD_B)
		|| Input::IsKeyPressed(Input::KEY_ESCAPE))
	{
		Engine::Quit();
	}
}

void ImGuiDrawFunc()
{
	if (ImGui::Begin("text debug controls", nullptr, ImGuiWindowFlags_AlwaysAutoResize))
	{
		static std::string text = "hello everybuinny@\nhey look it even supports newlines";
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

		static BoxAlignmentHorizontal horzinBoxAlign = BoxAlignmentHorizontal::ALIGN_CENTER;
		static BoxAlignmentVertical vertBoxAlign = BoxAlignmentVertical::ALIGN_MIDDLE;

		if (ImGui::Combo("horizontal align", reinterpret_cast<int*>(&horzinBoxAlign), "LEFT\0CENTER\0RIGHT\0"))
			box_component->UpdateAnchor(vertBoxAlign, horzinBoxAlign);
			box_component->SnapToAnchor();

		if (ImGui::Combo("vertical align", reinterpret_cast<int*>(&vertBoxAlign), "TOP\0MIDDLE\0BOTTOM\0"))
			box_component->UpdateAnchor(vertBoxAlign, horzinBoxAlign);
			box_component->SnapToAnchor();

		static bool bold = true;
		static bool italic = true;
		static bool wrapText = true;
		static glm::vec3 colour = { 0, 1, 0 };
		static glm::ivec2 spacing = { -20, -20 };
		static glm::ivec2 wrapBox = RenderServer::GetWindowSize();
		static float lineSpacing = 0;
		bool changed = false;
		changed |= ImGui::Checkbox("bold", &bold);
		changed |= ImGui::Checkbox("italic", &italic);
		changed |= ImGui::ColorEdit3("colour", reinterpret_cast<float*>(&colour));
		changed |= ImGui::InputInt2("spacing", reinterpret_cast<int*>(&spacing));
		

		bool wrapChanged = false;
		wrapChanged |= ImGui::Checkbox("Wrap Text", &wrapText);
		wrapChanged |= ImGui::InputFloat("line spacing", reinterpret_cast<float*>(&lineSpacing));

		bool boxChanged = false;
		boxChanged |= ImGui::InputInt2("Wrap Box Dimensions", reinterpret_cast<int*>(&wrapBox));

		if (boxChanged)
			box_component->SetDimensions(wrapBox);

		if (wrapChanged)
			text_component->SetLineSpacing(lineSpacing);
			text_component->SetTextWrap(wrapText);

		if (changed)
			text_component->SetAppearance(italic, bold, colour, spacing);


	}
	ImGui::End();

}

int main()
{
	if (!Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	RenderServer::SetWindowTitle("The Window Title");

	// create a scene
	auto test_scene = std::make_shared<Scene>();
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

		test_object->AddComponent<ParticleComponent>();
		test_object->Start();
	}
	
	// FIXME: there should definitely be a scene->Start() function, to call start on all the objects!!!

	force_object = test_scene->AddEntity();
	{
		auto force_registry_component = force_object->AddComponent<ForceRegistryComponent>();
		auto spring_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
		spring_gen_component->SetSpringGenerator(8.f, 0.f, glm::vec3(0.f, 2.f, 3.f));
		auto drag_gen_component = force_object->AddComponent<ForceGeneratorComponent>();
		drag_gen_component->SetDragGenerator(0.5f, 0.25f);
		force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), spring_gen_component->GetGenerator());
		force_registry_component->Add(test_object->GetComponent<ParticleComponent>()->GetParticle(), drag_gen_component->GetGenerator());
	}
	force_object->Start();

	// create another entity (for the camera)
	camera_object = test_scene->AddEntity();
	// give it a transform, TODO: make it lookAt the origin
	{
		auto camera_trans = camera_object->GetComponent<Transform>();
		camera_trans->SetPosition({ 0, -2, 2 });
		camera_trans->SetOrientation({ 65, 0, 0 });
	}
	camera_object->AddComponent<CameraComponent>();
	camera_object->Start();
	
	{
		auto testUI = test_scene.get()->AddEntity();
		box_component = testUI->AddComponent<BoxTransformComponent>();
		//box_component->SetDimensions({ 600, 600 });
		text_component = testUI->AddComponent<TextComponent>();
		text_component->Start();
		text_component->SetFont(std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png"));
		text_component->SetText("Yo@\nhey look it even supports newlines");
		//text_component->SetTextWrap(true);
		text_component->SetAppearance(false, false, Colour::WHITE, { -20, -20 });
		text_component->SetTextAlignmentType(TextGenerator::ALIGN_CENTER);
		text_component->SetLineSpacing(50);

		outline_component = testUI->AddComponent<OutlineComponent>();
		outline_component->SetTexture("res://textures/t_rectangle_64px.png");
		outline_component->SetColour(YELLOW);
		outline_component->SetThickness(1);

				
		//testUI->GetComponent<Transform>()->SetScale({ 0.002f, 0.002f, 0.002f });
	}

	//{
	//	auto physics_test = test_scene->AddEntity();
	//	auto comp = physics_test->AddComponent<
	//}

	Engine::SetCurrentScene(test_scene);

	Engine::Run(TestGameUpdateLoop, ImGuiDrawFunc); // Main Engine Loop

	text_component.reset();
	outline_component.reset();
	test_scene.reset();
	//test_object.reset();
	//camera_object.reset();

	Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

