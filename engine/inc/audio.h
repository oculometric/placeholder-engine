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
	class AudioComponent;

	struct AudioClipSettings
	{
		AudioClipSettings() = default;
		bool m_looping = false;
	};

	class AudioClip
	{
		friend class AudioComponent;

	public:
		DELETE_COPY_AND_MOVE(AudioClip);

		static std::shared_ptr<AudioClip> Init(const std::string& audioResourcePathway);
		std::vector<uint8_t>& GetRawAudioData();
		std::string GetSoundResourcePathway();
		void Play() const;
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


		static void CreateInstanceAndAddToAudioQueue(std::shared_ptr<AudioClip> audioClip);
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
		static AudioServer* GetInstance();

		std::vector<std::pair<ma_decoder*,ma_sound*>> m_audioVector;
		std::map<EngineDevelopmentSounds, std::shared_ptr<AudioClip>> m_defaultAudioClips;

	};
}