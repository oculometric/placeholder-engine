#include "game2D.h"

void Game2D::Update()
{
	float deltaTime = static_cast<float>(Engine::GetDeltaTime());

	//Networking update;
	Networking.Update();

	if (!m_players.empty())
	{

		//Player movement update
		auto rb = GetPlayer()->GetComponent<ParticleComponent>();

		//GetPlayer()->GetComponent<Transform>()->SetLocalOrientationEuler(glm::vec3());

		rb->SetMass(1);

		if (Input::IsKeyHeld(Input::KEY_A))
		{
			rb->AddForce({ -5,0,0 });
		}

		if (Input::IsKeyHeld(Input::KEY_D))
		{
			rb->AddForce({ 5,0,0 });
		}


		if (Input::IsKeyHeld(Input::KEY_W))
		{
			rb->AddForce({ 0,5,0 });
		}

		float mag = glm::length(rb->GetVelocity());

		timeSinceUpdate += deltaTime;

		if (mag > 0.0f)
		{
			if (timeSinceUpdate > 0.0f)
			{
				auto pos = GetPlayer()->GetComponent<Transform>()->GetWorldPosition();
				Networking.client.SendPlayerPos(pos.x, pos.y, pos.z);
				timeSinceUpdate = 0.0f;
			}
		}


	}
}

void Game2D::FixedUpdate()
{

}