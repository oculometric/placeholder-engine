#include "game.h"

static constexpr float k_carMass               = 1.0f;
static constexpr float k_carAccelForwardForce  = 48.0f * k_carMass;
static constexpr float k_carAccelBackwardForce = 12.0f * k_carMass;
static constexpr float k_carBrakeForce         = 60.0f * k_carMass;
static constexpr float k_carRollingResist      = 20.0f * k_carMass;
static constexpr float k_carSlidingResist      = 256.0f * k_carMass;
static constexpr float k_carBoostVelocity      = 20.0f;
static constexpr float k_carJumpForce          = 1200.0f * k_carMass;
static constexpr float k_jumpCooldown          = 1.0f;
static constexpr float k_boostCooldown         = 0.6f;

PlayerController JetballGame::CreatePlayer()
{
    PlayerController pc;

    auto car_material = std::make_shared<Material>(m_psxShader, true, false, true, true);

    pc.m_root = m_scene->AddEntity();
    pc.m_root->GetComponent<Transform>()->SetPosition({ 0, 0, 4 });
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

    auto particle = pc.m_root->AddComponent<RigidbodyComponent>();
    particle->SetMass(k_carMass);
    particle->SetAcceleration({ 0, 0, -98.0f });

    auto car_sphere = pc.m_root->AddComponent<ColliderComponent>();
	car_sphere->SetSphereCollider(particle, glm::dmat4(1.0f), 0.2f, collision_handler_component.get());

    return pc;
}

void JetballGame::SteerPlayer(PlayerController& player, const PlayerSteering& steering, float deltaTime)
{
    player.m_boostCooldown -= deltaTime;
    player.m_jumpCooldown -= deltaTime;

    auto particle = player.m_root->GetComponent<RigidbodyComponent>();
    glm::vec3 forward = -player.m_root->GetComponent<Transform>()->GetWorldTransformMatrix()[1];
    glm::vec3 right = player.m_root->GetComponent<Transform>()->GetWorldTransformMatrix()[0];
    float forwards_speed = glm::dot(particle->GetVelocity(), forward);
    float sideways_speed = glm::dot(particle->GetVelocity(), right);

    // apply acceleration and braking
    particle->AddForce(forward * k_carAccelForwardForce * steering.m_accelerator);
    if (forwards_speed > 0)
        particle->AddForce(forward * -k_carBrakeForce * steering.m_brake);
    else
        particle->AddForce(forward * -k_carAccelBackwardForce * steering.m_brake);

    // make the wheels spin
    player.m_frontWheels->GetComponent<Transform>()->Rotate({ 80 * deltaTime * forwards_speed, 0, 0 });
    player.m_backWheels->GetComponent<Transform>()->Rotate({ 80 * deltaTime * forwards_speed, 0, 0 });

    // apply steering
    player.m_root->GetComponent<Transform>()->Rotate({ 0, 0, -steering.m_leftRightSteer * 40.0f * deltaTime * glm::clamp(forwards_speed, -2.0f, 2.0f) });

    // apply regular drag TODO use Taiga's components for this
    particle->AddForce(forward * glm::clamp(forwards_speed * forwards_speed, 0.0f, glm::abs(forwards_speed) * deltaTime * 0.999f) * glm::sign(forwards_speed) * -k_carRollingResist);

    // apply extra drag force for sideways motion
    glm::vec3 drag_force = right * glm::clamp(sideways_speed * sideways_speed, 0.0f, glm::abs(sideways_speed) * deltaTime * 0.999f) * glm::sign(sideways_speed) * -k_carSlidingResist;
    particle->AddForce(drag_force);

    // apply boost
    if (steering.m_boost && player.m_boostCooldown <= 0.0f)
    {
        particle->SetVelocity(particle->GetVelocity() + (forward * k_carBoostVelocity));
        player.m_boostCooldown = k_boostCooldown;
    }

    // apply jump
    if (steering.m_jump && player.m_jumpCooldown <= 0.0f)
    {
        particle->AddForce(glm::vec3{ 0, 0, 1 } * k_carJumpForce);
        player.m_jumpCooldown = k_jumpCooldown;
    }

    // clamp velocity
    glm::vec3 velo = particle->GetVelocity();
    if (glm::length(velo) < 0.01f)
        particle->SetVelocity(glm::vec3(0.0f));
    else
        particle->SetVelocity(glm::clamp(glm::length(velo), 0.0f, 256.0f) * glm::normalize(velo));
}
