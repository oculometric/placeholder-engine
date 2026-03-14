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
	private:


	public:

	};

	class AudioComponent : public Component
	{
	private:

		AudioClip m_audioClip;

	public:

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

	private:
		DELETE_COPY_AND_MOVE(AudioServer);

		AudioServer() = default;
		~AudioServer() = default;

		static AudioServer* GetInstance();
		static bool Init();
		static void Update();
		static void Destroy();

		std::queue<std::shared_ptr<AudioComponent>> m_audioQueue;

		std::unique_ptr<ma_engine> m_audioEngine;

		std::unique_ptr<ma_decoder> m_decoder;

	
	};
}