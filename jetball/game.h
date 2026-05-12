#pragma once

#include <PEngine.h>
#include <trigger.h>

#include "AINavagation/ai_nav_playerControlerAgent.h"

using namespace PEngine;

struct PlayerController
{
	std::shared_ptr<Entity> m_root;
	std::shared_ptr<Entity> m_cameraAttachPoint;
	std::shared_ptr<Entity> m_frontWheels;
	std::shared_ptr<Entity> m_backWheels;
	float m_jumpCooldown = 0.0f;
	float m_boostCooldown = 0.0f;
};

struct PlayerSteering
{
    float m_leftRightSteer = 0;
    float m_rollSteer = 0;
    float m_pitchSteer = 0;
    float m_accelerator = 0;
    float m_brake = 0;
    bool m_jump = false;
    bool m_boost = false;
};


class JetballGame : public Application
{
private:
    std::shared_ptr<Shader> m_psxShader;
	std::shared_ptr<Texture> m_fiatTexture;
	std::shared_ptr<Mesh> m_fiatModel;
	std::shared_ptr<Mesh> m_fiatWheelsModel;

	std::shared_ptr<Scene> m_scene;
	std::shared_ptr<Scene> m_startScene;

	bool m_inOptionsMenu = false;

	int m_maxTime = 30; //max time in seconds
	int m_currentTime = 0; //current amount of time that's elapsed
	std::shared_ptr<Timer> m_timer;
	TextComponent* m_timerText = nullptr;

	int m_score = 0;
	TextComponent* m_scoreText = nullptr;

	TextComponent* m_masterAudioText = nullptr;

	PlayerController m_player;
	PlayerController m_player2;
	std::shared_ptr<Entity> m_ball;
	std::shared_ptr<Entity> m_triggerA;
	std::shared_ptr<Entity> m_triggerB;

	std::shared_ptr<CollisionHandlerComponent> m_collisionHandler;
	std::shared_ptr<CollisionHandlerComponent> m_playerCollisionHandler;

	std::shared_ptr<game::AI::ai_nav_playerControlerAgent> m_AiChaAgent = nullptr;
	static JetballGame* m_instance;
	bool m_gameRunning = false; //states if player is in game scene
	bool m_gameEnded = false; //states if the player is/isn't on win screen
	bool m_gamePaused = false; //states if game is paused

public:
	static JetballGame* GetInstance();

	JetballGame() { m_instance = this; }
	~JetballGame() override {};

    void Awake() override;
	void Update() override;
	void MainMenuUpdate();
	void GameMenuUpdate();
	void GameUpdate();
	void SetupUI();
	void SetupIconTranslations();

	void SwitchToMainScene(const Event<ButtonEventTypes>& event);
	void SwitchToStartScene(const Event<ButtonEventTypes>& event);
	void BackToStartScene(const Event<ButtonEventTypes>& event);
	void LoadStartScene();
	void SwitchToGame(const Event<ButtonEventTypes>& event);
	void ResumeGame(const Event<ButtonEventTypes>& event);
	void DisplayOptions(const Event<ButtonEventTypes>& event);
	void DisplayPauseScreen(const bool visible);
	void ToggleFullScreen(const Event<ButtonEventTypes>& event);
	void OffsetAudio(const float offset);
	void IncreaseAudio(const Event<ButtonEventTypes>& event);
	void DecreaseAudio(const Event<ButtonEventTypes>& event);
	void StartGame();
	void CloseGame(const Event<ButtonEventTypes>& event);
	void EndGame();

	void UpdateTimer();
	void UpdateScore(int scoreOffset);

	void ResetBall();

private:

	void LoadResources();
	PlayerController CreatePlayer();
	void ResetPlayer(PlayerController& player, glm::vec2 fieldPosition);
	void CreateBall();
	void ResetGame();
    void SteerPlayer(PlayerController& player, const PlayerSteering& steering, float deltaTime);

	void CreateTriggers();
	void CreateArenaCollision();
};
