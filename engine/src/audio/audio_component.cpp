#include <audio.h>
#include <logger.h>
using namespace PEngine;

void AudioComponent::SetAudioClip(const std::string& audioResourcePathway)
{
	Stop();
	m_audioClip = AudioClip::Init(audioResourcePathway);
	CheckValidAudioClip();
}

void AudioComponent::SetAudioClip(std::shared_ptr<AudioClip> audioClip)
{
	Stop();
	m_audioClip = audioClip;
	CheckValidAudioClip();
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