#include <audio.h>
#include <logger.h>
using namespace PEngine;

void AudioComponent::SetAudioClip(const std::string& audioResourcePathway)
{
	StopAndRemoveAudioClipInstances();
	m_audioClip = AudioClip::Init(audioResourcePathway);
	CheckValidAudioClip();
}

void AudioComponent::TogglePauseAudioClip()
{
	if (!CheckValidAudioClip() || !IsClipInAudioQueue())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_paused = !m_audioClip->audioClipSettings.m_paused;
	AudioServer::FindAndTogglePause(m_audioClip);
}

void AudioComponent::StopAndRemoveAudioClipInstances()
{
	AudioServer::FindAndStopFromQueue(m_audioClip);
}

void AudioComponent::ToggleLoopingAudioClipInstances()
{
	if (!CheckValidAudioClip())
	{
		return;
	}

	m_audioClip->audioClipSettings.m_looping = !m_audioClip->audioClipSettings.m_looping;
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