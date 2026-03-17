#include <audio.h>
#include <logger.h>
#define MINIAUDIO_IMPLEMENTATION
#include <miniaudio.h>
#include <ranges>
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


	//std::vector<uint8_t> data = Filesystem::Load("res://audio/Start.wav");

	//auto result = ma_decoder_init_memory(data.data(), data.size(), nullptr, s_instance->m_decoder.get());
	//ma_sound sound;
	//auto result2 = ma_sound_init_from_data_source(s_instance->m_audioEngine.get(), s_instance->m_decoder.get(), 0, nullptr, &sound);
	//auto result3 = ma_sound_start(&sound);
	//while (!ma_sound_at_end(&sound))
	//	LOG_WARNING("sound is playing");
	//ma_sound_uninit(&sound);


	PlayDefaultEngineSound(EngineDevelopmentSounds::Start);


	LOG_SUCCESS("Audio Server Init Success!");

	return true;
}

bool AudioServer::LoadDefaultEngineAudio()
{
	try
	{
		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::End, AudioClip::LoadAudioClip("res://audio/End.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Fullscreen, AudioClip::LoadAudioClip("res://audio/FullScreen.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::GizmoPick, AudioClip::LoadAudioClip("res://audio/GizmoPick.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::LightDeselect, AudioClip::LoadAudioClip("res://audio/LightDeselect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::LightSelect, AudioClip::LoadAudioClip("res://audio/LightSelect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ObjectDeselect, AudioClip::LoadAudioClip("res://audio/ObjectDeselect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ObjectSelect, AudioClip::LoadAudioClip("res://audio/ObjectSelect.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::ResetCamera, AudioClip::LoadAudioClip("res://audio/ResetCamera.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Start, AudioClip::LoadAudioClip("res://audio/Start.wav"));

		s_instance->m_defaultAudioClips.emplace(EngineDevelopmentSounds::Teleport, AudioClip::LoadAudioClip("res://audio/Teleport.wav"));
	}
	catch (std::exception expection)
	{
		LOG_ERROR(std::string("The default engine Sounds could not be loaded! Expection: ") + expection.what());
		return false;
	}

	return true;
}

void AudioServer::PlayDefaultEngineSound(EngineDevelopmentSounds sound, const AudioClipSettings& audioClipSettings)
{
	auto it = s_instance->m_defaultAudioClips.find(sound);

	if (it == s_instance->m_defaultAudioClips.end())
	{
		LOG_WARNING("Could not find default engine sound to play! Has it been loaded?");
		return;
	}

	it->second->Play(audioClipSettings);
}

void AudioServer::PlayAndAddToAudioQueue(const std::shared_ptr<AudioClip>& audioClip, const AudioClipSettings& audioClipSettings)
{
	if (audioClip->GetRawAudioData().empty())
	{
		LOG_WARNING("Audio Clip: " + audioClip->GetSoundResourcePathway() + " not added to queue since it was empty!");
		return;
	}

	// TODO: Add overlapping sounds
	for (auto& key : s_instance->m_audioVector | std::views::keys)
	{
		if (key == audioClip->m_sound.get())
		{
			LOG_WARNING("Audio Clip: " + audioClip->GetSoundResourcePathway() +  "is already in the queue!");
			return;
		}
	}
	//

	ma_sound_start(audioClip->m_sound.get());

	s_instance->m_audioVector.emplace_back(audioClip->m_sound.get(), audioClipSettings);


}

void AudioServer::Update()
{
	//ma_engine_listener_set_position(s_instance->m_audioEngine, 0, worldPosX, worldPosY, worldPosZ);

	auto it = s_instance->m_audioVector.begin();
	while (it != s_instance->m_audioVector.end())
	{

		if (ma_sound_at_end(it->first))
		{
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