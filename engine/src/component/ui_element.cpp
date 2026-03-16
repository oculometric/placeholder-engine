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

void PEngine::OutlineComponent::Start()
{
	m_imgGenerator = std::make_shared<ImageGenerator>();

	if (!m_imgGenerator)
	{
		LOG_ERROR("ERROR! Unable to initalise Image Generator for Outline Component");
	}

	//m_texture = std::make_shared<Texture>();
}

void PEngine::OutlineComponent::SetTexture(const std::shared_ptr<Texture> textureToOutline)
{
	m_texture = textureToOutline;

	if (!m_nsGenerator)
	{
		m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);

		if (!m_nsGenerator)
		{
			LOG_WARNING("WARNING! Nine Slice Generator was unable to be initalised in an engine component.");
		}
		else
		{
			UpdateOutline();
		}

	}
	else
	{
		UpdateOutline();
	}
}

void PEngine::OutlineComponent::SetTexture(const std::string filepath)
{
	m_texture = m_texture->LoadImage(filepath);

	if (m_imgGenerator)
	{
		m_imgGenerator->UpdateImage(m_texture);
	}

	if (!m_nsGenerator)
	{
		m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);

		if (!m_nsGenerator)
		{
			LOG_WARNING("WARNING! Nine Slice Generator was unable to be initalised in an engine component.");
		}
		else
		{
			UpdateOutline();
		}

	}
	else
	{
		UpdateOutline();
	}
}

void PEngine::OutlineComponent::SetThickness(const int thickness)
{
	m_thickness = thickness > 0 ? thickness + 1 : 0;  //thickness needs to be offset as 0 is off and 1 is unscaled (off)

	UpdateOutline();
}

void PEngine::OutlineComponent::SetColour(const Colour COLOUR)
{
	m_colour = GetColourRGB(COLOUR);
	UpdateOutline();
}

void PEngine::OutlineComponent::UpdateOutline()
{
	//calculate scale
	//change the image to a silhouette and fill it with the outline colour
	//parent it to the original image

	glm::vec2 scaledImageSize = m_texture->GetSize() * m_thickness;

	m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);

	if (m_nsGenerator)
	{
		m_nsGenerator->ResetMesh();
		m_nsGenerator->AddBox(m_position, scaledImageSize, m_colour, NineSliceGenerator::BORDER_ALL);
		m_nsGenerator->FinaliseMesh();

		//re-initialise nine slice texture
		//TODO: REPLACE WITH SET TEXTURE
	}
	else
	{
		LOG_WARNING("ERROR! Nine Slice Generator was not intialised. Unable to update Outline Texture.");
	}

}

void PEngine::TextComponent::SetText(const std::string& text)
{
	m_text = text;
	CalculateWordWrap();
	m_generator.get()->ResetMesh();

	if (m_wrapText)
	{
		glm::ivec2 linePosition = m_offset;
		for (int i = 0; i < m_textLines.size(); i++)
		{
			linePosition.y -= m_lineSpacing; //inverts it to be more intuative
			m_generator.get()->AddText(linePosition, m_textLines[i], m_colour, m_textAlignmentType, m_bold, m_italic);
		}


	}
	else
	{
		m_generator.get()->AddText(m_offset, m_text, m_colour, m_textAlignmentType, m_bold, m_italic);
	}
	
	m_generator.get()->FinaliseMesh();
}

void PEngine::TextComponent::SetLineSpacing(const int spacing)
{
	m_lineSpacing = spacing;
	SetText(m_text);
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
	m_generator->Draw(commandBuffer, frameIndex, false);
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

	m_font = std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png");
	m_generator->SetFont(m_font);
	SetText("Default Text.");

}

void PEngine::TextComponent::SetTextWrap(const bool wrapText = false)
{
	m_wrapText = wrapText;
	if (wrapText)
	{
		CalculateWordWrap();
	}

	SetText(m_text);
}

void PEngine::TextComponent::CalculateWordWrap()
{
	BoxTransformComponent* box = GetEntity()->GetComponent<BoxTransformComponent>();
	int boxWidth = 0;

	if (!box)
	{
		LOG_ERROR("UI Element does not have a valid box component. Defaulting to screen dimensions");
		boxWidth = 1280;
	}
	else
	{
		boxWidth = box->GetDimensions().x;
	}

	std::stringstream stream(m_text);
	std::string word = ""; //holds each word taken from the string stream

	std::vector<std::string> words;

	//extracts words from stream and places them in the vector
	while (stream >> word)
	{
		words.push_back(word);
	}

	CalculateWrapCost(boxWidth, words);

}

//void PEngine::TextComponent::CalculateWrapCost(const int boxWidth, const std::vector<std::string>& splitWordArray)
//{
//
//	int totalWordCount = splitWordArray.size();
//
//	//creates a dynamic programming table to store the minimum cost of wrapping words from the current index
//	//initalises it with a max value (as it'll be used to find the cheapest cost)
//	std::vector<int> dpTable(totalWordCount + 1, INT_MAX);
//
//	dpTable[totalWordCount] = 0; //sets cost to 0 for the worst case scenario
//
//	std::string textLineString = "";
//
//	std::vector<std::string> textLines = { };
//	m_textLines.clear();
//
//	//runs everything in reverse (go from the last word up)
//	for (int currentWord = totalWordCount - 1; currentWord >= 0; currentWord--)
//	{
//		int textLineCost = 0;
//
//		for (int i = currentWord; i < totalWordCount; i++)
//		{
//			textLineCost += splitWordArray[i].length(); //adds the length of the word to the line cost
//			textLineString += splitWordArray[i] + " "; //adds the word to the current calculated textline
//
//			int totalCostWithSpaces = textLineCost + (i - currentWord); //ensures spaces are also added to the count (as they aren't counted in length)
//
//			//if the line exceeds the box width, end the search to create the next line
//			if (totalCostWithSpaces * m_font->GetGlyphSizePixels().x > boxWidth)
//			{
//				m_textLines.insert(m_textLines.begin(), textLineString);
//				textLineString = "";
//				break;
//			}
//
//			//if the current word is the last word, there's no extra cost (especially because there's no space)
//			if (i == totalWordCount - 1)
//			{
//				dpTable[currentWord] = std::min(dpTable[currentWord], 0);
//			}
//			else
//			{
//				//calculate the current line and the cost of the next lines
//				int lineCost = (boxWidth - totalCostWithSpaces) * (boxWidth - totalCostWithSpaces);
//				dpTable[currentWord] = std::min(dpTable[currentWord], lineCost + dpTable[i + 1]);
//			}
//		}
//	}

	//return textLines;

	void PEngine::TextComponent::CalculateWrapCost(const int boxWidth, const std::vector<std::string>&splitWordArray)
	{

		int totalWordCount = splitWordArray.size();

		std::string textLineString = "";

		m_textLines.clear();

		//runs everything in reverse (go from the last word up)
		for (int currentWord = totalWordCount - 1; currentWord >= 0; currentWord--)
		{
			int textLineCost = 0;

			for (int i = currentWord; i < totalWordCount; i++)
			{
				textLineCost += splitWordArray[i].length(); //adds the length of the word to the line cost
				textLineString +=  " " + splitWordArray[i]; //adds the word to the front current calculated textline

				int totalCostWithSpaces = textLineCost + (i - currentWord); //ensures spaces are also added to the count (as they aren't counted in length)

				//if the line exceeds the box width, end the search to create the next line
				if (totalCostWithSpaces * m_font->GetGlyphSizePixels().x > boxWidth)
				{
					m_textLines.insert(m_textLines.begin(), textLineString);
					textLineString = "";
					break;
				}

			}
		}
	
	////returns no cost if the current index has passed the last word 
	////means iterator is at the end of the entire text block
	//if (currentIndex >= lastWordIndex)
	//{
	//	return 0;
	//}

	//if (memo[currentIndex] != -1)
	//{
	//	return memo[currentIndex];
	//}

	//glm::vec2 glyphSize = m_font->GetGlyphSizePixels();

	//int currentLineCharCount = 0; //stores the total character count of the current line
	//int currentLineSize = 0;
	//int lowestLineCost = INT_MAX; //stores the line combination with the largest number of characters
	//std::string longestLine = ""; //stores the configuration wtih the longest line

	//

	//for (int i = currentIndex; i < lastWordIndex; i++)
	//{
	//	currentLineCharCount += splitWordArray[i].length(); // adds the length of the current word to the total line cost
	//	int totalCostWithSpaces = currentLineCharCount + (i - currentIndex); //ensures the spaces between words are also counted (as int for addition woudl've been 0)

	//	//ends search if the total line width is longer than box width
	//	if (totalCostWithSpaces * glyphSize.x > boxWidth)
	//	{
	//		break;
	//	}

	//	//if i isnt the last word in the text block, calculate the cost for the next text line
	//	if (i != lastWordIndex - 1)
	//	{
	//		int calculatedCost = ((boxWidth - totalCostWithSpaces) * (boxWidth - totalCostWithSpaces)) + CalculateWrapCost(i + 1, lastWordIndex,
	//			boxWidth, &memo);
	//		lowestLineCost = std::min(lowestLineCost, calculatedCost);
	//	}
	//	else
	//	{
	//		//otherwise negates cost because it is the last word
	//		lowestLineCost = 0;
	//	}
	//}

	//return 0;
}
