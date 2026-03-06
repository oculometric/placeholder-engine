#include <input.h>
#include <logger.h>
#include <graphics.h>
#include <glfw/glfw3.h>
#include <imgui/imgui.h>

static PEngine::Input* s_Instance = nullptr;

// TODO: Uncomment Imgui when we add it.

PEngine::Input* PEngine::Input::GetInstance()
{
	if (s_Instance == nullptr)
	{
		s_Instance = new Input();
	}

	return s_Instance;
}

bool PEngine::Input::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_CRITICAL("Input Failed To Init");
		return false;
	}

	s_Instance->m_window = static_cast<GLFWwindow*>(RenderServer::getWindow());

	if (s_Instance->m_window == nullptr)
	{
		LOG_ERROR("Input Class cannot find window handle! Has it been created yet?");
	}

	try 
	{
		glfwSetKeyCallback(s_Instance->m_window, GLFWKeyCallback);
		glfwSetMouseButtonCallback(s_Instance->m_window, GLWFMouseButtonCallback);
	}
	catch(std::exception exeception)
	{
		LOG_ERROR("GLFW Key or Mouse Callbacks could not be set, Exception: " + std::string(exeception.what()));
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

	delete s_Instance->m_window;
	s_Instance->m_window = nullptr;

	delete s_Instance;
	s_Instance = nullptr;

	LOG_SUCCESS("Input Has Been Shut Down!");
}

void PEngine::Input::GLFWKeyCallback(GLFWwindow* window, const int key, const int scancode, const int action, const int mods)
{
	//if (ImGui::GetIO().WantTextInput)
	//	return;

	if (action == GLFW_PRESS || action == GLFW_REPEAT)
	{
		s_Instance->m_KeyPressEvents.insert(static_cast<KeyboardKey>(key));
		return;
	}
}

void PEngine::Input::GLWFMouseButtonCallback(GLFWwindow* window, const int button, const int action, const int mod)
{
	//if (ImGui::GetIO().WantCaptureMouse)
	//	return;
	if (action == GLFW_PRESS)
		s_Instance->m_MousePressEvents.insert(static_cast<MouseButton>(button));
}

bool PEngine::Input::IsKeyPressed(KeyboardKey key)
{
	const auto it = s_Instance->m_KeyPressEvents.find(key);
	if (it == s_Instance->m_KeyPressEvents.end())
		return false;
	s_Instance->m_KeyPressEvents.erase(it);
	return true;
}

bool PEngine::Input::IsKeyHeld(KeyboardKey key)
{
	//if (ImGui::GetIO().WantTextInput)
	//	return false;

	return glfwGetKey(s_Instance->m_window, key) == GLFW_PRESS;
}

bool PEngine::Input::IsMousePressed(MouseButton button)
{
	const auto it = s_Instance->m_MousePressEvents.find(button);
	if (it == s_Instance->m_MousePressEvents.end())
		return false;
	s_Instance->m_MousePressEvents.erase(it);
	return true;
}

bool PEngine::Input::IsMouseHeld(MouseButton button)
{
	//if (ImGui::GetIO().WantCaptureMouse)
	//	return false;
	return glfwGetMouseButton(s_Instance->m_window, button) == GLFW_PRESS;
}

