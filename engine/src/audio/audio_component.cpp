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
		m_audioClip->audioClipSettings.m_position = transform->GetPosition();
	}
}

void AudioComponent::SetAudioClip(std::shared_ptr<AudioClip> audioClip)
{
	Stop();
	m_audioClip = audioClip;
	CheckValidAudioClip();

	if (auto transform = GetEntity()->GetComponent<Transform>())
	{
		m_audioClip->audioClipSettings.m_position = transform->GetPosition();
	}
}

void AudioComponent::Pause(bool pause)
{
	if (!CheckValidAudioClip() || !IsClipInAudioQueue())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_paused = pause;
	AudioServer::FindAndTogglePause(m_audioClip);
}

void AudioComponent::Stop()
{
	AudioServer::FindAndStopFromQueue(m_audioClip);
}

void AudioComponent::PlayOnAwake(bool playonawake)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_playOnAwake = playonawake;
}

void AudioComponent::Loop(bool loop)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_looping = loop;
	AudioServer::FindAndToggleLooping(m_audioClip);
}


void AudioComponent::Spatial(bool spatial)
{
	if (!CheckValidAudioClip())
	{
		return;
	}
	m_audioClip->audioClipSettings.m_spatial = spatial;
	AudioServer::FindAndToggleSpatial(m_audioClip);
}


void AudioComponent::SetMaxSpatialDistance(float maxDistance)
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_maxDistance = maxDistance;

}

float AudioComponent::GetMaxSpatialDistance()
{
	if (!CheckValidAudioClip())
	{
		return 0.0f;
	}
	return m_audioClip->audioClipSettings.m_maxDistance;
}


bool AudioComponent::IsSpatial()
{
	if (!CheckValidAudioClip())
	{
		return false;
	}

	return m_audioClip->audioClipSettings.m_spatial;
}


void AudioComponent::PlayAudioClipInstance()
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->Play();
}

void AudioComponent::Update(float deltaTime)
{
	if (m_audioClip->audioClipSettings.m_playOnAwake)
	{
		m_audioClip->audioClipSettings.m_playOnAwake = false;
		PlayAudioClipInstance();
	}

	if (m_audioClip->audioClipSettings.m_spatial)
	{
		if (auto transform = GetEntity()->GetComponent<Transform>())
		{
			m_audioClip->audioClipSettings.m_position = transform->GetPosition();
			AudioServer::FindAndUpdateSpatialPosition(m_audioClip);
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

	return m_audioClip->audioClipSettings.m_looping;
}

bool AudioComponent::IsPaused()
{
	if (!CheckValidAudioClip())
	{
		return false;
	}

	return m_audioClip->audioClipSettings.m_paused;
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