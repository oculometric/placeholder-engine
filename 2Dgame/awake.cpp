#include "game2D.h"

void Game2D::Awake()
{
	m_scene = std::make_shared<Scene>();

	//Camera set up
	auto camera = m_scene->AddEntity()->AddComponent<CameraComponent>();
	camera->GetEntity()->GetComponent<Transform>()->SetPosition({ -2, -2, 2 });
	camera->GetEntity()->GetComponent<Transform>()->SetOrientation({ 45, -55, 0 });

	Networking.Start(60000);

	Engine::SetCurrentScene(m_scene);
}