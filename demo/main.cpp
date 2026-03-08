#include <PEngine.h>

static std::shared_ptr<PEngine::Entity> test_object;

void TestGameUpdateLoop()
{
	test_object->GetComponent<PEngine::Transform>()->Rotate({ 0, 2, 0 });

	if (PEngine::Input::IsKeyPressed(PEngine::Input::KEY_ESCAPE))
	{
		PEngine::Engine::Quit();
	}

	if (PEngine::Input::IsMousePressed(PEngine::Input::MOUSE_LEFT))
	{
		// Mouse Left Click
	}
}

int main()
{
	if (!PEngine::Engine::InitEngineComponents())
	{
		return EXIT_FAILURE;
	}

	PEngine::RenderServer::SetWindowTitle("The Window Title");

	// create a scene
	auto test_scene = std::make_shared<PEngine::Scene>();
	// create an entity
	test_object = std::make_shared<PEngine::Entity>();
	// give it a mesh renderer comp
	{ // putting this in an enclosed scope means that the asha_material etc don't hang around
		auto mesh_component = test_object->AddComponent<PEngine::MeshRendererComponent>();

		auto psx_shader = std::make_shared<PEngine::Shader>("res://shaders/psx", sizeof(glm::vec3), 1);
		auto asha_material = std::make_shared<PEngine::Material>(psx_shader, false, false, true, true);
		auto asha_mesh = PEngine::Mesh::LoadOBJ("res://models/asha.obj");
		auto asha_texture = PEngine::Texture::LoadImage("res://textures/asha.png");
		asha_texture->SetFiltering(false);
		asha_material->GetUniforms()->SetTexture(1, asha_texture);

		mesh_component->SetMaterial(asha_material);
		mesh_component->SetMesh(asha_mesh);
	}
	test_scene->rootEntities.push_back(test_object);
	test_object->Start();
	// FIXME: there should definitely be a scene->Start() function, to call start on all the objects!!!

	// create another entity (for the camera)
	auto camera_object = std::make_shared<PEngine::Entity>();
	// give it a transform, TODO: make it lookAt the origin
	{
		auto camera_trans = camera_object->GetComponent<PEngine::Transform>();
		camera_trans->SetPosition({ 0, -2, 2 });
		camera_trans->SetOrientation({ 0, 0, 65 });
	}
	camera_object->AddComponent<PEngine::CameraComponent>();
	test_scene->rootEntities.push_back(camera_object);
	camera_object->Start();

	PEngine::Engine::SetCurrentScene(test_scene);

	PEngine::Engine::Run(TestGameUpdateLoop); // Main Engine Loop

	test_scene.reset();
	test_object.reset();
	camera_object.reset();

	PEngine::Engine::Cleanup(); // Any Cleanup Stuff

	return EXIT_SUCCESS;
}

