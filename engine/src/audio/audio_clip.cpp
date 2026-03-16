#include <audio.h>
#include <filesystem.h>
#include <logger.h>
#include <miniaudio.h>

using namespace PEngine;

bool AudioClip::SetAudioClip(std::string audioResourcePathway)
{
	m_audioResourcePathway = audioResourcePathway;
	m_rawAudioData = Filesystem::Load(m_audioResourcePathway);

	if (m_rawAudioData.empty())
	{
		LOG_WARNING("Audio Clip could not be loaded! Did you type the audio pathway wrong?");
		return false;
	}

	ma_result result = ma_decoder_init_memory(m_rawAudioData.data(), m_rawAudioData.size(), nullptr, AudioServer::GetInstance()->m_decoder.get());

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be decoded from raw data");
		return false;
	}

	result = ma_sound_init_from_data_source(AudioServer::GetInstance()->m_audioEngine.get(), AudioServer::GetInstance()->m_decoder.get(), 0, nullptr, m_sound.get());

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be created from raw data");
		return false;
	}

	LOG_SUCCESS("Audio Clip: " + audioResourcePathway + " Loaded!");
	return true;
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
	AudioServer::AddToAudioQueue(*this, audioClipSettings);
}

void AudioClip::Play()
{
	AudioClipSettings settings;

	AudioServer::AddToAudioQueue(*this, settings);
}
