#include "ui_element.h"
#include <sstream>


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
	int boxWidth = GetEntity()->GetComponent<BoxTransformComponent>()->GetDimensions().x;

	std::stringstream stream(m_text);
	std::string word = ""; //holds each word taken from the string stream

	std::vector<std::string> words;

	//extracts words from stream and places them in the vector
	while (stream >> word)
	{
		words.push_back(word);
	}

	
	std::vector<int> memo(words.size(), -1);
	CalculateWrapCost(0, words.size(), boxWidth, words, memo);

}

int PEngine::TextComponent::CalculateWrapCost(int currentIndex, int lastWordIndex, int boxWidth, std::vector<std::string>& splitWordArray, std::vector<int>& memo)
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
	int lowestLineCost = INT_MAX; //stores the line combination with the largest number of characters
	std::string longestLine = ""; //stores the configuration wtih the longest line

	

	for (int i = currentIndex; i < lastWordIndex; i++)
	{
		currentLineCharCount += splitWordArray[i].length(); // adds the length of the current word to the total line cost
		int totalCostWithSpaces = currentLineCharCount + (i - currentIndex); //ensures the spaces between words are also counted (as int for addition woudl've been 0)

		//ends search if the total line width is longer than box width
		if (totalCostWithSpaces * glyphSize.x > boxWidth)
		{
			break;
		}

		//if i isnt the last word in the text block, calculate the cost for the next text line
		if (i != lastWordIndex - 1)
		{
			int calculatedCost = ((boxWidth - totalCostWithSpaces) * (boxWidth - totalCostWithSpaces)) + CalculateWrapCost(i + 1, lastWordIndex,
				boxWidth, &memo);
			lowestLineCost = std::min(lowestLineCost, calculatedCost);
		}
		else
		{
			//otherwise negates cost because it is the last word
			lowestLineCost = 0;
		}
	}

	return 0;
}
