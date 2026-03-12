#include <audio_server.h>
#include <audio_component.h>
#include <logger.h>
#include <miniaudio.h>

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

		// Initialize audio engine
	//if (ma_engine_init(NULL, s_instance->m_audioEngine) != MA_SUCCESS) 
	//{
	//	//LOG_ERROR("AudioServer's Audio Engine Failed To Init");
	//	return false;
	//}

	return true;
}

void AudioServer::Update()
{
	for (size_t i = 0; i < s_instance->m_audioQueue.size(); i++)
	{



	}
}

void AudioServer::Destroy()
{
		if (AudioServer::GetInstance() == nullptr)
	{
		LOG_WARNING("Audio Server has already been shutdown! Did you mean to call destroy?");
		return;
	}

	delete s_instance;
	s_instance = nullptr;

	LOG_SUCCESS("Audio Server Has Been Shut Down!");
}