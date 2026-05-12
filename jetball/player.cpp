#include "game.h"

static constexpr float k_carMass               = 400.0f;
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
    pc.m_root->GetComponent<Transform>()->SetLocalPosition({ 0, 0, 4 });
    auto car_renderer = pc.m_root->AddComponent<MeshRendererComponent>();
    car_material->GetUniforms()->SetTexture(1, m_fiatTexture);
    car_renderer->SetMaterial(car_material);
    car_renderer->SetMesh(m_fiatModel);

    pc.m_frontWheels = m_scene->AddEntity(pc.m_root);
    auto wheel_renderer = pc.m_frontWheels->AddComponent<MeshRendererComponent>();
    pc.m_frontWheels->GetComponent<Transform>()->SetLocalPosition({ 0, -1, 0.26f });
    wheel_renderer->SetMaterial(car_material);
    wheel_renderer->SetMesh(m_fiatWheelsModel);

    pc.m_backWheels = m_scene->AddEntity(pc.m_root);
    wheel_renderer = pc.m_backWheels->AddComponent<MeshRendererComponent>();
    pc.m_backWheels->GetComponent<Transform>()->SetLocalPosition({ 0, 0.83f, 0.26f });
    wheel_renderer->SetMaterial(car_material);
    wheel_renderer->SetMesh(m_fiatWheelsModel);

    pc.m_cameraAttachPoint = m_scene->AddEntity(pc.m_root);
    pc.m_cameraAttachPoint->GetComponent<Transform>()->SetLocalPosition({ 0, 3.2f, 2.2f });
    pc.m_cameraAttachPoint->GetComponent<Transform>()->SetLocalOrientationEuler({ 86, 0, 180 });

    auto carticle = pc.m_root->AddComponent<RigidbodyComponent>();
    carticle->SetMass(k_carMass);
    carticle->SetAcceleration({ 0, 0, -42.0f });
    //carticle->SetInverseInertiaTensor(glm::dmat3(0.0));
    carticle->SetCuboidInertiaTensor(glm::vec3(1.56f, 3.05f, 1.22f));

    auto car_box = pc.m_root->AddComponent<ColliderComponent>();
	car_box->SetOBBCollider(carticle, glm::dmat4(1), glm::vec3(0.73f, 1.5025f, 0.61f), m_collisionHandler.get());
    carticle->SetOffset(glm::vec3(0.f, 0.f, 0.61f));
    carticle->GetParticle()->SetRestitution(0.4f);

    auto car_sphere = pc.m_root->AddComponent<ColliderComponent>();
    car_sphere->SetSphereCollider(carticle, glm::dmat4(1), 0.75f, m_playerCollisionHandler.get());

    ///Drag stuff
    auto force_registry_component = pc.m_root->AddComponent<ForceRegistryComponent>();
    
    auto carponent = pc.m_root->AddComponent<ForceGeneratorComponent>();
    carponent->SetDragGenerator(.0f, 0.0f, 0.9f, 0.9f);

    force_registry_component->Add(pc.m_root->GetComponent<ParticleComponent>()->GetParticle(), carponent->GetGenerator());

    return pc;
}

void JetballGame::ResetPlayer(PlayerController& player, glm::vec2 fieldPosition)
{
    if (fieldPosition.x < 0.0f)
        player.m_root->GetComponent<Transform>()->SetLocalOrientationEuler({ 0, 0, 90 });
    else
        player.m_root->GetComponent<Transform>()->SetLocalOrientationEuler({ 0, 0, -90 });
    player.m_root->GetComponent<Transform>()->SetLocalPosition(glm::vec3(fieldPosition, 1.0f));
    player.m_root->GetComponent<RigidbodyComponent>()->SetVelocity(glm::vec3(0));
    player.m_root->GetComponent<RigidbodyComponent>()->SetAngularVelocity(glm::vec3(0));
    player.m_boostCooldown = 0.0f;
    player.m_jumpCooldown = 0.0f;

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
    player.m_frontWheels->GetComponent<Transform>()->RotateLocal({ 80 * deltaTime * forwards_speed, 0, 0 });
    player.m_backWheels->GetComponent<Transform>()->RotateLocal({ 80 * deltaTime * forwards_speed, 0, 0 });

    // apply steering
    //player.m_root->GetComponent<Transform>()->RotateLocal({ 0, 0, -steering.m_leftRightSteer * 40.0f * deltaTime * glm::clamp(forwards_speed, -2.0f, 2.0f) });
    particle->AddTorque({ 0., 0., -steering.m_leftRightSteer * 400.0 * glm::clamp(forwards_speed, -2.0f, 2.0f) });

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

void JetballGame::CreateBall()
{
    //create the ball
	auto ballMat = std::make_shared<Material>(m_psxShader, false, false, true, true);
	ballMat->GetUniforms()->SetTexture(1, Texture::LoadImage("res://textures/balls_tex.png"));
	m_ball = m_scene->AddEntity();
	auto ballObj = m_ball->AddComponent<MeshRendererComponent>();
	ballObj->SetMaterial(ballMat);
	ballObj->SetMesh(Mesh::LoadOBJ("res://models/balls.obj"));
	m_ball->GetComponent<Transform>()->SetLocalScale({ 0.04f, 0.04f, 0.04f });
	m_ball->GetComponent<Transform>()->SetLocalPosition({ 0, 0, 2.0f });
	auto ballPart = m_ball->AddComponent<RigidbodyComponent>();
    ballPart->SetMass(10.f);
    ballPart->SetSphereInertiaTensor(2.0f);
    ballPart->SetAcceleration({ 0, 0, -42.0f });
    //ballPart->SetOffset(glm::vec3(47.25f, 47.25f, 47.25f) * 0.04f);
    auto ballCol = m_ball->AddComponent<ColliderComponent>();
	ballCol->SetSphereCollider(ballPart, glm::dmat4(1), 2.0f, m_collisionHandler.get());

    auto ballDrag = m_ball->AddComponent<ForceGeneratorComponent>();
    ballDrag->SetDragGenerator(0.02f, 0.001f);
    auto ballFR = m_ball->AddComponent<ForceRegistryComponent>();
    ballFR->Add(ballPart->GetParticle(), ballDrag->GetGenerator());

	auto ballTrigger = m_ball->AddComponent<TriggerTransmitter>();
	ballTrigger->m_transmitterBoundingBox = glm::vec3(0.04f);
}

void JetballGame::ResetBall()
{
    m_ball->GetComponent<Transform>()->SetLocalPosition({ 0, 0, 3.0f });
    m_ball->GetComponent<Transform>()->SetLocalOrientationEuler(glm::vec3(0));
    m_ball->GetComponent<RigidbodyComponent>()->SetVelocity(glm::vec3(0));
    m_ball->GetComponent<RigidbodyComponent>()->SetAngularVelocity(glm::vec3(0));
}

void JetballGame::ResetGame()
{
    if (!m_ball)
        CreateBall();
    if (!m_player.m_root)
	    m_player = CreatePlayer();
    if (!m_player2.m_root)
        m_player2 = CreatePlayer();

    if (!m_player2.m_root->GetComponent<AudioComponent>())
    {
	   auto comp = m_player2.m_root->AddComponent<AudioComponent>();
        comp->SetAudioClip("res://audio/CarNoise.wav");
		comp->Loop(true);
        comp->Spatial(true);
        comp->SetMaxSpatialDistance(100.0f);
        comp->SetVolumeMultipler(5.0f);
    }

    m_player2.m_root->GetComponent<AudioComponent>()->PlayOnAwake(true);


    ResetPlayer(m_player, { 28, 0 });
    ResetPlayer(m_player2, { -28, 0 });
    ResetBall();
    UpdateScore(-m_score);
}

void JetballGame::CreateArenaCollision()
{
    auto nzWall = m_scene->AddEntity();
	m_collisionHandler = nzWall->AddComponent<CollisionHandlerComponent>();
    m_playerCollisionHandler = nzWall->AddComponent<CollisionHandlerComponent>();
	nzWall->AddComponent<ColliderComponent>()->SetPlaneCollider(0.0f, { 0, 0, 1 }, m_collisionHandler.get());

    m_scene->AddEntity()->AddComponent<ColliderComponent>()->SetPlaneCollider(-80.0f, { -1, 0, 0 }, m_collisionHandler.get());
    m_scene->AddEntity()->AddComponent<ColliderComponent>()->SetPlaneCollider(-80.0f, { 1, 0, 0 }, m_collisionHandler.get());
    m_scene->AddEntity()->AddComponent<ColliderComponent>()->SetPlaneCollider(-45.0f, { 0, -1, 0 }, m_collisionHandler.get());
    m_scene->AddEntity()->AddComponent<ColliderComponent>()->SetPlaneCollider(-45.0f, { 0, 1, 0 }, m_collisionHandler.get());
}
