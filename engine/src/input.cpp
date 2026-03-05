#include <input.h>
#include <logger.h>

static PEngine::Input* pInstance = nullptr;


PEngine::Input* PEngine::Input::GetInstance()
{
	if (pInstance == nullptr)
	{
		pInstance = new Input();
	}
	return pInstance;
}

bool PEngine::Input::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Input Failed To Init");
		return false;
	}

	LOG_SUCCESS("Input Init Success");

	return true;
}

void PEngine::Input::Destroy()
{
	if (Input::GetInstance() == nullptr) 
	{
		LOG_WARNING("Input has already been shutdown! Did you mean to call destroy?");
		return;
	}

	delete pInstance;
	pInstance = nullptr;

	LOG_SUCCESS("Input Has Been Shut Down!");
}

