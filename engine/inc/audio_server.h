#pragma once
#include <common.h>
#include <queue>

struct ma_engine;

struct ma_sound;

namespace PEngine
{
	class AudioComponent;

	class Engine;

	class AudioServer
	{
		friend Engine;

	private:
		DELETE_COPY_AND_MOVE(AudioServer);
		
		AudioServer() = default;
		~AudioServer() = default;
	
		static AudioServer* GetInstance();
		static bool Init();
		static void Update();
		static void Destroy();

		std::queue<std::shared_ptr<AudioComponent>> m_audioQueue;

	
		ma_engine* m_audioEngine;


	public:
	};
}