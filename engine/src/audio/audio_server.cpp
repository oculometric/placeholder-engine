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

// Add a case here for another engine sound. And in the audio header enum and map.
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
		LOG_CRITICAL("Could not find default engine sound to play! Has it been loaded?");
	}

	return  it->second;
}

bool AudioServer::IsAudioInstanceInQueue(std::shared_ptr<AudioClip> audioClip)
{
	auto it = s_instance->m_audioInstanceVector.begin();
	while (it != s_instance->m_audioInstanceVector.end())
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

void AudioServer::SetMasterEngineVolume(float masterEngineVolume)
{
	if (s_instance->GetAudioEngine() == nullptr) return;
	s_instance->m_masterEngineVolume = masterEngineVolume;
	ma_engine_set_volume(s_instance->GetAudioEngine(), s_instance->m_masterEngineVolume);
}

float AudioServer::GetMasterEngineVolume()
{
	return s_instance->m_masterEngineVolume;
}

std::unordered_map<std::string, AudioServer::EngineDevelopmentSounds> AudioServer::GetSoundMap()
{
	return s_instance->m_soundMap;
}

void AudioServer::CreateInstanceAndAddToAudioQueue(std::shared_ptr<AudioClip> audioclip)
{
	if (audioclip->GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip: " + audioclip->GetSoundResourcePathway() + " not added to queue since it was empty!");
		return;
	}

	std::shared_ptr<AudioInstance> audioInstance = AudioInstance::CreateAudioInstance(audioclip);

	if (!audioInstance)
	{
		LOG_ERROR("Audio Instance failed to init for clip: " + audioclip->GetSoundResourcePathway());
		audioInstance.reset();
		return;
	}

	s_instance->m_audioInstanceVector.emplace_back(audioInstance);
}

void AudioServer::AddToAudioClipSettingsUpdateVector(std::pair<std::string, AudioClipSettings*> stringKeyandSettings)
{
	if (s_instance->m_audioClipSettingsUpdateVector.find(stringKeyandSettings.first) != s_instance->m_audioClipSettingsUpdateVector.end())
		return;

	s_instance->m_audioClipSettingsUpdateVector.insert(stringKeyandSettings);
}

ma_engine* AudioServer::GetAudioEngine()
{
	if (!m_audioEngine)
	{
		LOG_ERROR("Audio Engine is nullptr or has not been init!");
		return nullptr;
	}

	return m_audioEngine;
}

void AudioServer::Update(Transform* cameraTransform)
{
	if (cameraTransform)
	{
		s_instance->m_listenerPosition = cameraTransform->GetWorldPosition();

		glm::vec3 camera_foward = glm::normalize(glm::vec4(0, 1, 0, 0) * cameraTransform->GetLocalTransformMatrix() );// ? maybe

		ma_engine_listener_set_direction(s_instance->m_audioEngine, 0, -camera_foward.x, camera_foward.y, camera_foward.z);

		ma_engine_listener_set_position(s_instance->m_audioEngine, 0, s_instance->m_listenerPosition.x, s_instance->m_listenerPosition.y, s_instance->m_listenerPosition.z);
	}

	auto it = s_instance->m_audioInstanceVector.begin();
	while (it != s_instance->m_audioInstanceVector.end())
	{
		auto sound = *it;
		if (ma_sound_at_end(sound->GetSound()))
		{
			it = s_instance->m_audioInstanceVector.erase(it);
			continue;
		}

		auto settingsIterator = s_instance->m_audioClipSettingsUpdateVector.find(sound->GetSoundResourcePathway());

		if (settingsIterator != s_instance->m_audioClipSettingsUpdateVector.end())
		{
			if (settingsIterator->second->m_stop)
			{
				ma_sound_stop(sound->GetSound());
				settingsIterator->second->m_stop = false;
				it = s_instance->m_audioInstanceVector.erase(it);
				continue;
			}

			sound->SetMaxDistance(settingsIterator->second->m_maxDistance);

			sound->UpdateSpatialisation(settingsIterator->second->m_spatial, settingsIterator->second->m_position);

			sound->SetPaused(settingsIterator->second->m_paused);

			sound->SetVolumeMultipler(settingsIterator->second->m_volumeMultipler);

			sound->SetPitchMultipler(settingsIterator->second->m_pitchMultiplier);

			ma_sound_set_looping(sound->GetSound(), settingsIterator->second->m_looping);

			s_instance->m_audioClipSettingsUpdateVector.erase(settingsIterator);
		}

		if (ma_sound_is_spatialization_enabled(sound->GetSound()))
		{
			float distance = glm::distance(s_instance->m_listenerPosition, sound->GetPosition());

			float volume = 1.0f - (distance / sound->GetMaxDistance());
			volume = glm::clamp(volume, 0.0f, 1.0f);

			ma_sound_set_volume(sound->GetSound(), volume * sound->GetVolumeMultipler());
		}
		else
		{
			ma_sound_set_volume(sound->GetSound(), 1.0f * sound->GetVolumeMultipler());
		}

		++it;
	}

	s_instance->m_audioClipSettingsUpdateVector.clear();
}

void AudioServer::ResetAudioQueue()
{
	s_instance->m_audioClipSettingsUpdateVector.clear();
	s_instance->m_audioInstanceVector.clear();
}

void AudioServer::Destroy()
{
	if (AudioServer::GetInstance() == nullptr)
	{
		LOG_WARNING("Audio Server has already been shutdown! Did you mean to call destroy?");
		return;
	}

	s_instance->m_audioClipSettingsUpdateVector.clear();

	s_instance->m_audioInstanceVector.clear();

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