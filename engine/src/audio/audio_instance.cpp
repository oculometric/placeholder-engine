#include <audio.h>
#include <logger.h>
#include <miniaudio.h>

using namespace PEngine;

std::shared_ptr<AudioInstance> AudioInstance::CreateAudioInstance(std::shared_ptr<AudioClip> audioclip)
{
	std::shared_ptr<AudioInstance> instance = std::make_shared<AudioInstance>();

	instance->m_audioResourcePathway = audioclip->GetSoundResourcePathway();

	if (audioclip->GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip: " + audioclip->GetSoundResourcePathway() + " not added to queue since it was empty!");
		return nullptr;
	}

	instance->m_decoder = new ma_decoder();

	ma_result result = ma_decoder_init_memory(audioclip->GetRawAudioData().data(), audioclip->GetRawAudioData().size(), nullptr, instance->m_decoder);

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Decoder could not be decoded from raw data");
		return nullptr;
	}

	instance->m_decoderInit = true;

	instance->m_sound = new ma_sound();

	result = ma_sound_init_from_data_source(AudioServer::GetInstance()->GetAudioEngine(), instance->m_decoder, 0, nullptr, instance->m_sound);

	if (result != MA_SUCCESS)
	{
		LOG_WARNING("Audio Clip could not be created from raw data");
		return nullptr;
	}

	instance->m_soundInit = true;

	if (audioclip->m_audioClipSettings.m_looping)
	{
		ma_sound_set_looping(instance->GetSound(), true);
	}

	if (audioclip->m_audioClipSettings.m_spatial)
	{
		ma_sound_set_spatialization_enabled(instance->GetSound(), MA_TRUE);

	}
	else
	{
		ma_sound_set_spatialization_enabled(instance->GetSound(), MA_FALSE);

	}

	instance->SetLocalPosition(audioclip->m_audioClipSettings.m_position);

	instance->SetMaxDistance(audioclip->m_audioClipSettings.m_maxDistance);

	instance->SetVolumeMultipler(audioclip->m_audioClipSettings.m_volumeMultipler);

	instance->SetPitchMultipler(audioclip->m_audioClipSettings.m_pitchMultiplier);

	ma_sound_set_attenuation_model(instance->GetSound(), ma_attenuation_model_inverse);

	ma_sound_start(instance->GetSound());

	return instance;
}	

glm::vec3 AudioInstance::GetPosition()
{
	return m_position;
}

void AudioInstance::SetLocalPosition(glm::vec3 newPosition)
{
	m_position = newPosition;
	ma_sound_set_position(m_sound, m_position.x, m_position.y, m_position.z);
}

float AudioInstance::GetMaxDistance()
{
	return m_maxDistance;
}

void AudioInstance::SetMaxDistance(float maxDistance)
{
	m_maxDistance = maxDistance;
	ma_sound_set_max_distance(GetSound(), m_maxDistance);
}

void AudioInstance::SetVolumeMultipler(float volumeMultiplier)
{
	m_volumeMultiplier = volumeMultiplier;
	ma_sound_set_volume(GetSound(), 1.0f * m_volumeMultiplier); // This will get overidden the next frame anyway but just to be safe.
}

float AudioInstance::GetVolumeMultipler()
{
	return m_volumeMultiplier;
}

void AudioInstance::SetPitchMultipler(float pitchMultiplier)
{
	m_pitchMultiplier = pitchMultiplier;
	ma_sound_set_pitch(GetSound(), 1.0f * m_pitchMultiplier);
}

float AudioInstance::GetPitchMultipler()
{
	return m_pitchMultiplier;
}

void AudioInstance::UpdateSpatialisation(bool update, glm::vec3 newPosition)
{
	if (update)
	{
		if (!ma_sound_is_spatialization_enabled(GetSound())) ma_sound_set_spatialization_enabled(GetSound(), MA_TRUE);

		SetLocalPosition(newPosition);
	}
	else
	{
		if (ma_sound_is_spatialization_enabled(GetSound())) ma_sound_set_spatialization_enabled(GetSound(), MA_FALSE);
	}
}
void AudioInstance::SetPaused(bool paused)
{
	if (paused)
	{
		ma_sound_stop(GetSound());
	}
	else
	{
		if (!ma_sound_is_playing(GetSound())) ma_sound_start(GetSound());
	}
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