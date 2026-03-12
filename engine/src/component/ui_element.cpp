#include "ui_element.h"



//void PEngine::UIElement::SetPixCoords(glm::vec3 position)
//{
//	m_pixSpaceCoords = position;
//	/*glm::vec3 worldPosition =
//	m_transform.get()->SetPosition*/
//}
//
////void PEngine::UIElement::Update()
////{
////	UIUpdate();
////}
//
//void PEngine::Canvas::Init()
//{
//	m_transform = AddComponent<Transform>();
//	m_transform.get()->SetPosition(VEC3_ZERO);
//
//	m_spriteRenderer = AddComponent<SpriteRendererComponent>();
//
//	auto texture = PEngine::Texture::LoadImage(DEFAULT_TEXTURE);
//	m_spriteRenderer.get()->SetTexture(texture);
//}
//
//void PEngine::Button::Init()
//{
//	m_transform = AddComponent<Transform>();
//	m_transform.get()->SetPosition(VEC3_ZERO);
//
//	m_spriteRenderer = AddComponent<SpriteRendererComponent>();
//
//	auto texture = PEngine::Texture::LoadImage(DEFAULT_TEXTURE);
//	m_spriteRenderer.get()->SetTexture(texture);
//}
////void PEngine::Button::Update()
////{
////	//triggers event during a valid click
////	if (m_isHoveredOver && Input::IsMousePressed(Input::MOUSE_LEFT))
////	{
////		__raise On_Click();
////	}
////}
//
//void PEngine::Button::SetTexture(std::string texturePath)
//{
//	auto texture = PEngine::Texture::LoadImage(texturePath);
//	m_spriteRenderer.get()->SetTexture(texture);
//
//}
//
//void PEngine::Button::CheckMouseHovering()
//{
//	m_isHoveredOver = true;
//}

glm::vec3 PEngine::UIElement::GetColourRGB(Colour colour)
{
	switch (colour)
	{
	case PEngine::UIElement::WHITE:
		return glm::vec3(255, 255, 255);

	case PEngine::UIElement::BLACK:
		return glm::vec3(0, 0, 0);

	case PEngine::UIElement::RED:
		return glm::vec3(255, 0, 0);

	case PEngine::UIElement::BLUE:
		return glm::vec3(0, 0, 255);

	case PEngine::UIElement::GREEN:
		return glm::vec3(0, 255, 0);

	case PEngine::UIElement::ORANGE:
		return glm::vec3(255, 69, 0);

	case PEngine::UIElement::YELLOW:
		return glm::vec3(255, 255, 0);

	case PEngine::UIElement::PURPLE:
		return glm::vec3(139, 0, 139);

	case PEngine::UIElement::PINK:
		return glm::vec3(255, 0, 255);

	case PEngine::UIElement::GREY:
		return glm::vec3(128, 128, 128);

	default:
		LOG_WARNING("Invalid colour specified. Returning White.");
		return glm::vec3(255, 255, 255);;
	}
}

//void PEngine::TextComponent::SetTextAlignmentType(TextGenerator::TextAlign alignment)
//{
//	m_textAlignmentType = alignment;
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetBoxAlignmentType(BoxAlignment alignment)
//{
//	m_boxAlignmentType = alignment;
//	//TODO: Maths calculation to change the position offset (m_offset)
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetText(std::string text)
//{
//	m_text = text;
//	m_generator.get()->ResetMesh();
//	m_generator.get()->AddText(m_offset, m_text, m_colour, m_textAlignmentType, m_bold, m_italic);
//	m_generator.get()->FinaliseMesh();
//}
//
//void PEngine::TextComponent::SetSpacing(glm::ivec2 spacing)
//{
//	m_generator.get()->SetCharacterSpacing(spacing);
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetBold(bool boldApperance)
//{
//	m_bold = boldApperance;
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetItalics(bool italicApperance)
//{
//	m_italic = italicApperance;
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetColour(Colour colour)
//{
//	m_colour = GetColourRGB(colour);
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::SetFont(std::shared_ptr<Font> font)
//{
//	m_generator->SetFont(font);
//	SetText(m_text);
//}
//
//void PEngine::TextComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
//{
//	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_objectUniforms->GetBuffer());
//	if (!GetEntity())
//	{
//		LOG_ERROR("WARNING! Trying to draw a text component for an invalid entity.");
//		return;
//	}
//
//	auto transform_comp = GetEntity()->GetComponent<Transform>();
//	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
//	m_objectUniforms->Bind(commandBuffer, frameIndex);
//	m_generator->Draw(commandBuffer, frameIndex);
//}
//
//
//void PEngine::TextComponent::Start()
//{
//	SetupGenerator();
//}
//
//void PEngine::TextComponent::SetupGenerator()
//{
//	m_generator = std::make_shared<TextGenerator>(); //initalises text generator class which pre-loads font
//
//
//	if (!m_generator)
//	{
//		LOG_CRITICAL("Text Generator failed to initalise. Text cannot be rendered.");
//	}
//
//	m_objectUniforms = std::make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
//
//}
