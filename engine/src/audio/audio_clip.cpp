#include <audio.h>
#include <filesystem.h>
#include <logger.h>

using namespace PEngine;

std::shared_ptr<AudioClip> AudioClip::Init(const std::string& audioResourcePathway)
{
	std::shared_ptr<AudioClip> clip = std::shared_ptr<AudioClip>(new AudioClip());
	clip->m_audioResourcePathway = audioResourcePathway;
	clip->m_rawAudioData = Filesystem::Load(clip->m_audioResourcePathway);
	if (clip->m_rawAudioData.empty())
	{
		LOG_WARNING("Audio Clip: " + audioResourcePathway + " could not be loaded!");
		clip->m_rawAudioData = Filesystem::Load("res://audio/MissingAudio.wav");

		if (clip->m_rawAudioData.empty())
		{
			LOG_CRITICAL("Fallback Audio Clip: res://audio/MissingAudio.wav could not be loaded!");
		}
	}
	clip->m_selfRef = clip;
	return clip;
}

std::vector<uint8_t>& AudioClip::GetRawAudioData()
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

void AudioClip::Play()
{
	AudioServer::CreateInstanceAndAddToAudioQueue(m_selfRef.lock());
}

