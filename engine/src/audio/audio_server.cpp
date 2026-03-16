#include <audio.h>
#include <logger.h>
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>

using namespace PEngine;

static AudioServer* s_instance = nullptr;

AudioServer* AudioServer::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new AudioServer();
	}

	return s_instance;
}

bool AudioServer::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("AudioServer Failed To Init");
		return false;
	}
	
	s_instance->m_audioEngine = std::make_unique<ma_engine>();

	s_instance->m_decoder = std::make_unique<ma_decoder>();

		// Initialize audio engine
	if (ma_engine_init(NULL, s_instance->m_audioEngine.get()) != MA_SUCCESS) 
	{
		LOG_CRITICAL("AudioServer's Audio Engine Failed To Init");
		return false;
	}

	std::shared_ptr<AudioClip> endSoundClip;
	endSoundClip->SetAudioClip("res://audio/Start.wav");
	s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::End, endSoundClip);


	//std::vector<uint8_t> data = Filesystem::Load("res://audio/Start.wav");

	//auto result = ma_decoder_init_memory(data.data(), data.size(), nullptr, s_instance->m_decoder.get());
	//ma_sound sound;
	//auto result2 = ma_sound_init_from_data_source(s_instance->m_audioEngine.get(), s_instance->m_decoder.get(), 0, nullptr, &sound);
	//auto result3 = ma_sound_start(&sound);
	//while (!ma_sound_at_end(&sound))
	//	LOG_WARNING("sound is playing");
	//ma_sound_uninit(&sound);
	

	LOG_SUCCESS("Audio Server Init Success!");

	return true;
}

void AudioServer::AddToAudioQueue( AudioClip& audioClip, const AudioClipSettings& audioClipSettings)
{
	if (audioClip.GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip not added to queue since it was empty!");
		return;
	}

	s_instance->m_audioQueue.emplace(audioClip, audioClipSettings);
}

void AudioServer::Update()
{
	for (size_t i = 0; i < s_instance->m_audioQueue.size(); i++)
	{



	}
}

void AudioServer::Destroy()
{
	if (AudioServer::GetInstance() == nullptr)
	{
		LOG_WARNING("Audio Server has already been shutdown! Did you mean to call destroy?");
		return;
	}

	ma_engine_uninit(s_instance->m_audioEngine.get());
	ma_decoder_uninit(s_instance->m_decoder.get());
	delete s_instance;
	s_instance = nullptr;

	LOG_SUCCESS("Audio Server Has Been Shut Down!");
}