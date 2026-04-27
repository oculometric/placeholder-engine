#include "game.h"

PlayerController JetballGame::CreatePlayer()
{
    PlayerController pc;

    auto car_material = std::make_shared<Material>(m_psxShader, true, false, true, true);

    pc.m_root = m_scene->AddEntity();
    auto car_renderer = pc.m_root->AddComponent<MeshRendererComponent>();
    car_material->GetUniforms()->SetTexture(1, m_fiatTexture);
    car_renderer->SetMaterial(car_material);
    car_renderer->SetMesh(m_fiatModel);

    pc.m_frontWheels = m_scene->AddEntity(pc.m_root);
    auto wheel_renderer = pc.m_frontWheels->AddComponent<MeshRendererComponent>();
    pc.m_frontWheels->GetComponent<Transform>()->SetPosition({ 0, -1, 0.26f });
    wheel_renderer->SetMaterial(car_material);
    wheel_renderer->SetMesh(m_fiatWheelsModel);

    pc.m_backWheels = m_scene->AddEntity(pc.m_root);
    wheel_renderer = pc.m_backWheels->AddComponent<MeshRendererComponent>();
    pc.m_backWheels->GetComponent<Transform>()->SetPosition({ 0, 0.83f, 0.26f });
    wheel_renderer->SetMaterial(car_material);
    wheel_renderer->SetMesh(m_fiatWheelsModel);

    pc.m_cameraAttachPoint = m_scene->AddEntity(pc.m_root);
    pc.m_cameraAttachPoint->GetComponent<Transform>()->SetPosition({ 0, 4.6f, 3.2f });
    pc.m_cameraAttachPoint->GetComponent<Transform>()->SetOrientation({ 79, 0, 180 });

    return pc;
}

void JetballGame::SteerPlayer(PlayerController& player, const PlayerSteering& steering)
{
    glm::vec3 forward = -player.m_root->GetComponent<Transform>()->GetWorldTransformMatrix()[1];
}
