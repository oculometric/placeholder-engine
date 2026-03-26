#include <audio.h>
#include <logger.h>
#include <miniaudio.h>

using namespace PEngine;

AudioInstance::AudioInstance(std::shared_ptr<AudioClip> audioclip)
{
	m_audioResourcePathway = audioclip->GetSoundResourcePathway();

	if (audioclip->GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip: " + audioclip->GetSoundResourcePathway() + " not added to queue since it was empty!");
		return;
	}

	m_decoder = new ma_decoder();

	ma_result result = ma_decoder_init_memory(audioclip->GetRawAudioData().data(), audioclip->GetRawAudioData().size(), nullptr, m_decoder);

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Decoder could not be decoded from raw data");
		return;
	}

	m_decoderInit = true;

	m_sound = new ma_sound();

	result = ma_sound_init_from_data_source(AudioServer::GetInstance()->m_audioEngine, m_decoder, 0, nullptr, m_sound);

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be created from raw data");
		return;
	}

	m_soundInit = true;
}

std::string AudioInstance::GetSoundResourcePathway()
{
	if (m_audioResourcePathway.empty())
	{
		LOG_WARNING("This Audio Clip resource pathway is empty!");
	}

	return m_audioResourcePathway;
}

ma_decoder* AudioInstance::GetDecoder()
{
	if (!m_decoderInit)
	{
		LOG_WARNING("Audio Clip Instance decoder is not Init!");
		return nullptr;
	}

	return m_decoder;
}

ma_sound* AudioInstance::GetSound()
{
	if (!m_soundInit)
	{
		LOG_WARNING("Audio Clip Instance sound is not Init!");
		return nullptr;
	}
	return m_sound;
}

AudioInstance::~AudioInstance()
{
	if (m_decoderInit)
	{
		ma_decoder_uninit(m_decoder);
		delete m_decoder;
		m_decoder = nullptr;
	}

	if (m_soundInit)
	{
		ma_sound_uninit(m_sound);
		delete m_sound;
		m_sound = nullptr;
	}
}