#include <ui_element.h>

static PEngine::IconTranslater* s_instance = nullptr;

bool PEngine::IconTranslater::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Icon Translated Failed To Init");
		return false;
	}
	//sets up and adds default keyboard controls
	/*ControllerInputData keyboardData = ControllerInputData();

	keyboardData.atlas = "res://textures/t_keybord_atlas.png";
	keyboardData.atlasDimensions = { 16,16 };*/

	/*keyboardData.iconAssignments.insert({ ButtonTypes::BUTTON_CONFIRM, Input::KEY_E });
	keyboardData.iconAssignments.insert({ ButtonTypes::BUTTON_BACK, Input::KEY_Q });
	keyboardData.iconAssignments.insert({ ButtonTypes::BUTTON_LEFT, Input::KEY_A });
	keyboardData.iconAssignments.insert({ ButtonTypes::BUTTON_RIGHT, Input::KEY_D });
	keyboardData.iconAssignments.insert({ ButtonTypes::BUTTON_QUIT, Input::KEY_ESCAPE });*/

	//default sets all the labels to return the 1st icon in the atlass
	/*for (auto& assignment : keyboardData.iconAssignments)
	{
		keyboardData.iconIds.insert({ assignment.second, 0});
	}
	*/
	//GetInstance()->m_controllerData.insert({ ControllerType::KEYBOARD, keyboardData });
}

PEngine::IconTranslater* PEngine::IconTranslater::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new IconTranslater();
	}

	return s_instance;
}

std::variant<PEngine::Input::GamepadButton, PEngine::Input::KeyboardKey> PEngine::IconTranslater::GetLabelFromButtonType(const ButtonTypes type)
{
	//loads the input data being used for the current connected controller
	ControllerInputData inputData = GetInstance()->m_controllerData[GetInstance()->m_controllerType];

	return inputData.iconAssignments[type]; //returns the input button label assigned to the current button type
}

int PEngine::IconTranslater::GetIDFromButtonLabel(const std::variant<Input::GamepadButton, Input::KeyboardKey> label)
{
	//loads the input data being used for the current connected controller
	ControllerInputData inputData = GetInstance()->m_controllerData[GetInstance()->m_controllerType];

	return inputData.iconIds[label]; //returns the ID that loads an icon matching the given label
}