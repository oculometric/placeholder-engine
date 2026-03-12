#include "ui_element.h"

void PEngine::UIElement::SetPixCoords(glm::vec3 position)
{
	m_pixSpaceCoords = position;
	/*glm::vec3 worldPosition =
	m_transform.get()->SetPosition*/
}

//void PEngine::UIElement::Update()
//{
//	UIUpdate();
//}

void PEngine::Canvas::Init()
{
	m_transform = AddComponent<Transform>();
	m_transform.get()->SetPosition(VEC3_ZERO);

	m_spriteRenderer = AddComponent<SpriteRendererComponent>();

	auto texture = PEngine::Texture::LoadImage(DEFAULT_TEXTURE);
	m_spriteRenderer.get()->SetTexture(texture);
}

void PEngine::Button::Init()
{
	m_transform = AddComponent<Transform>();
	m_transform.get()->SetPosition(VEC3_ZERO);

	m_spriteRenderer = AddComponent<SpriteRendererComponent>();

	auto texture = PEngine::Texture::LoadImage(DEFAULT_TEXTURE);
	m_spriteRenderer.get()->SetTexture(texture);
}
//void PEngine::Button::Update()
//{
//	//triggers event during a valid click
//	if (m_isHoveredOver && Input::IsMousePressed(Input::MOUSE_LEFT))
//	{
//		__raise On_Click();
//	}
//}

void PEngine::Button::SetTexture(std::string texturePath)
{
	auto texture = PEngine::Texture::LoadImage(texturePath);
	m_spriteRenderer.get()->SetTexture(texture);

}

void PEngine::Button::CheckMouseHovering()
{
	m_isHoveredOver = true;
}

void PEngine::TextComponent::SetTextAlignmentType(TextGenerator::TextAlign alignment)
{
	m_textAlignmentType = alignment;
}

void PEngine::TextComponent::SetBoxAlignmentType(BoxAlignment alignment)
{
	m_boxAlignmentType = alignment;
}

void PEngine::TextComponent::SetText(std::string text)
{
	m_generator.get()->ResetMesh();
	m_generator.get()->AddText(m_position, text, )
}

void PEngine::TextComponent::SetSpacing(glm::ivec2 spacing)
{
	m_generator.get()->SetCharacterSpacing(spacing);
}

void PEngine::TextComponent::Start()
{
	SetupGenerator();
}

void PEngine::TextComponent::SetupGenerator()
{
	m_generator = std::make_shared<TextGenerator>(); //initalises text generator class which pre-loads font

}
