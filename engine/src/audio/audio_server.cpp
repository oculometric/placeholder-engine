#include <audio.h>
#include <logger.h>
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#undef ERROR

using namespace PEngine;

static AudioServer* s_instance = nullptr;

AudioServer* AudioServer::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new AudioServer();
	}

	return s_instance;
}

bool AudioServer::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("AudioServer Failed To Init");
		return false;
	}

	s_instance->m_audioEngine = new ma_engine;

		// Initialize audio engine
	if (ma_engine_init(NULL, s_instance->m_audioEngine) != MA_SUCCESS)
	{
		LOG_CRITICAL("AudioServer's Audio Engine Failed To Init");
		return false;
	}

	LoadDefaultEngineAudio();
	GetDefaultEngineSound(EngineDevelopmentSounds::Start)->Play();

	LOG_SUCCESS("Audio Server Init Success!");

	return true;
}

bool AudioServer::LoadDefaultEngineAudio()
{
	try
	{
		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::End, AudioClip::Init("res://audio/End.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Fullscreen, AudioClip::Init("res://audio/FullScreen.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::GizmoPick, AudioClip::Init("res://audio/GizmoPick.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::LightDeselect, AudioClip::Init("res://audio/LightDeselect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::LightSelect, AudioClip::Init("res://audio/LightSelect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ObjectDeselect, AudioClip::Init("res://audio/ObjectDeselect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ObjectSelect, AudioClip::Init("res://audio/ObjectSelect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ResetCamera, AudioClip::Init("res://audio/ResetCamera.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Start, AudioClip::Init("res://audio/Start.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Teleport, AudioClip::Init("res://audio/Teleport.wav"));
	}
	catch (std::exception expection)
	{
		LOG_ERROR(std::string("The default engine Sounds could not be loaded! Expection: ") + expection.what());
		return false;
	}

	return true;
}

std::shared_ptr<AudioClip> AudioServer::GetDefaultEngineSound(EngineDevelopmentSounds sound)
{
	auto it = s_instance->m_defaultAudioClips.find(sound);

	if (it == s_instance->m_defaultAudioClips.end())
	{
		LOG_ERROR("Could not find default engine sound to play! Has it been loaded?");
		
	}

	return  it->second;
}

bool AudioServer::IsAudioInstanceInQueue(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;
		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
			return true;
		}
		++it;
	}
	return false;
}

void AudioServer::FindAndToggleLooping(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;
		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
			ma_sound_set_looping(sound->GetSound(), audioClip->audioClipSettings.m_looping);
		}
		++it;
	}
}


void AudioServer::FindAndTogglePause(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;

		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
			if (!audioClip->audioClipSettings.m_paused)
			{
				ma_sound_start(sound->GetSound());
			}
			else
			{
				ma_sound_stop(sound->GetSound());
			}
			
		}
		++it;
	}
}

void AudioServer::FindAndStopFromQueue(std::shared_ptr<AudioClip> audioClip)
{
	if (audioClip == nullptr)
	{
		return;
	}

	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;

		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
			delete sound;
			sound = nullptr;
			it = s_instance->m_audioVector.erase(it);
			continue;
		}
		++it;
	}
}

void AudioServer::CreateInstanceAndAddToAudioQueue(std::shared_ptr<AudioClip> audioclip)
{
	if (audioclip->GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip: " + audioclip->GetSoundResourcePathway() + " not added to queue since it was empty!");
		return;
	}

	AudioInstance* audioInstance = new AudioInstance(audioclip);

	if (audioclip->audioClipSettings.m_looping)
	{
		ma_sound_set_looping(audioInstance->GetSound(), true);
	}

	ma_sound_start(audioInstance->GetSound());

	s_instance->m_audioVector.emplace_back(audioInstance);
}

void AudioServer::Update()
{
	//ma_engine_listener_set_position(s_instance->m_audioEngine, 0, worldPosX, worldPosY, worldPosZ);

	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;
		if (ma_sound_at_end(sound->GetSound()))
		{
			delete sound;
			sound = nullptr;
			it = s_instance->m_audioVector.erase(it);
			continue;
		}

		++it;
	}
}

void AudioServer::Destroy()
{
	if (AudioServer::GetInstance() == nullptr)
	{
		LOG_WARNING("Audio Server has already been shutdown! Did you mean to call destroy?");
		return;
	}

	s_instance->m_audioVector.clear();

	s_instance->m_defaultAudioClips.clear();

	if (s_instance->m_audioEngine)
	{
		ma_engine_uninit(s_instance->m_audioEngine);
		delete s_instance->m_audioEngine;
		s_instance->m_audioEngine = nullptr;
	}

	if (s_instance)
	{
		delete s_instance;
		s_instance = nullptr;
	}

	LOG_SUCCESS("Audio Server Has Been Shut Down!");
}