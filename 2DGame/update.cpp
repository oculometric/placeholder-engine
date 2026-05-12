#include "game2D.h"

void Game2D::Update()
{
	float deltaTime = static_cast<float>(Engine::GetDeltaTime());

	//Networking update;
	Networking.Update();

	if (!m_entities.empty())
	{


		glm::vec3 playerPos = GetPlayer()->GetComponent<Transform>()->GetWorldPosition();
		
		for (auto player : m_entities)
		{
			auto pvel = player->GetComponent<ParticleComponent>()->GetVelocity();
			pvel *= 0.9;
			player->GetComponent<ParticleComponent>()->SetVelocity(pvel);
		}

		//Player movement update
		auto rb = GetPlayer()->GetComponent<ParticleComponent>();

		//GetPlayer()->GetComponent<Transform>()->SetOrientation(glm::vec3());

		rb->SetMass(1);

		if (Input::IsKeyHeld(Input::KEY_A))
		{
			rb->AddForce({ -20,0,0 });
		}

		if (Input::IsKeyHeld(Input::KEY_D))
		{
			rb->AddForce({ 20,0,0 });
		}
		

		if (Input::IsKeyPressed(Input::KEY_SPACE))
		{
			rb->AddForce({ 0,2000,0 });
		}

		float mag = glm::length(rb->GetVelocity());

		timeSinceUpdate += deltaTime;
		timeSinceBallUpdate += deltaTime;

		if (Networking.bHost)
		{
			if (m_ball->GetComponent<ParticleComponent>()->GetVelocity().length() > 1.0f)
			{
				if (timeSinceBallUpdate > 0.02)
				{
					Networking.client.UpdateBall(m_ball->GetComponent<Transform>()->GetLocalPosition().x, m_ball->GetComponent<Transform>()->GetLocalPosition().y);
					timeSinceBallUpdate = 0.0f;
				}
			}
		}

		if (mag > 0.3f)
		{
			if (timeSinceUpdate > 0.02f)
			{
				auto vel = GetPlayer()->GetComponent<ParticleComponent>();
				auto pos = GetPlayer()->GetComponent<Transform>()->GetWorldPosition();
				Networking.client.SendPlayerPos(pos.x, pos.y, pos.z, GetPlayer()->GetComponent<ParticleComponent>()->GetVelocity());
				timeSinceUpdate = 0.0f;
			}
		}

	
	}
}

void Game2D::FixedUpdate()
{
	
}