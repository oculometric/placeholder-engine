#include <audio.h>
#include <filesystem.h>
#include <logger.h>

using namespace PEngine;



std::shared_ptr<AudioClip> AudioClip::Init(const std::string& audioResourcePathway)
{
	std::shared_ptr<AudioClip> clip = std::shared_ptr<AudioClip>(new AudioClip());
	clip->m_audioResourcePathway = audioResourcePathway;
	clip->m_rawAudioData = Filesystem::Load(clip->m_audioResourcePathway);
	clip->m_selfRef = clip;
	return clip;
}
//std::shared_ptr<AudioClip> AudioClip::LoadAudioClip(const std::string& audioResourcePathway)
//{
//	auto clip = std::shared_ptr<AudioClip>(new AudioClip());
//	clip->m_sound = std::make_unique<ma_sound>();
//	clip->m_decoder = std::make_unique<ma_decoder>();
//	clip->m_audioResourcePathway = audioResourcePathway;
//	clip->m_rawAudioData = Filesystem::Load(clip->m_audioResourcePathway);
//	clip->self = clip;
//
//	if (clip->m_rawAudioData.empty())
//	{
//		LOG_WARNING("Audio Clip could not be loaded! Did you type the audio pathway wrong?");
//		return nullptr;
//	}
//
//
//	ma_result result = ma_decoder_init_memory(clip->m_rawAudioData.data(), clip->m_rawAudioData.size(), nullptr, clip->m_decoder.get());
//
//	if (result != MA_SUCCESS)
//	{
//		LOG_WARNING("Audio Clip could not be decoded from raw data");
//		return nullptr;
//	}
//
//	result = ma_sound_init_from_data_source(AudioServer::GetInstance()->m_audioEngine, clip->m_decoder.get(), 0, nullptr, clip->m_sound.get());
//
//	if (result != MA_SUCCESS)
//	{
//		LOG_WARNING("Audio Clip could not be created from raw data");
//		return nullptr;
//	}
//
//	LOG_SUCCESS("Audio Clip: " + audioResourcePathway + " Loaded!");
//	return clip;
//}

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

void AudioClip::Play() const
{
	AudioServer::CreateInstanceAndAddToAudioQueue(m_selfRef.lock());
}

//void AudioClip::ToggleLooping()
//{
	//if (looping)
	//{
	//	looping = false;
	//	ma_sound_set_looping(m_sound.get(), false);

	//}
	//else
	//{
	//	looping = true;
	//	ma_sound_set_looping(m_sound.get(), true);

	//}
//}
//bool AudioClip::IsLooping() const
//{
//	return looping;
//}

// AudioClip::~AudioClip()
//{
//
//	//ma_decoder_uninit(m_decoder.get());
//	//ma_sound_uninit(m_sound.get());
//}