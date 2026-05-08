#include <ui_element.h>

static PEngine::IconTranslator* s_instance = nullptr;

bool PEngine::IconTranslator::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Icon Translated Failed To Init");
		return false;
	}
	
}

PEngine::IconTranslator* PEngine::IconTranslator::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new IconTranslator();
	}

	return s_instance;
}

std::variant<PEngine::Input::GamepadButton, PEngine::Input::KeyboardKey> PEngine::IconTranslator::GetLabelFromButtonType(const ButtonTypes type)
{
	//loads the input data being used for the current connected controller
	ControllerInputData inputData = GetInstance()->m_controllerData[GetInstance()->m_controllerType];

	return inputData.iconAssignments[type]; //returns the input button label assigned to the current button type
}

int PEngine::IconTranslator::GetIDFromButtonLabel(const std::variant<Input::GamepadButton, Input::KeyboardKey> label)
{
	//loads the input data being used for the current connected controller
	ControllerInputData inputData = GetInstance()->m_controllerData[GetInstance()->m_controllerType];

	return inputData.iconIds[label]; //returns the ID that loads an icon matching the given label
}

void PEngine::IconTranslator::AddControllerData(const std::pair<ControllerType, ControllerInputData>& data)
{
	GetInstance()->m_controllerData.insert(data);
}