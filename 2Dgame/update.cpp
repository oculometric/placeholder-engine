#include "game2D.h"

void Game2D::Update()
{
	float deltaTime = static_cast<float>(Engine::GetDeltaTime());

	//Networking update;
	Networking.Update();

	if (!m_players.empty())
	{
		
		//Player movement update
		auto rb = GetPlayer()->GetComponent<RigidbodyComponent>();

		rb->SetMass(1);

		if (Input::IsKeyHeld(Input::KEY_A))
		{
			rb->AddForce({ -10,0,0 });
		}

		if (Input::IsKeyHeld(Input::KEY_D))
		{
			rb->AddForce({ 10,0,0 });
		}
		
		float mag = glm::length(rb->GetVelocity());

		if (mag > 0.1f)
		{
			auto pos = GetPlayer()->GetComponent<Transform>()->GetPosition();
			Networking.client.SendPlayerPos(pos.x, pos.y, pos.z);
		}

	
	}
}