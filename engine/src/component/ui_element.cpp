#include "ui_element.h"
#include "ui_element.h"


void PEngine::UIElementComponent::Update()
{
	UIUpdate();
}

void PEngine::ButtonComponent::Update()
{
	//triggers event during a valid click
	if (m_isHoveredOver && Input::IsMousePressed(Input::MOUSE_LEFT))
	{
		__raise On_Click();
	}
}

void PEngine::ButtonComponent::CheckMouseHovering()
{
	m_isHoveredOver = true;
}
