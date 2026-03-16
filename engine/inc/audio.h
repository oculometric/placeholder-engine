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
 
	struct AudioClipSettings
	{
		AudioClipSettings() = default;
		~AudioClipSettings() = default;
		
		//Empty for now

		bool looping = false;
		bool spatial = false;
	};

	class AudioClip
	{
	public:
		DELETE_COPY_AND_MOVE(AudioClip);
		~AudioClip();
		static std::shared_ptr<AudioClip> LoadAudioClip(std::string audioResourcePathway);
		std::vector<uint8_t> GetRawAudioData();
		std::string GetSoundResourcePathway();
		void Play(AudioClipSettings audioClipSettings);
		void Play();
		std::vector<ma_sound> m_sound;

	private:
		AudioClip() = default;

		std::weak_ptr<AudioClip> self;

		std::vector<uint8_t> m_rawAudioData;
		std::string m_audioResourcePathway;
	};

	class AudioComponent : public Component
	{
	private:


	public:
		std::shared_ptr<AudioClip> m_audioClip;
		AudioClipSettings m_audioSettings;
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


		static void AddToAudioQueue( std::shared_ptr<AudioClip> audioClip, const AudioClipSettings& audioClipSettings);
		static AudioServer* GetInstance();


		ma_engine* m_audioEngine;

		ma_decoder* m_decoder;
	private:
		DELETE_COPY_AND_MOVE(AudioServer);

		AudioServer() = default;
		~AudioServer() = default;

		static bool Init();
		static bool LoadDefaultEngineAudio();
		static void Update();
		static void Destroy();

		std::vector<std::pair<std::shared_ptr<AudioClip>,AudioClipSettings>> m_audioVector;

		std::map<EngineDevelopmentSounds,std::shared_ptr<AudioClip>> m_defaultAudioClips;

	};
}