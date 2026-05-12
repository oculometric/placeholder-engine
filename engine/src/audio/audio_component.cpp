#include <audio.h>
#include <logger.h>

#include "entity.h"
using namespace PEngine;

void AudioComponent::SetAudioClip(const std::string& audioResourcePathway)
{
	Stop();
	m_audioClip = AudioClip::Init(audioResourcePathway);
	CheckValidAudioClip();

	if (auto transform = GetEntity()->GetComponent<Transform>())
	{
		m_audioClip->m_audioClipSettings.m_position = transform->GetWorldPosition();
	}
}

void AudioComponent::SetAudioClip(std::shared_ptr<AudioClip> audioClip)
{
	Stop();
	m_audioClip = audioClip;
	CheckValidAudioClip();

	if (auto transform = GetEntity()->GetComponent<Transform>())
	{
		m_audioClip->m_audioClipSettings.m_position = transform->GetWorldPosition();
	}
}

void AudioComponent::Pause(bool pause)
{
	if (!CheckValidAudioClip() || !IsClipInAudioQueue())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_paused = pause;
	MarkClipForUpdate();
}

void AudioComponent::Stop()
{
	if (!IsClipInAudioQueue())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_stop = true;
	MarkClipForUpdate();
}

void AudioComponent::MarkClipForUpdate()
{
	AudioServer::AddToAudioClipSettingsUpdateVector({ m_audioClip->GetSoundResourcePathway(), &m_audioClip->m_audioClipSettings });
}

void AudioComponent::PlayOnAwake(bool playonawake)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_playOnAwake = playonawake;
	// Don't need to mark for update since this is only checked in the update function of the audio component and not the audio server.
}

void AudioComponent::Loop(bool loop)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_looping = loop;
	MarkClipForUpdate();
}


void AudioComponent::Spatial(bool spatial)
{
	if (!CheckValidAudioClip())
	{
		return;
	}
	m_audioClip->m_audioClipSettings.m_spatial = spatial;
	MarkClipForUpdate();
}


void AudioComponent::SetMaxSpatialDistance(float maxDistance)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_maxDistance = maxDistance;
	MarkClipForUpdate();
}

float AudioComponent::GetMaxSpatialDistance()
{
	if (!CheckValidAudioClip())
	{
		return 0.0f;
	}
	return m_audioClip->m_audioClipSettings.m_maxDistance;
}

float AudioComponent::GetPitchMultipler()
{
	if (!CheckValidAudioClip())
	{
		return 0.0f;
	}

	return m_audioClip->m_audioClipSettings.m_pitchMultiplier;
}

void AudioComponent::SetPitchMultipler(float pitchMultiplier)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_pitchMultiplier = pitchMultiplier;
	MarkClipForUpdate();
}

bool AudioComponent::IsSpatial()
{
	if (!CheckValidAudioClip())
	{
		return false;
	}

	return m_audioClip->m_audioClipSettings.m_spatial;
}


void AudioComponent::PlayAudioClipInstance()
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	if (auto transform = GetEntity()->GetComponent<Transform>())
	{
		m_audioClip->m_audioClipSettings.m_position = transform->GetWorldPosition();
		MarkClipForUpdate();
	}

	m_audioClip->Play();
}

void AudioComponent::Update(float deltaTime)
{
	if (m_audioClip->m_audioClipSettings.m_playOnAwake)
	{
		m_audioClip->m_audioClipSettings.m_playOnAwake = false;
		PlayAudioClipInstance();
	}

	if (m_audioClip->m_audioClipSettings.m_spatial)
	{
		if (auto transform = GetEntity()->GetComponent<Transform>())
		{
			if (m_audioClip->m_audioClipSettings.m_position == transform->GetWorldPosition()) return;

			m_audioClip->m_audioClipSettings.m_position = transform->GetWorldPosition();
			MarkClipForUpdate();
		}
	}
}

bool AudioComponent::IsClipInAudioQueue()
{
	return AudioServer::IsAudioInstanceInQueue(m_audioClip);
}

bool AudioComponent::IsLooping()
{
	if (!CheckValidAudioClip())
	{
		return false;
	}

	return m_audioClip->m_audioClipSettings.m_looping;
}

void AudioComponent::SetVolumeMultipler(float multiplier)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->m_audioClipSettings.m_volumeMultipler = multiplier;
	MarkClipForUpdate();
}

float AudioComponent::GetVolumeMultipler()
{
	if (!CheckValidAudioClip())
	{
		return 1.0f;
	}

	return m_audioClip->m_audioClipSettings.m_volumeMultipler;
}

bool AudioComponent::IsPaused()
{
	if (!CheckValidAudioClip())
	{
		return false;
	}

	return m_audioClip->m_audioClipSettings.m_paused;
}

bool AudioComponent::CheckValidAudioClip()
{
	if (m_audioClip == nullptr)
	{
		LOG_WARNING("Invalid Audio Clip! Has it been set?");
		return false;
	}
	return true;
}