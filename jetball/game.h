#include <PEngine.h>

using namespace PEngine;

struct PlayerController
{
	std::shared_ptr<Entity> m_root;
	std::shared_ptr<Entity> m_cameraAttachPoint;
	std::shared_ptr<Entity> m_frontWheels;
	std::shared_ptr<Entity> m_backWheels;
};

struct PlayerSteering
{
    float m_leftRightSteer = 0;
    float m_rollSteer = 0;
    float m_pitchSteer = 0;
    float m_accelerator = 0;
    float m_brake = 0;
	float m_camYaw   = 0.0f;
	float m_camPitch = 20.0f;
	float m_camDistance = 8.0f;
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

	int m_maxTime = 10; //max time in seconds
	std::shared_ptr<Timer> m_timer;
	TextComponent* m_timerText = nullptr;
	
	int m_score = 0;
	TextComponent* m_scoreText = nullptr;

	TextComponent* m_masterAudioText = nullptr;

	PlayerController m_player;
	PlayerController m_player2;

	bool m_gameRunning = false;

public:
	~JetballGame() override {};

    void Awake() override;
	void Update() override;
	void MainMenuUpdate();
	void GameUpdate();
	void SetupUI();

	void SwitchToMainScene(const Event<ButtonEventTypes>& event);
	void SwitchToStartScene(const Event<ButtonEventTypes>& event);
	void DisplayOptions(const Event<ButtonEventTypes>& event);
	void ToggleFullScreen(const Event<ButtonEventTypes>& event);
	void OffsetAudio(const float offset);
	void IncreaseAudio(const Event<ButtonEventTypes>& event);
	void DecreaseAudio(const Event<ButtonEventTypes>& event);
	void StartGame();
	void CloseGame(const Event<ButtonEventTypes>& event);

private:
	void LoadResources();
	PlayerController CreatePlayer();
    void SteerPlayer(PlayerController& player, const PlayerSteering& steering, float deltaTime);

	void UpdateTimer();
	void UpdateScore(int scoreOffset);
};
