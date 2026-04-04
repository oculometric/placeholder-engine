#include <audio.h>
#include <logger.h>
#include "entity.h"
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>


#include "glm/geometric.hpp"
#include "glm/gtc/quaternion.hpp"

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

	ma_engine_listener_set_world_up(s_instance->m_audioEngine, 0, 0, 0, 1);

	LoadDefaultEngineAudio();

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

void AudioServer::FindAndToggleSpatial(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;

		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
			if (audioClip->audioClipSettings.m_spatial)
			{
				ma_sound_set_spatialization_enabled(sound->GetSound(), MA_TRUE);

			}
			else
			{
				ma_sound_set_spatialization_enabled(sound->GetSound(), MA_FALSE);
			}

		}
		++it;
	}
}

void AudioServer::FindAndUpdateSpatialPosition(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{
		auto sound = *it;
		if (sound->GetSoundResourcePathway() == audioClip->GetSoundResourcePathway())
		{
				ma_sound_set_position(sound->GetSound(), audioClip->audioClipSettings.m_position.x, audioClip->audioClipSettings.m_position.y, audioClip->audioClipSettings.m_position.z);
				float distance = glm::distance(s_instance->m_listenerPosition, audioClip->audioClipSettings.m_position);

				if (distance > audioClip->audioClipSettings.m_maxDistance)
				{
					ma_sound_set_volume(sound->GetSound(), 0.0f);
				}
				else
				{
					ma_sound_set_volume(sound->GetSound(), 1.0f);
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

	if (audioclip->audioClipSettings.m_spatial)
	{
		ma_sound_set_spatialization_enabled(audioInstance->GetSound(), MA_TRUE);

	}
	else
	{
		ma_sound_set_spatialization_enabled(audioInstance->GetSound(), MA_FALSE);

	}

	ma_sound_set_attenuation_model(audioInstance->GetSound(), ma_attenuation_model_inverse);

	ma_sound_start(audioInstance->GetSound());

	s_instance->m_audioVector.emplace_back(audioInstance);
}

void AudioServer::Update(Transform* cameraTransform)
{
	// TODO: Fix this, Directional audio doesnt work I think, 
	// try rotating the camera around the audio cube (trademark) and see if the sound changes as you rotate.
	if (cameraTransform)
	{
		s_instance->m_listenerPosition = cameraTransform->GetPosition();

		glm::quat q = glm::quat(glm::radians(cameraTransform->GetRotation()));

		glm::vec3 forward = glm::normalize(q * glm::vec3(0, 1, 0));

		ma_engine_listener_set_direction(s_instance->m_audioEngine, 0, forward.x, forward.y, forward.z);

		ma_engine_listener_set_position(s_instance->m_audioEngine, 0, s_instance->m_listenerPosition.x, s_instance->m_listenerPosition.y, s_instance->m_listenerPosition.z);
	}
	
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