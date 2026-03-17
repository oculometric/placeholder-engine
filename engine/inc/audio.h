#pragma once
#include <common.h>
#include <queue>
#include <map>
#include <component.h>


struct ma_engine;

struct ma_sound;

struct ma_decoder;

namespace PEngine
{
	class Engine;

	

	class AudioClip
	{
	public:
		DELETE_COPY_AND_MOVE(AudioClip);
		~AudioClip();
		static std::shared_ptr<AudioClip> LoadAudioClip(const std::string& audioResourcePathway);
		std::vector<uint8_t> GetRawAudioData();
		std::string GetSoundResourcePathway();
		void Play() const;
		bool IsLooping() const;
				void ToggleLooping();

		std::unique_ptr<ma_sound> m_sound;
		std::unique_ptr<ma_decoder> m_decoder;

	private:
		AudioClip() = default;
		std::weak_ptr<AudioClip> self;

		std::vector<uint8_t> m_rawAudioData;
		std::string m_audioResourcePathway;

		bool looping = false;
	};

	class AudioComponent : public Component
	{
	private:
		std::shared_ptr<AudioClip> m_audioClip;

	public:
		
	};

	class AudioServer
	{
		friend class Engine;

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


		static void PlayAndAddToAudioQueue(const std::shared_ptr<AudioClip>& audioClip);
		static AudioServer* GetInstance();
		static std::shared_ptr<AudioClip> GetDefaultEngineSound(EngineDevelopmentSounds sound);

		ma_engine* m_audioEngine;

	private:
		DELETE_COPY_AND_MOVE(AudioServer);

		AudioServer() = default;
		~AudioServer() = default;

		static bool Init();
		static bool LoadDefaultEngineAudio();
		static void Update();
		static void Destroy();

		std::vector<ma_sound*> m_audioVector;
		std::map<EngineDevelopmentSounds,std::shared_ptr<AudioClip>> m_defaultAudioClips;

	};
}