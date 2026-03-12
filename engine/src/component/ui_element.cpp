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
	case Colour::WHITE:
		return glm::vec3(1, 1, 1);

	case Colour::BLACK:
		return glm::vec3(0, 0, 0);

	case Colour::RED:
		return glm::vec3(1, 0, 0);

	case Colour::BLUE:
		return glm::vec3(0, 0, 1);

	case Colour::GREEN:
		return glm::vec3(0, 1, 0);

	case Colour::ORANGE:
		return glm::vec3(1, 0.27f, 0);

	case Colour::YELLOW:
		return glm::vec3(1, 1, 0);

	case Colour::PURPLE:
		return glm::vec3(0.54f, 0, 0.54f);

	case Colour::PINK:
		return glm::vec3(1, 0, 1);

	case Colour::GREY:
		return glm::vec3(0.5, 0.5, 0.5);

	default:
		LOG_WARNING("Invalid colour specified. Returning White.");
		return glm::vec3(1, 1, 1);
	}
}

void PEngine::TextComponent::SetTextAlignmentType(TextGenerator::TextAlign alignment)
{
	m_textAlignmentType = alignment;
	SetText(m_text);
}

void PEngine::UIElement::SetBoxAlignment(BoxAlignmentVertical verticalAlignment,
	BoxAlignmentHorizontal horizontalAlignment)
{
	//m_boxAlignmentTypeHorizontal = alignment;
	////TODO: Maths calculation to change the position offset (m_offset)
	//SetText(m_text);
}

void PEngine::TextComponent::SetText(const std::string& text)
{
	m_text = text;
	m_generator.get()->ResetMesh();
	m_generator.get()->AddText(m_offset, m_text, m_colour, m_textAlignmentType, m_bold, m_italic);
	m_generator.get()->FinaliseMesh();
}


void PEngine::TextComponent::SetAppearance(const bool bold, const bool italic, const Colour colour, const glm::ivec2 characterSpacing)
{
	m_italic = italic;
	m_bold = bold;
	m_colour = GetColourRGB(colour);
	m_generator->SetCharacterSpacing(characterSpacing);
	SetText(m_text);
}

void PEngine::TextComponent::SetAppearance(const bool bold, const bool italic, const glm::ivec3 colour, const glm::ivec2 characterSpacing)
{
	m_italic = italic;
	m_bold = bold;
	m_colour = colour;
	m_generator->SetCharacterSpacing(characterSpacing);
	SetText(m_text);
}


void PEngine::TextComponent::SetFont(std::shared_ptr<Font> font)
{
	m_font = font;
	m_generator->SetFont(font);
	SetText(m_text);
}

void PEngine::TextComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
	ObjectUniforms* uniforms = reinterpret_cast<ObjectUniforms*>(m_objectUniforms->GetBuffer());
	if (!GetEntity())
	{
		LOG_ERROR("WARNING! Trying to draw a text component for an invalid entity.");
		return;
	}

	auto transform_comp = GetEntity()->GetComponent<Transform>();
	uniforms->m_modelToWorld = transform_comp->GetWorldTransformMatrix();
	m_objectUniforms->Bind(commandBuffer, frameIndex);
	m_generator->Draw(commandBuffer, frameIndex);
}


void PEngine::TextComponent::Start()
{
	SetupGenerator();
}

void PEngine::TextComponent::SetupGenerator()
{
	m_generator = std::make_shared<TextGenerator>(); //initalises text generator class which pre-loads font


	if (!m_generator)
	{
		LOG_CRITICAL("Text Generator failed to initalise. Text cannot be rendered.");
	}

	LOG_SUCCESS("New text generator has been created.");
	m_objectUniforms = std::make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
	SetText("Default Text.");

}

void PEngine::TextComponent::SetTextWrap(bool wrapText)
{
	m_wrapText = wrapText;

	if (wrapText)
	{
		CalculateWordWrap();
	}
}

void PEngine::TextComponent::CalculateWordWrap()
{
}

int PEngine::TextComponent::CalculateWrapCost(int currentIndex, int lastWordIndex, std::vector<int>& memo)
{

	//returns no cost if the current index has passed the last word 
	//means iterator is at the end of the entire text block
	if (currentIndex >= lastWordIndex)
	{
		return 0;
	}

	if (memo[currentIndex] != -1)
	{
		return memo[currentIndex];
	}

	glm::vec2 glyphSize = m_font->GetGlyphSizePixels();

	int currentLineCharCount = 0; //stores the total character count of the current line
	int currentLineSize = 0;
	int highestLineCost = INT_MAX; //stores the line combination with the largest number of characters
	std::string longestLine = ""; //stores the configuration wtih the longest line

	for (int i = currentIndex; i < lastWordIndex; i++)
	{
		currentLineCharCount += m_text[i]; // adds the length of the current word to the total line cost
		int totalCostWithSpaces = currentLineCharCount + (i - currentIndex); //ensures the spaces between words are also counted (as int for addition woudl've been 0)

		////if the total character 
		//if (totalCostWithSpaces > m_dimensions.x)
		//{

		//}
	}




	return 0;
}
