#include <ui_element.h>

static PEngine::IconTranslator* s_instance = nullptr;

bool PEngine::IconTranslator::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Icon Translated Failed To Init");
		return false;
	}
	return true;
}

PEngine::IconTranslator* PEngine::IconTranslator::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new IconTranslator();
	}

	return s_instance;
}

void PEngine::IconTranslator::AddControllerData(const ControllerType type, const ControllerInputData& data)
{
	GetInstance()->m_controllerData[type] = data;

	if (GetInstance()->m_controllerType == type)
	{
		GetInstance()->m_currentController = data;
	}
}

void PEngine::IconTranslator::SetControllerType(const ControllerType type)
{
	GetInstance()->m_controllerType = type;
	GetInstance()->m_currentController = GetInstance()->m_controllerData[type];
}

PEngine::IconTranslator::ButtonTypes PEngine::IconTranslator::ConvertStringToButtonType(const std::string& string)
{
	if (string == "confirm")
	{
		return ButtonTypes::BUTTON_CONFIRM;
	}
	else if (string == "cancel")
	{
		return ButtonTypes::BUTTON_CANCEL;
	}
	else if (string == "exit")
	{
		return ButtonTypes::BUTTON_EXIT;
	}
	else if (string == "left")
	{
		return ButtonTypes::BUTTON_LEFT;
	}
	else if (string == "right")
	{
		return ButtonTypes::BUTTON_RIGHT;
	}
	else if (string == "up")
	{
		return ButtonTypes::BUTTON_UP;
	}
	else if (string == "down")
	{
		return ButtonTypes::BUTTON_DOWN;
	}
	else if (string == "north")
	{
		return ButtonTypes::BUTTON_NORTH;
	}
	else if (string == "south")
	{
		return ButtonTypes::BUTTON_SOUTH;
	}
	else if (string == "east")
	{
		return ButtonTypes::BUTTON_EAST;
	}
	else if (string == "west")
	{
		return ButtonTypes::BUTTON_WEST;
	}
	else
	{
		LOG_WARNING("WARNING! String provided does not convert to a Button Type. Refer to docs for suitable string equivalents.");
	}

	return ButtonTypes::MAX_TYPE;
}

void PEngine::IconTranslator::Destroy()
{
	if (IconTranslator::GetInstance() == nullptr)
	{
		std::cout << "Icon Translator has already been shutdown! Did you mean to call destroy?" << '\n';
		return;
	}

	LOG_SUCCESS("Icon Translator Has Been Shut Down!");

	delete s_instance;
	s_instance = nullptr;
}