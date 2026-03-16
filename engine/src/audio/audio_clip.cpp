#include <audio.h>
#include <filesystem.h>
#include <logger.h>
#include <miniaudio.h>

using namespace PEngine;

std::shared_ptr<AudioClip> AudioClip::LoadAudioClip(std::string audioResourcePathway)
{
	auto clip = std::shared_ptr<AudioClip>(new AudioClip());
	clip->m_sound.resize(1);
	clip->m_audioResourcePathway = audioResourcePathway;
	clip->m_rawAudioData = Filesystem::Load(clip->m_audioResourcePathway);
	clip->self = clip;

	if (clip->m_rawAudioData.empty())
	{
		LOG_WARNING("Audio Clip could not be loaded! Did you type the audio pathway wrong?");
		return nullptr;
	}

	ma_result result = ma_decoder_init_memory(clip->m_rawAudioData.data(), clip->m_rawAudioData.size(), nullptr, AudioServer::GetInstance()->m_decoder);

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be decoded from raw data");
		return nullptr;
	}

	result = ma_sound_init_from_data_source(AudioServer::GetInstance()->m_audioEngine, AudioServer::GetInstance()->m_decoder, 0, nullptr, clip->m_sound.data());

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be created from raw data");
		return nullptr;
	}

	LOG_SUCCESS("Audio Clip: " + audioResourcePathway + " Loaded!");
	return clip;
}

std::vector<uint8_t> AudioClip::GetRawAudioData()
{
	if (m_rawAudioData.empty())
	{
		LOG_WARNING("This Audio Clip raw data is empty!");
	}

	return m_rawAudioData;
}

std::string AudioClip::GetSoundResourcePathway()
{
	if (m_audioResourcePathway.empty())
	{
		LOG_WARNING("This Audio Clip resource pathway is empty!");
	}

	return m_audioResourcePathway;
}

void AudioClip::Play(AudioClipSettings audioClipSettings)
{
	AudioServer::AddToAudioQueue(self.lock(), audioClipSettings);
}

void AudioClip::Play()
{
	AudioClipSettings settings;

	AudioServer::AddToAudioQueue(self.lock(), settings);
}


 AudioClip::~AudioClip()
{
	ma_sound_uninit(m_sound.data());
}