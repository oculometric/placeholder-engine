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
		//Empty for now
	};

	class AudioClip
	{
	public:
		bool SetAudioClip(std::string audioResourcePathway);
		std::vector<uint8_t> GetRawAudioData();
		std::string GetSoundResourcePathway();
		void Play(AudioClipSettings audioClipSettings);
		void Play();

	private:
		std::vector<uint8_t> m_rawAudioData;
		std::string m_audioResourcePathway;
		std::shared_ptr<ma_sound> m_sound;

	};

	class AudioComponent : public Component
	{
	private:


	public:
		AudioClip m_audioClip;
		AudioClipSettings m_audioSettings;
	};

	class AudioServer
	{
		friend Engine;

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


		static	void AddToAudioQueue( AudioClip& audioClip, const AudioClipSettings& audioClipSettings);
		static AudioServer* GetInstance();


		std::unique_ptr<ma_engine> m_audioEngine;

		std::unique_ptr<ma_decoder> m_decoder;
	private:
		DELETE_COPY_AND_MOVE(AudioServer);

		AudioServer() = default;
		~AudioServer() = default;

		static bool Init();
		static void Update();
		static void Destroy();

		std::queue<std::pair<std::shared_ptr<AudioClip>,AudioClipSettings>> m_audioQueue;

		std::map<EngineDevelopmentSounds, std::shared_ptr<AudioClip>> m_defaultAudioClips;

	};
}