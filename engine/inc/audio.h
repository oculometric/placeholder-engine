#pragma once
#include <common.h>
#include <queue>
#include <map>
#include <component.h>
#include <glm/vec3.hpp>


struct ma_engine;

struct ma_sound;

struct ma_decoder;



namespace PEngine
{
	class Engine;
	class AudioComponent;
	class Transform;

	struct AudioClipSettings
	{
		AudioClipSettings() = default;
		bool m_looping = false;
		bool m_paused = false;
		bool m_playOnAwake = false;
		bool m_stop = false;

		bool m_spatial = false;
		float m_maxDistance = 50.0f;
		glm::vec3 m_position = { 0.f, 0.f, 0.f };
	};

	class AudioClip
	{
		friend class AudioComponent;

	public:
		DELETE_COPY_AND_MOVE(AudioClip);

		static std::shared_ptr<AudioClip> Init(const std::string& audioResourcePathway);
		std::vector<uint8_t>& GetRawAudioData();
		std::string GetSoundResourcePathway();
		void Play();
		~AudioClip() = default;
		AudioClipSettings audioClipSettings;

	private:
		AudioClip() = default;
		std::vector<uint8_t> m_rawAudioData;
		std::string m_audioResourcePathway;
		std::weak_ptr<AudioClip> m_selfRef;
	};

	class AudioComponent : public Component
	{
		DELETE_COPY_AND_MOVE(AudioComponent);

	private:
		std::shared_ptr<AudioClip> m_audioClip;
		bool CheckValidAudioClip();
		void Update(float deltaTime) override;
		void MarkClipForUpdate();

	public:
		void PlayAudioClipInstance();
		void Pause(bool pause);
		void SetAudioClip(const std::string& audioResourcePathway);
		void SetAudioClip(std::shared_ptr<AudioClip> audioClip);
		void Spatial(bool spatial);
		void SetMaxSpatialDistance(float maxDistance);
		float GetMaxSpatialDistance();
		bool IsSpatial();
		void Loop(bool loop);
		bool IsLooping();
		bool IsPaused();
		bool IsClipInAudioQueue();
		void Stop();
		void PlayOnAwake(bool playonawake);
		AudioComponent() = default;
		~AudioComponent() = default;

	};

	class AudioInstance
	{
		DELETE_COPY_AND_MOVE(AudioInstance);

	public:
		static std::shared_ptr<AudioInstance> CreateAudioInstance(std::shared_ptr<AudioClip> audioclip);
		AudioInstance() = default;
		~AudioInstance();
		ma_sound* GetSound();
		ma_decoder* GetDecoder();
		std::string GetSoundResourcePathway();
		glm::vec3 GetPosition();
		void SetPosition(glm::vec3 position);
		float GetMaxDistance();
		void SetMaxDistance(float maxDistance);
		void UpdateSpatialisation(bool update, glm::vec3 newPosition);
		void SetPaused(bool paused);
	private:
		bool m_soundInit;
		bool m_decoderInit;
		glm::vec3 m_position;
		float m_maxDistance;
		ma_sound* m_sound;
		ma_decoder* m_decoder;
		std::string m_audioResourcePathway;
	};

	class AudioServer
	{
		friend class Engine;
		friend class AudioInstance;
	public:
		enum EngineDevelopmentSounds
		{
			End,
			Fullscreen,
			GizmoPick,
			LightSelect,
			LightDeselect,
			ObjectSelect,
			ObjectDeselect,
			ResetCamera,
			Start,
			Teleport
		};


		static void CreateInstanceAndAddToAudioQueue(std::shared_ptr<AudioClip> audioClip);
		static std::shared_ptr<AudioClip> GetDefaultEngineSound(EngineDevelopmentSounds sound);
		static void AddToAudioClipSettingsUpdateVector(std::pair < std:: string,AudioClipSettings* > stringKeyandSettings);
		static bool IsAudioInstanceInQueue(std::shared_ptr<AudioClip> audioClip);
		ma_engine* m_audioEngine;

	private:
		DELETE_COPY_AND_MOVE(AudioServer);

		AudioServer() = default;
		~AudioServer() = default;

		static bool Init();
		static bool LoadDefaultEngineAudio();
		static void Update(Transform* cameraTransform);
		static void Destroy();
		static AudioServer* GetInstance();

		std::vector<	std::shared_ptr<AudioInstance>> m_audioInstanceVector;
		std::unordered_map< std::string, AudioClipSettings*> m_audioClipSettingsUpdateVector;
		glm::vec3 m_listenerPosition;
		std::map<EngineDevelopmentSounds, std::shared_ptr<AudioClip>> m_defaultAudioClips;

	};
}