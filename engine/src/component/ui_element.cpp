#include <ui_element.h>
#include <sstream>
#include <format>
#include <filesystem.h>
#include <scene.h>
#include <audio.h>
#include <engine.h>

void PEngine::DisableCanvasInScene(const std::string& canvasEntityName)
{
	std::weak_ptr<Entity> canvasEntity = Engine::GetEntityInCurrentScene(canvasEntityName);

	//disables the options Canvas
	if (!canvasEntity.expired())
	{
		CanvasComponent* canvas = canvasEntity.lock()->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(false);
		}

	}
}

void PEngine::EnableCanvasInScene(const std::string& canvasEntityName)
{
	std::weak_ptr<Entity> canvasEntity = Engine::GetEntityInCurrentScene(canvasEntityName);

	//disables the options Canvas
	if (!canvasEntity.expired())
	{
		CanvasComponent* canvas = canvasEntity.lock()->GetComponent<CanvasComponent>();

		if (canvas)
		{
			canvas->SetUIVisibility(true);
		}

	}
}

#pragma region Box Component Stuff

PEngine::BoxTransformComponent::~BoxTransformComponent()
{
}

void PEngine::BoxTransformComponent::Start()
{
	m_transform = GetEntity()->GetComponent<Transform>();
}

void PEngine::BoxTransformComponent::SetDimensions(const glm::ivec2 dimensions)
{
	m_dimensions = dimensions;

	//calculates the scale difference between box and canvas. Used to mantain dimensions during screen rescaling
	glm::fvec2 a = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };
	m_dimensionScale = (glm::fvec2)m_dimensions / ((glm::fvec2)(a));
}

void PEngine::BoxTransformComponent::SnapToAnchor()
{
	SnapToAnchorHorz();
	SnapToAnchorVert();
}

void PEngine::BoxTransformComponent::SnapToAnchorHorz()
{
	 glm::fvec2 size = VEC2_ZERO;
	 glm::fvec2 screenHalfSize = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };

	switch (std::get<0>(m_anchor))
	{
	case PEngine::BoxAlignmentHorizontal::ALIGN_LEFT:
		m_position.x = -screenHalfSize.x + size.x;
		break;
	case PEngine::BoxAlignmentHorizontal::ALIGN_CENTER:
		m_position.x = 0;
		break;
	case PEngine::BoxAlignmentHorizontal::ALIGN_RIGHT:
		m_position.x = screenHalfSize.x - size.x;
		break;
	default:
		break;
	}
}

void PEngine::BoxTransformComponent::SnapToAnchorVert()
{
	glm::fvec2 size = VEC2_ZERO;
	glm::fvec2 screenHalfSize = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };

	switch (std::get<1>(m_anchor))
	{
	case PEngine::BoxAlignmentVertical::ALIGN_TOP:
		m_position.y = screenHalfSize.y - size.y;
		break;
	case PEngine::BoxAlignmentVertical::ALIGN_MIDDLE:
		m_position.y = 0;
		break;
	case PEngine::BoxAlignmentVertical::ALIGN_BOTTOM:
		m_position.y = -screenHalfSize.y + size.y;
		break;
	default:
		break;
	}
}

void PEngine::BoxTransformComponent::SetAnchor(BoxAlignmentHorizontal horizontalAlignment, BoxAlignmentVertical verticalAlignment)
{
	horizontalAlignment = horizontalAlignment == BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ ? std::get<0>(m_anchor) : horizontalAlignment;
	verticalAlignment = verticalAlignment == BoxAlignmentVertical::ALIGN_DEFAULT_VERT ? std::get<1>(m_anchor) : verticalAlignment;

	SetAnchorHorz(horizontalAlignment);
	SetAnchorVert(verticalAlignment);
}

void PEngine::BoxTransformComponent::SetAnchorHorz(BoxAlignmentHorizontal horizontalAlignment)
{
	m_anchor = { horizontalAlignment, std::get<1>(m_anchor) };
}

void PEngine::BoxTransformComponent::SetAnchorVert(BoxAlignmentVertical verticalAlignment)
{
	m_anchor = { std::get<0>(m_anchor), verticalAlignment };
}

void PEngine::BoxTransformComponent::ResetPositions()
{
	m_position_percent = VEC2_ZERO;
	m_position_pixel = VEC2_ZERO;
}

void PEngine::BoxTransformComponent::UpdatePosition()
{
	glm::fvec2 offset = VEC2_ZERO;

	switch (m_positionType)
	{
	case PEngine::PIXEL: //if pixel, the offset is a simple value to add to the anchor
	{
		offset = m_position_pixel;
	}
	break;

	case PEngine::PERCENTAGE: //if percentage, the value is determined by a ratio (e.g 8px if 20% of 40 width, or 25px if 20% of 100px)
	{
		glm::vec2 conv = { (float)m_position_percent.x / 100.0f, (float)m_position_percent.y / 100.0f };
		offset = (glm::vec2)m_dimensions * conv;
	}
	break;
	default:
	{}
	break;
	}



	Hierarchy* hierachy = GetEntity()->GetComponent<Hierarchy>();

	if (hierachy)
	{
		std::weak_ptr<Entity> parent = hierachy->GetParent();

		if (!parent.expired())
		{
			//basically a root element as canvas components cannot be resized (so will ALWAYS be the size of the screen
			//works under the assumption that the ui element is responding to a RenderServer::GetWindowSize() box
			if (parent.lock()->GetComponent<CanvasComponent>())
			{
				//resets root posiiton by snapping it to one of the canvas anchors
				SnapToAnchor();

				//applies offset
				if (std::get<0>(m_anchor) == BoxAlignmentHorizontal::ALIGN_RIGHT) //horizontal
				{
					//originally was an inverses offset to push things left
					//but changed because not industry standard
					m_position.x += offset.x + (m_contentSize.x / 2.0f);
				}
				else if (std::get<0>(m_anchor) == BoxAlignmentHorizontal::ALIGN_CENTER)
				{
					m_position.x += offset.x;
				}
				else
				{
					m_position.x += offset.x + (m_contentSize.x / 2.0f); //offset pushes things right
				}

				if (std::get<1>(m_anchor) == BoxAlignmentVertical::ALIGN_BOTTOM) //vertical
				{
					//originally was inverses offset to push things up
					//but changed becuase not industry standard
					m_position.y += offset.y + (m_contentSize.y / 2.0f);
				}
				else if (std::get<1>(m_anchor) == BoxAlignmentVertical::ALIGN_MIDDLE)
				{
					m_position.y += offset.y;
				}
				else
				{
					m_position.y += offset.y - (m_contentSize.y / 2.0f); //offset pushes things down
				}

			}
			else
			{
				BoxTransformComponent* parentBox = parent.lock()->GetComponent<BoxTransformComponent>();

				if (parentBox)
				{
					//places the child in the center of the parent
					m_position = parentBox->GetPosition();

					// /2 because only half-offsets are needed
					glm::fvec2 parentDimensions = parentBox->GetDimensions() / 2.0f;
					glm::fvec2 size = m_contentSize / 2.0f;


					if (GetEntity()->GetComponent<TextComponent>())
					{
						size = VEC2_ZERO;
						size = parentDimensions;
					}
					else
					{
						//switch (std::get<HORIZONTAL_ALIGNMENT>(m_anchor))
						//{
						//case BoxAlignmentHorizontal::ALIGN_LEFT:
						//	m_position.x -= parentDimensions.x - size.x + offset.x; //moves child left
						//	//alignment point is top left so no offset
						//	break;
						//case BoxAlignmentHorizontal::ALIGN_CENTER:
						//	//already centered so no need to align it
						//	break;
						//case BoxAlignmentHorizontal::ALIGN_RIGHT:
						//	m_position.x += parentDimensions.x - size.x + offset.x; //moves child left
						//	break;
						//default:
						//	break;
						//}

						//switch (std::get<VERTICAL_ALIGNMENT>(m_anchor))
						//{
						//case BoxAlignmentVertical::ALIGN_TOP:
						//	m_position.y += parentDimensions.y - size.y + offset.y; //moves child upwards
						//	break;
						//case BoxAlignmentVertical::ALIGN_MIDDLE:
						//	//already centered so no need to align it
						//	break;
						//case BoxAlignmentVertical::ALIGN_BOTTOM:
						//	m_position.y -= parentDimensions.y - size.y + offset.y; //moves child downwards
						//	break;
						//default:
						//	break;
						//}
					}

					switch (std::get<HORIZONTAL_ALIGNMENT>(m_anchor))
					{
					case BoxAlignmentHorizontal::ALIGN_LEFT:
						m_position.x -= parentDimensions.x - size.x + offset.x; //moves child left
						//alignment point is top left so no offset
						break;
					case BoxAlignmentHorizontal::ALIGN_CENTER:
						//already centered so no need to align it
						break;
					case BoxAlignmentHorizontal::ALIGN_RIGHT:
						m_position.x += parentDimensions.x - size.x + offset.x; //moves child left
						break;
					default:
						break;
					}

					switch (std::get<VERTICAL_ALIGNMENT>(m_anchor))
					{
					case BoxAlignmentVertical::ALIGN_TOP:
						m_position.y += parentDimensions.y - size.y + offset.y; //moves child upwards
						break;
					case BoxAlignmentVertical::ALIGN_MIDDLE:
						//already centered so no need to align it
						break;
					case BoxAlignmentVertical::ALIGN_BOTTOM:
						m_position.y -= parentDimensions.y - size.y + offset.y; //moves child downwards
						break;
					default:
						break;
					}
					
					//offsets position so that the child snaps to parent's edge anchor
					//offset addition is currently untested
					

					
				}
			}
		}
	}
	
}

void PEngine::BoxTransformComponent::SetPosition(const glm::fvec2 position)
{
	switch (m_positionType)
	{
	case PEngine::PIXEL:
		m_position_pixel = position;
		break;
	case PEngine::PERCENTAGE:
		m_position_percent = position;
		break;
	default:
		break;
	}

	UpdatePosition();
}

void PEngine::BoxTransformComponent::SetPositionType(const PositionTypes type)
{
	m_positionType = type;
	UpdatePosition();
}

void PEngine::BoxTransformComponent::SetAbsolutePosition(const glm::fvec2 position)
{
	m_position = position;
}

void PEngine::BoxTransformComponent::SetScale(const glm::vec2 scale)
{
	m_transform->SetScale({scale.x, scale.y, 1});
	m_dimensionScale *= scale;
	m_dimensions *= scale;
}

#pragma endregion

#pragma region UI Stuff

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
		return glm::vec3(0.5f, 0.5f, 0.5f);

	default:
		LOG_WARNING("Invalid colour specified. Returning White.");
		return glm::vec3(1, 1, 1);
	}
}

glm::vec3 PEngine::UIElement::GetColourHSV(Colour colour)
{
	glm::vec3 HSVcolour = VEC3_ZERO;
	glm::vec3 RGBcolour = GetColourRGB(colour);
	float maxValue = std::max({ RGBcolour.x, RGBcolour.y, RGBcolour.z });
	float minValue = std::min({ RGBcolour.x, RGBcolour.y, RGBcolour.z });

	float value = maxValue;
	HSVcolour.z = value;

	if (minValue != maxValue)
	{
		float valueDifference = (maxValue - minValue);
		HSVcolour.y = valueDifference / maxValue;

		glm::vec3 tempRBG = VEC3_ZERO;
		tempRBG.x = (maxValue - RGBcolour.x) / valueDifference;
		tempRBG.y = (maxValue - RGBcolour.y) / valueDifference;
		tempRBG.z = (maxValue - RGBcolour.z) / valueDifference;

		if (tempRBG.x == maxValue)
		{
			HSVcolour.x = tempRBG.z - tempRBG.y;
		}
		else if (tempRBG.y == maxValue)
		{
			HSVcolour.x = 2 + tempRBG.x - tempRBG.z;
		}
		else
		{
			HSVcolour.x = 4 + tempRBG.y - tempRBG.x;
		}

		HSVcolour.x = std::fmod((HSVcolour.x / 6), 1.0f);
		HSVcolour = { (HSVcolour.x * 360), (HSVcolour.y * 100), (HSVcolour.z * 100) };

		return HSVcolour;
	}

	return { 0, 1, 1}; //red
}

glm::vec3 PEngine::UIElement::GetColourHSV(glm::vec3 colour)
{
	glm::vec3 HSVcolour = VEC3_ZERO;
	//glm::vec3 RGBcolour = { colour.x / 255, colour.y / 255, colour.z / 255 };
	glm::vec3 RGBcolour = colour;

	float maxValue = std::max({ RGBcolour.x, RGBcolour.y, RGBcolour.z });
	float minValue = std::min({ RGBcolour.x, RGBcolour.y, RGBcolour.z });

	float value = maxValue;
	HSVcolour.z = value;

	if (minValue != maxValue)
	{
		float valueDifference = (maxValue - minValue);
		HSVcolour.y = valueDifference / maxValue;

		glm::vec3 tempRBG = VEC3_ZERO;
		tempRBG.x = (maxValue - RGBcolour.x) / valueDifference;
		tempRBG.y = (maxValue - RGBcolour.y) / valueDifference;
		tempRBG.z = (maxValue - RGBcolour.z) / valueDifference;

		if (RGBcolour.x == maxValue)
		{
			HSVcolour.x = tempRBG.z - tempRBG.y;
		}
		else if (RGBcolour.y == maxValue)
		{
			HSVcolour.x = 2 + tempRBG.x - tempRBG.z;
		}
		else
		{
			HSVcolour.x = 4 + tempRBG.y - tempRBG.x;
		}

		HSVcolour.x = std::fmod((HSVcolour.x / 6), 1.0f);// *360;

		//HSVcolour.x = HSVcolour.x < 0 ? HSVcolour.x + 360 : HSVcolour.x;
		//HSVcolour = { HSVcolour.x, (HSVcolour.y * 100), (HSVcolour.z * 100) };

		
	}

	return HSVcolour;
}

void PEngine::UIElement::ChangeStateColour(ColourState state, Colour colour) 
{ 
	m_colourStates[state] = GetColourRGB(colour); 
}

void PEngine::UIElement::ChangeStateColour(ColourState state, glm::vec3 colour)
{
	m_colourStates[state] = colour; 
}
void PEngine::UIElement::Start()
{
	//creates the object transforms for all UI elements
	m_objectUniforms = std::make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));
	m_boxComponent = GetEntity()->AddComponent<BoxTransformComponent>();
	m_boxComponent->SetDimensions({ RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 });
	m_colourStates.insert(ColourPair(DEFAULT, {0.0f, 1.0f, 1.0f}));
	m_colourStates.insert(ColourPair(DEACTIVE, {0.0f, 1.0f, 0.1f}));
	m_colourStates.insert(ColourPair(ACTIVE, {0.0f, 2.0f, 1.0f}));
	m_colourStates.insert(ColourPair(HOVERED, {180.0f, 1.0f, 1.0f}));

	UIStart();
}

void PEngine::UIElement::SetPosition(const glm::ivec2 position)
{
	m_boxComponent->SetPosition(position);
	ChildUpdateUI();
}

PEngine::UIElement::~UIElement()
{
	m_objectUniforms.reset();
	m_boxComponent.reset();
}

glm::ivec2 PEngine::ConvertCartToScreen(const glm::ivec2 screenCoOrds)
{
	glm::ivec2 convertedVector = screenCoOrds / 2;
	glm::ivec2 screenDimensions = RenderServer::GetWindowSize();

	screenDimensions.x /= 2;
	screenDimensions.y /= 2;

	convertedVector.x = (screenCoOrds.x - screenDimensions.x);
	convertedVector.y = (-screenCoOrds.y + screenDimensions.y);

	return convertedVector;

}

glm::fvec2 PEngine::UIElement::CalculateAlignedPosition(glm::fvec2 elementPosition, const glm::fvec2 elementDimensions)
{
	switch (verticalAlignment)
	{
	case BoxAlignmentVertical::ALIGN_TOP:
		//imagePosition.y -= m_size.y;
		//alignment point is top left no offset
		break;
	case BoxAlignmentVertical::ALIGN_MIDDLE:
		elementPosition.y += elementDimensions.y / 2;
		break;
	case BoxAlignmentVertical::ALIGN_BOTTOM:
		elementPosition.y += elementDimensions.y;
		break;
	default:
		break;
	}

	switch (horizontalAlignment)
	{
	case BoxAlignmentHorizontal::ALIGN_LEFT:
		//imagePosition.x = m_size.x;
		//alignment point is top left so no offset
		break;
	case BoxAlignmentHorizontal::ALIGN_CENTER:
		elementPosition.x -= elementDimensions.x / 2;
		break;
	case BoxAlignmentHorizontal::ALIGN_RIGHT:
		elementPosition.x -= elementDimensions.x;
		break;
	default:
		break;
	}

	return elementPosition;
}

std::shared_ptr<PEngine::BoxTransformComponent> PEngine::UIElement::GetBoxComponent()
{
	if (!m_boxComponent)
	{
		LOG_ERROR("ERROR! UI Element Entity does not have a box component. Adding new component with RenderServer dimensions. Unexpected behaviour is expected as content size is not updated.");
		m_boxComponent = GetEntity()->AddComponent<BoxTransformComponent>();
		m_boxComponent->SetDimensions({ RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 });
	}

	return m_boxComponent;
}

#pragma endregion

#pragma region Outline Component Stuff

//void PEngine::OutlineComponent::Start()
//{
//	m_imgGenerator = std::make_shared<ImageGenerator>();
//
//	if (!m_imgGenerator)
//	{
//		LOG_ERROR("ERROR! Unable to initalise Image Generator for Outline Component");
//	}
//
//	//m_texture = std::make_shared<Texture>();
//}
//
//void PEngine::OutlineComponent::SetTexture(const std::shared_ptr<Texture> textureToOutline)
//{
//	m_texture = textureToOutline;
//
//	if (!m_nsGenerator)
//	{
//		m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);
//
//		if (!m_nsGenerator)
//		{
//			LOG_WARNING("WARNING! Nine Slice Generator was unable to be initalised in an engine component.");
//		}
//		else
//		{
//			UpdateOutline();
//		}
//
//	}
//	else
//	{
//		UpdateOutline();
//	}
//}
//
//void PEngine::OutlineComponent::SetTexture(const std::string filepath)
//{
//	m_texture = m_texture->LoadImage(filepath);
//
//	if (m_imgGenerator)
//	{
//		m_imgGenerator->UpdateImage(m_texture);
//	}
//
//	if (!m_nsGenerator)
//	{
//		m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);
//
//		if (!m_nsGenerator)
//		{
//			LOG_WARNING("WARNING! Nine Slice Generator was unable to be initalised in an engine component.");
//		}
//		else
//		{
//			UpdateOutline();
//		}
//
//	}
//	else
//	{
//		UpdateOutline();
//	}
//}
//
//void PEngine::OutlineComponent::SetThickness(const int thickness)
//{
//	m_thickness = thickness > 0 ? thickness + 1 : 0;  //thickness needs to be offset as 0 is off and 1 is unscaled (off)
//
//	UpdateOutline();
//}
//
//void PEngine::OutlineComponent::SetColour(const Colour COLOUR)
//{
//	m_colour = GetColourRGB(COLOUR);
//	UpdateOutline();
//}
//
//void PEngine::OutlineComponent::UpdateOutline()
//{
//	//calculate scale
//	//change the image to a silhouette and fill it with the outline colour
//	//parent it to the original image
//
//	glm::vec2 scaledImageSize = m_texture->GetSize() * m_thickness;
//
//	m_nsGenerator = std::make_shared<NineSliceGenerator>(m_texture);
//
//	if (m_nsGenerator)
//	{
//		m_nsGenerator->ResetMesh();
//		m_nsGenerator->AddBox(m_boxComponent->GetPosition(), scaledImageSize, m_colour, NineSliceGenerator::BORDER_ALL);
//		m_nsGenerator->FinaliseMesh();
//
//		//re-initialise nine slice texture
//		//TODO: REPLACE WITH SET TEXTURE
//	}
//	else
//	{
//		LOG_WARNING("ERROR! Nine Slice Generator was not intialised. Unable to update Outline Texture.");
//	}
//
//}

#pragma endregion

#pragma region Text Component Stuff

PEngine::TextComponent::~TextComponent()
{
	m_generator.reset();
	m_font.reset();
}

void PEngine::TextComponent::SetTextAlignmentType(TextGenerator::TextAlign alignment)
{
	m_textAlignmentType = alignment;

	//BoxTransformComponent* box = GetEntity()->GetComponent<BoxTransformComponent>();

	m_boxComponent = GetBoxComponent(); //Get Box Component has a built in null checker

	switch (alignment)
	{
	case PEngine::TextGenerator::ALIGN_LEFT:
		m_boxComponent->SetAnchor(BoxAlignmentHorizontal::ALIGN_LEFT);
		break;
	case PEngine::TextGenerator::ALIGN_CENTER:
		m_boxComponent->SetAnchor(BoxAlignmentHorizontal::ALIGN_CENTER);
		break;
	case PEngine::TextGenerator::ALIGN_RIGHT:
		m_boxComponent->SetAnchor(BoxAlignmentHorizontal::ALIGN_RIGHT);
		break;
	default:
		break;
	}

	m_boxComponent->UpdatePosition();
	//SetText(m_text);
}

void PEngine::TextComponent::SetText(const std::string& text)
{
	m_text = text;

	m_textLines.clear();
	m_generator->ResetMesh();

	glm::fvec2 linePosition = VEC2_ZERO;

	m_longestLineLength = 0;
	m_boxComponent = GetBoxComponent();

	glm::fvec2 glyphDimensions = m_font->GetGlyphSizePixels();
	//seperates the given text into a vector of sentences. Delimeter is the /n newline character (hence "paragraphs")
	std::vector<std::string> paragraphs;
	CreateTextLines(paragraphs);
	
	if (m_wrapText)
	{
		CalculateWordWrap();
	}
	else
	{
		float lineLength = 0;

		for (int i = 0; i < paragraphs.size(); i++)
		{
			lineLength = m_generator->GetTextSize(paragraphs[i]).x;
			m_longestLineLength = lineLength > m_longestLineLength ? lineLength : m_longestLineLength;
		}
	}

	//determines how many lines to output. Determination depends on what layout option is chosen
	//-1 prevents an extra blank line from being added to the bottom
	size_t lineCount = m_wrapText ? m_textLines.size() : paragraphs.size();
	float lineHeight = static_cast<float>((m_lineSpacing * (static_cast<float>(lineCount) - 1.0f)) + (m_font->GetGlyphSizePixels().y));

	m_boxComponent->SetContentSize({ m_longestLineLength, lineHeight});

	m_boxComponent->UpdatePosition();
	linePosition = m_boxComponent->GetPosition(); //gets the centered child position

	//since text alignment anchor is top left, translates centered child position (to top left) by offseting the y position
	if (m_boxComponent->GetVerticalAligment() == BoxAlignmentVertical::ALIGN_BOTTOM)
	{
		//offsets bottom position so text doesn't go out of the box
		//offset calculation: (gap between lines * num lines) + line height (character height)
		linePosition.y += (lineHeight * 1.0f);
	}
	else if (m_boxComponent->GetVerticalAligment() == BoxAlignmentVertical::ALIGN_MIDDLE)
	{
		//halves the offset so the text is centered
		linePosition.y += lineHeight / 2.0f;
	}
	else
	{
		//linePosition.y += (m_lineSpacing * 2);
	}

	m_boxComponent->SetAbsolutePosition(linePosition); //updates stored position to make external references accurate

	if (m_wrapText)
	{

		for (int i = 0; i < m_textLines.size(); i++)
		{
			m_generator->AddText(linePosition, m_textLines[i], m_colour, m_textAlignmentType, m_bold, m_italic);
			linePosition.y -= m_lineSpacing; //inverts it to be more intuative
		}

	}
	else
	{
		for (int i = 0; i < paragraphs.size(); i++)
		{
			m_generator->AddText(linePosition, paragraphs[i], m_colour, m_textAlignmentType, m_bold, m_italic);
			linePosition.y -= m_lineSpacing; //inverts it to be more intuative
		}
		//m_generator->AddText(linePosition, m_text, m_colour, m_textAlignmentType, m_bold, m_italic);
	}

	m_generator->FinaliseMesh();
}

//void PEngine::TextComponent::SetLineSpacing(const int spacing)
//{
//	m_lineSpacing = spacing;
//	SetText(m_text);
//}

void PEngine::TextComponent::SetAppearance(const bool bold, const bool italic, const Colour colour, const glm::ivec2 characterSpacing)
{
	m_italic = italic;
	m_bold = bold;
	m_colour = GetColourRGB(colour);
	m_generator->SetCharacterSpacing(characterSpacing);
	m_lineSpacing = characterSpacing.y;
	m_kerning = characterSpacing.x;
	//SetText(m_text);
}

void PEngine::TextComponent::SetAppearance(const bool bold, const bool italic, const glm::ivec3 colour, const glm::ivec2 characterSpacing)
{
	m_italic = italic;
	m_bold = bold;
	m_colour = colour;
	m_generator->SetCharacterSpacing(characterSpacing);
	m_lineSpacing = characterSpacing.y;
	m_kerning = characterSpacing.x;
	//SetText(m_text);
}

void PEngine::TextComponent::SetFont(std::shared_ptr<Font> font)
{
	m_font = font;
	m_generator->SetFont(font);
	//SetText(m_text);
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


void PEngine::TextComponent::UIStart()
{
	m_boxComponent = GetBoxComponent();

	Hierarchy* parent = GetEntity()->GetComponent<Hierarchy>();

	//auto sets the box dimensions to correspond with the parent box dimensions (so text wraps at parent boundaries)
	if (parent)
	{
		BoxTransformComponent* parentBox = parent->GetEntity()->GetComponent<BoxTransformComponent>();

		if (parentBox)
		{
			m_boxComponent->SetDimensions(parentBox->GetDimensions());
		}
		
	}

	//text colours are direct RBG sets so need alternate defaults
	ChangeStateColour(DEFAULT, WHITE);
	ChangeStateColour(DEACTIVE, GREY);
	ChangeStateColour(ACTIVE, GREEN);
	ChangeStateColour(HOVERED, BLACK);

	SetupGenerator();
}

void PEngine::TextComponent::SetupGenerator()
{
	m_generator = std::make_shared<TextGenerator>(); //initalises text generator class which pre-loads font


	if (!m_generator)
	{
		LOG_ERROR("Text Generator failed to initalise. Text cannot be rendered.");
	}
	else
	{
		LOG_SUCCESS("New text generator has been created.");
		//m_objectUniforms = std::make_shared<UniformBuffer>(1, RenderServer::GetObjectDescriptorSetLayout(), sizeof(ObjectUniforms));

		m_font = std::make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/CharisSIL_regular.png", "res://textures/fonts/CharisSIL_bold.png");
		m_generator->SetFont(m_font);
		SetText("Default Text.");
	}

}

void PEngine::TextComponent::SetTextWrap(const bool wrapText = false)
{
	m_wrapText = wrapText;
	if (wrapText)
	{
		CalculateWordWrap();
	}

	//SetText(m_text);
}

void PEngine::TextComponent::SetTextSize(const int textSize)
{
	Transform* transform = GetEntity()->GetComponent<Transform>();

	if (transform)
	{
		glm::vec2 scale = { transform->GetScale().x, transform->GetScale().x };
		m_font->SetTextSize(scale * float(textSize) / 100.0f);
	}
	else
	{
		m_font->SetTextSize(textSize);
	}
	
}

bool PEngine::TextComponent::IsTextWrapped()
{
	return m_wrapText;
}


void PEngine::TextComponent::CreateTextLines(std::vector<std::string>& outputVector)
{

	std::string token = ".";

	size_t position = m_text.find("\n");

	if (position != std::string::npos)
	{
		std::string textCopy = m_text;

		while (position != std::string::npos)
		{

			token = textCopy.substr(0, position);
			outputVector.push_back(token);
			textCopy.erase(textCopy.begin(), textCopy.begin() + position + 1);

			position = textCopy.find("\n");
		}

		outputVector.push_back(textCopy);
	}
	else
	{
		outputVector.push_back(m_text);
	}

}

void PEngine::TextComponent::CalculateWordWrap()
{

	BoxTransformComponent* box = GetEntity()->GetComponent<BoxTransformComponent>();
	float boxWidth = 0;

	if (!box)
	{
		LOG_ERROR("UI Element does not have a valid box component. Defaulting to screen dimensions");
		boxWidth = static_cast<float>(RenderServer::GetWindowSize().x);
	}
	else
	{
		boxWidth = box->GetDimensions().x * 2.0f; //needs to be doubled to allow the wrap box to be on the same scale as the box transform
	}

	std::vector<std::string> paragraphs;
	CreateTextLines(paragraphs);
	m_textLines.clear();

	for (std::string paragraph : paragraphs)
	{
		std::stringstream stream(paragraph);
		std::string word = ""; //holds each word taken from the string stream

		std::vector<std::string> words;

		if (paragraph == "")
		{
			m_textLines.push_back(" ");
			continue;
		}
		else
		{
			//extracts words from stream and places them in the vector
			while (stream >> word)
			{
				words.push_back(word);
			}


			CalculateWrapCost(boxWidth, words);
		}

	}

}

void PEngine::TextComponent::CalculateWrapCost(const float boxWidth, const std::vector<std::string>&splitWordArray)
{

	size_t totalWordCount = splitWordArray.size();
	float glyphSize = m_font->GetGlyphSizePixels().x;

	std::string textLineString = "";

	std::vector<std::string> textLines;

	float lineLength = 0;

	for (int currentWord = 0; currentWord < totalWordCount; currentWord++)
	{
		textLineString += (currentWord == 0) ? splitWordArray[currentWord] : " " + splitWordArray[currentWord];

		if ((textLineString.size() + splitWordArray[currentWord].size()) * glyphSize > boxWidth)
		{
			float lineLength = m_generator->GetTextSize(textLineString).x;

			
			m_textLines.push_back(textLineString);

			
			m_longestLineLength = lineLength > m_longestLineLength ? lineLength : m_longestLineLength;
			textLineString = "";
		}
		else
		{
			//retroactively re-adds the space if the word is the first word in a multi-word sentence;
			//textLineString += (currentWord == 0 && totalWordCount > 1) ? " " : "";
		}


	}

	if (textLineString != "")
	{
		m_textLines.push_back(textLineString);
		m_longestLineLength = static_cast<float>(textLineString.size()) * glyphSize > m_longestLineLength ? static_cast<float>(textLineString.size()) * glyphSize : m_longestLineLength;
	}
}

void PEngine::TextComponent::ApplyStateColour()
{
	m_colour = m_colourStates[m_colourState];
	SetText(m_text);
}

#pragma endregion

#pragma region Image Component Stuff

void PEngine::ImageComponent::UIStart()
{
	m_generator = std::make_shared<ImageGenerator>(); //initalises text generator class which pre-loads font

	if (!m_generator)
	{
		LOG_ERROR("Image Generator failed to initalise. Image cannot be rendered.");
	}
	else
	{
		LOG_SUCCESS("New Image generator has been created.");

		m_boxComponent = GetBoxComponent();
		m_boxComponent->SetDimensions(m_size);
		SetTexture(DEFAULT_TEXTURE);
		SetImage();
	}

	//ApplyStateColour();

}

PEngine::ImageComponent::~ImageComponent()
{
	m_generator.reset();
	m_texture.reset();
}

void PEngine::ImageComponent::SetTexture(const std::string filePath)
{
	m_texture = Texture::LoadImage(filePath);

	if (!m_texture)
	{
		LOG_ERROR(std::format("ERROR! File path {:s} is invalid. New texture could not be loaded. Loading default texture. ", filePath));
		m_texture = Texture::LoadImage(DEFAULT_TEXTURE);
	}
	m_generator->UpdateImage(m_texture);
	//SetImage();
}

void PEngine::ImageComponent::SetTexture(std::shared_ptr<Texture> texture)
{
	if (texture) //ensures the texture is valid before it's added
	{
		m_texture = texture;
		m_generator->UpdateImage(m_texture);
		//SetImage();
	}
	else
	{
		if (!m_texture) //checks the state of the current texturue while we're at it
		{
			LOG_ERROR("The current texture has become invalid. Loading default texture fallback.");
			m_texture = Texture::LoadImage(DEFAULT_TEXTURE);
			m_generator->UpdateImage(m_texture);
			//SetImage();
		}
	}
}

void PEngine::ImageComponent::SetSize(const glm::fvec2 size)
{
	m_boxComponent = GetBoxComponent();
	m_size = { size.x * m_boxComponent->GetScale().x, size.y * m_boxComponent->GetScale().y };
	m_boxComponent->SetContentSize(size);
	m_boxComponent->SetDimensions(size);
	//SetImage();
}

void PEngine::ImageComponent::SetImage()
{
	//BoxTransformComponent* box = GetEntity()->GetComponent<BoxTransformComponent>();
	
	m_boxComponent = GetBoxComponent();
	glm::ivec2 imagePosition = VEC3_ZERO;

	if (m_boxComponent)
	{
		imagePosition = m_boxComponent->GetPosition();

		
		imagePosition = CalculateAlignedPosition(imagePosition, m_size);
	}

	m_generator->UpateMesh(imagePosition, m_size);
}

void PEngine::ImageComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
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

void PEngine::ImageComponent::ApplyStateColour()
{
	glm::fvec3 colourState = m_colourStates[m_colourState];
	colourState.x /= 360.0f;
	m_generator->SetColourModulation(colourState.x, colourState.y, colourState.z);

	//its a filter, not a blending layer
	// HSV values all range 0-1
	//Hue is capped at 1. Sat and Val can go over
	//need to change colour state logic to work
	SetImage();
}


void PEngine::ImageComponent::UpdateStateColour(ColourState state, Colour colour)
{
	ChangeStateColour(state, colour);
	ApplyStateColour();
}

void PEngine::ImageComponent::UpdateStateColour(ColourState state, glm::vec3 colour)
{
	ChangeStateColour(state, colour);
	ApplyStateColour();
}
#pragma endregion

#pragma region Icon Component Stuff

void PEngine::IconComponent::UIStart()
{
	LOG_SUCCESS("New Icon Atlas generator has been created.");

	m_boxComponent = GetBoxComponent();
	m_boxComponent->SetDimensions(m_size);

	std::shared_ptr<Texture> tempTexture = Texture::LoadImage(DEFAULT_TEXTURE);
	m_generator = std::make_shared<IconAtlasGenerator>(tempTexture, glm::ivec2(1,1)); //initalises text generator class which pre-loads font

	if (!m_generator)
	{
		LOG_ERROR("Icon Atlas Generator failed to initalise. Icon cannot be rendered and so will be disabled.");
		this->Disable();
	}
	else
	{
		SetTexture(DEFAULT_TEXTURE);
		GetBoxComponent()->SetContentSize(m_size);
		SetImage();
	}
	
}

void PEngine::IconComponent::SetTexture(const std::string filePath)
{
	m_texture = Texture::LoadImage(filePath);

	if (!m_texture)
	{
		LOG_ERROR(std::format("ERROR! File path {:s} is invalid. New texture could not be loaded. Loading default texture. ", filePath));
		m_texture = Texture::LoadImage(DEFAULT_TEXTURE);
	}
	m_generator->SetTexture(m_texture);
	SetImage();
}

void PEngine::IconComponent::SetTexture(std::shared_ptr<Texture> texture)
{
	if (texture) //ensures the texture is valid before it's added
	{
		m_texture = texture;
		m_generator->SetTexture(m_texture);
		SetImage();
	}
	else
	{
		if (!m_texture) //checks the state of the current texturue while we're at it
		{
			LOG_ERROR("The current texture has become invalid. Loading default texture fallback.");
			m_texture = Texture::LoadImage(DEFAULT_TEXTURE);
			m_generator->SetTexture(m_texture);
			SetImage();
		}
	}
}

void PEngine::IconComponent::SetTexture(const std::string filePath, const glm::ivec2 iconLayoutCount)
{
	m_texture = Texture::LoadImage(filePath);

	if (!m_texture)
	{
		LOG_ERROR(std::format("ERROR! File path {:s} is invalid. New texture could not be loaded. Loading default texture. ", filePath));
		m_texture = Texture::LoadImage(DEFAULT_TEXTURE);
	}

	m_generator = std::make_shared<IconAtlasGenerator>(m_texture, iconLayoutCount); //initalises text generator class which pre-loads font

	if (!m_generator)
	{
		LOG_ERROR("Icon Atlas Generator failed to initalise. Icon cannot be rendered and so will be disabled.");
		this->Disable();
	}
	else
	{
		m_size = m_generator->GetSegmentSize();
		GetBoxComponent()->SetContentSize(m_size);
		SetImage();
	}
}

void PEngine::IconComponent::SetSize(const glm::fvec2 size)
{
	LOG_WARNING("WARNING! Icons are locked to their original aspect ratio, so altering both their width and height should not be attempting. Resizing will use the width only.");
	if (!m_lockSize) {}
	//may need to go how text does it and have size be a multiplier
}

void PEngine::IconComponent::SetSize(const float scale)
{
	LOG_WARNING("WARNING! Icons are locked to their original aspect ratio, so altering both their width and height should not be attempting. Resizing will use the width only.");

	if (!m_lockSize) {}
	//may need to go how text does it and have size be a multiplier
}

void PEngine::IconComponent::SetImage()
{
	m_boxComponent = GetBoxComponent();
	glm::ivec2 iconPosition = VEC3_ZERO;

	if (m_boxComponent)
	{
		m_boxComponent->UpdatePosition();
		iconPosition = m_boxComponent->GetPosition();
		iconPosition = CalculateAlignedPosition(iconPosition, m_size);
	}
	 
	m_generator->AddIcon(iconPosition, m_iconID, m_colourStates[m_colourState]);
	m_generator->FinaliseMesh();
}

void PEngine::IconComponent::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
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

PEngine::IconComponent::~IconComponent()
{
	m_generator.reset();
	m_texture.reset();
}

#pragma endregion

#pragma region Button Component Stuff

PEngine::ButtonComponent::~ButtonComponent()
{
	m_targetImage.reset();
	m_label.reset();
}

void PEngine::ButtonComponent::UIStart()
{
	//creates a new image component for the button
	this->GetEntity()->RemoveComponent<BoxTransformComponent>(); //removes the button's box component since it uses the image's box component instead
	m_targetImage = GetEntity()->AddComponent<ImageComponent>();
	
	m_dispatcher = std::make_shared<Dispatcher<ButtonEventTypes>>();
	m_OnClickEvent = std::make_shared<ButtonEvent>();
}
void PEngine::ButtonComponent::Update(float deltatime)
{
	if (!m_isInteractable) { return; }
	
	glm::ivec2 imageDimensions = m_targetImage->GetSize() / 2;
	glm::ivec2 imagePosition = m_targetImage->GetPosition();

	/*imagePosition.x -= imageDimensions.x;
	imagePosition.y += imageDimensions.y;*/

	SetColourState(DEFAULT);
	m_isClicked = false;
	m_isHoveredOver = false;

	glm::ivec2 currentMousePosition = ConvertCartToScreen(Input::GetMousePosition());

	//checks if the mouse is within range of the button
	if ((imagePosition.x - imageDimensions.x <= currentMousePosition.x && currentMousePosition.x <= imagePosition.x + imageDimensions.x)
		&& (imagePosition.y + imageDimensions.y >= currentMousePosition.y && currentMousePosition.y >= imagePosition.y - imageDimensions.y))
	{
		m_isHoveredOver = true;
		m_targetImage->SetColourState(HOVERED);
		m_targetImage->ApplyStateColour();

		if (m_label)
		{
			m_label->SetColourState(HOVERED);
			m_label->ApplyStateColour();
		}
	}
	else
	{
		m_isHoveredOver = false;
		m_isClicked = false;
		m_targetImage->SetColourState(DEFAULT);
		m_targetImage->ApplyStateColour();

		if (m_label)
		{
			m_label->SetColourState(DEFAULT);
			m_label->ApplyStateColour();
		}
	}

	if (Input::IsMousePressed(Input::MouseButton::MOUSE_LEFT) && m_isHoveredOver)
	{
		m_isClicked = true;
		m_targetImage->SetColourState(ACTIVE);
		m_targetImage->ApplyStateColour();
		
		if (m_label)
		{
			m_label->SetColourState(ACTIVE);
			m_label->ApplyStateColour();
		}

		m_dispatcher->TriggerEvent(*m_OnClickEvent.get());
		OnClick();
	}
	else
	{
  		m_isClicked = false;
	}
}

void PEngine::ButtonComponent::SetIsInteractable(const bool interactable)
{
	//if there's been a change in state, update the visuals of the button occurdingly
	if (m_isInteractable != interactable)
	{
		if (interactable)
		{
			SetColourState(DEFAULT);
		}
		else
		{
			SetColourState(DEACTIVE);
		}
	}

	m_isInteractable = interactable;
}

void PEngine::ButtonComponent::SetColourState(const ColourState state)
{
	m_targetImage->SetColourState(state);
	m_targetImage->ApplyStateColour();

	if (m_label)
	{
		m_label->SetColourState(state);
		m_label->ApplyStateColour();
	}
}

void PEngine::ButtonComponent::ApplyStateColour()
{
	m_targetImage->ApplyStateColour();
	if (m_label)
	{
		m_label->ApplyStateColour();
	}
}

void PEngine::ButtonComponent::ChangeTargetImage(std::shared_ptr<ImageComponent> targetImage)
{
	m_targetImage.reset();
	m_targetImage = targetImage;
}
#pragma endregion

#pragma region Checkbox Stuff

PEngine::CheckboxComponent::~CheckboxComponent()
{
	m_targetImage.reset();
	m_label.reset();
}

void PEngine::CheckboxComponent::UIStart()
{
	
	//creates a new image component for the button
	this->GetEntity()->RemoveComponent<BoxTransformComponent>(); //removes the button's box component since it uses the image's box component instead
	m_targetImage = GetEntity()->AddComponent<ImageComponent>();

	m_label = Engine::GetCurrentScene()->AddEntity(GetEntity())->AddComponent<IconComponent>();

	//sets icon to be the size of the image
	//locks size so that it can't be accidentally altered
	m_label->SetSizeLock(false);
	m_label->SetSize(m_targetImage->GetSize());
	m_label->SetSizeLock(true);
	m_label->Disable();

	//sets all states to default so that colour doesnt change when checkbox is interacted with 
	for (auto state : m_colourStates)
	{
		//no hue shift, full saturation, full value
		m_targetImage->ChangeStateColour(state.first, { 0.0f, 1.0f, 1.0f });
	}

	m_dispatcher = std::make_shared<Dispatcher<ButtonEventTypes>>();
	m_OnClickEvent = std::make_shared<ButtonEvent>();
}

void PEngine::CheckboxComponent::OnClick()
{
	/*if (m_isOn)
	{
		m_isOn = false;
	}
	else
	{
		m_isOn = true;
	}*/
	
	m_isOn = !m_isOn; //toggles the checkbox's state

	if (m_isOn)
	{
		m_label->Enable();
	}
	else
	{
		m_label->Disable();
	}
	
}

void PEngine::CheckboxComponent::SetState(const bool state)
{
	m_isOn = state;
	
	if (m_isOn)
	{
		m_label->Enable();
	}
	else
	{
		m_label->Disable();
	}
}

#pragma endregion


#pragma region Canvas Component Stuff

void PEngine::CanvasComponent::Start()
{
	//Dispatcher<RenderServerEvents>::Observer lamba = []() { return this->RepositionUI(RenderPass::); };
	RenderServer::GetDispatcher()->Subscribe(RenderServerEvents::SCREEN_RESIZED, std::bind(&CanvasComponent::RepositionUI, this, std::placeholders::_1));
	m_size = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };
}

void PEngine::CanvasComponent::RepositionUI(const Event<RenderServerEvents>& event)
{
	LOG_SUCCESS("Window has been resized. Updating UI alignments");
	
	glm::ivec2 newWinSize = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };
	Hierarchy* hierachy = GetEntity()->GetComponent<Hierarchy>();

	std::vector<std::shared_ptr<Entity>> children = hierachy->GetChildren();

	BoxTransformComponent* childBox = nullptr;
	glm::ivec2 boxDimensions = VEC2_ZERO;

	for (std::shared_ptr<Entity> child : children)
	{
		childBox = child->GetComponent<BoxTransformComponent>();

		if (!childBox)
		{
			LOG_WARNING("ERROR! UI Element's box component is invalid. Creating new box component.");
			child->AddComponent<BoxTransformComponent>();
			childBox = child->GetComponent<BoxTransformComponent>();
			boxDimensions = newWinSize;
		}
		
		CalculateRelativePosition(childBox);

		//grabs a copy of the base version of the UI element in order to run the UI update function (to apply changes)
		UIElement* uiComponent = child->GetComponent<UIElement>();

		if (uiComponent)
		{
			uiComponent->UpdateUI();
			UpdateChildUI(child->GetComponent<Hierarchy>());
		}
		else
		{
			LOG_ERROR("ERROR! Shouldn't be happening. But was triggered by a UI entity not having a component that derives from UIElement (maybe was referencing a canvas?)");
		}
		
	}

	m_size = newWinSize;
}

void PEngine::CanvasComponent::UpdateChildUI(Hierarchy* parent)
{
	if (!parent) { return; }
	for (auto& child : parent->GetChildren())
	{
		child->GetComponent<UIElement>()->UpdateUI();
		UpdateChildUI(child->GetComponent<Hierarchy>());
	}
}
void PEngine::CanvasComponent::CalculateRelativePosition(BoxTransformComponent* childBox)
{
	if (childBox == nullptr)
	{
		return;
	}


	glm::fvec2 newWinSize = { RenderServer::GetWindowSize().x / 2, RenderServer::GetWindowSize().y / 2 };
	glm::fvec2 sizeDif = newWinSize - (glm::fvec2)childBox->GetDimensions();

	glm::fvec2 positionOffset = VEC2_ZERO;
	glm::fvec2 dimensionScale = VEC2_ZERO; //the % increase / decrease in dimensions
	glm::fvec2 currentPosition = childBox->GetPosition(); //object's current position
	glm::fvec2 boxDimensions = childBox->GetDimensions(); //object's current box dimensions

	dimensionScale = sizeDif / boxDimensions;
	dimensionScale += 1; //+ 1 to make it a multiplier
	boxDimensions *= dimensionScale * childBox->GetDimensionScale();

	childBox->SetDimensions(boxDimensions);

	childBox->UpdatePosition();

}

void PEngine::CanvasComponent::SetUIVisibility(const bool visible)
{
	m_visible = visible;

	CheckboxComponent* checkbox = nullptr;
	for (auto child : GetEntity()->GetComponent<Hierarchy>()->GetChildren())
	{
		SetChildVisibility(child, visible);

		//ensures checkbox labels arent mistakenly made visible if they're are in an "off" state
		if (visible)
		{
			checkbox = child->GetComponent<CheckboxComponent>();
			if (checkbox && !checkbox->IsOn())
			{
				checkbox->SetState(false);
			}
		}
		
		
	}
}

void PEngine::CanvasComponent::SetChildVisibility(std::weak_ptr<Entity> child, const bool visible)
{
	for (auto& component : child.lock()->GetAllComponents())
	{
		if (visible)
		{
			component->Enable();
		}
		else
		{
			component->Disable();
		}
	}

	for (auto grandchild : child.lock()->GetComponent<Hierarchy>()->GetChildren())
	{
		SetChildVisibility(grandchild, visible);
	}
}
#pragma endregion

#pragma region UI Loader Stuff
static PEngine::UILoader* s_instance = nullptr;

bool PEngine::UILoader::Init()
{
	if (GetInstance() == nullptr)
	{
		LOG_ERROR("UI loader failed to initalise");
		return false; //initalises singleton
	}
	
	
	LOG_SUCCESS("Logger Init Success");
	return true;
}

void PEngine::UILoader::Destroy()
{
	if (UILoader::GetInstance() == nullptr)
	{
		std::cout << "UI Loader has already been shutdown! Did you mean to call destroy?" << '\n';
		return;
	}

	LOG_SUCCESS("UI Loader Has Been Shut Down!");

	delete s_instance;
	s_instance = nullptr;
}

PEngine::UILoader* PEngine::UILoader::GetInstance()
{
	if (s_instance == nullptr)
	{
		s_instance = new UILoader();
	}
	return s_instance;
}

PEngine::BoxAlignmentVertical PEngine::UILoader::StringToVertAlign(const std::string text)
{
	if (text == "top")
	{
		return BoxAlignmentVertical::ALIGN_TOP;
	}
	else if (text == "middle")
	{
		return BoxAlignmentVertical::ALIGN_MIDDLE;
	}
	else if (text == "bottom")
	{
		return BoxAlignmentVertical::ALIGN_BOTTOM;
	}

	LOG_WARNING("WARNING!" + text + " is not a valid alignment type. Defaulting to middle.");
	return BoxAlignmentVertical::ALIGN_MIDDLE;
}

PEngine::BoxAlignmentHorizontal PEngine::UILoader::StringToHorzAlign(const std::string text)
{
	if (text == "left")
	{
		return BoxAlignmentHorizontal::ALIGN_LEFT;
	}
	else if (text == "center")
	{
		return BoxAlignmentHorizontal::ALIGN_CENTER;
	}
	else if (text == "right")
	{
		return BoxAlignmentHorizontal::ALIGN_RIGHT;
	}

	LOG_WARNING("WARNING!" + text + " is not a valid alignment type. Defaulting to center.");
	return BoxAlignmentHorizontal::ALIGN_CENTER;
}

PEngine::TextGenerator::TextAlign PEngine::UILoader::StringToTextAlign(const std::string text)
{
	if (text == "left")
	{
		return PEngine::TextGenerator::TextAlign::ALIGN_LEFT;
	}
	else if (text == "center")
	{
		return PEngine::TextGenerator::TextAlign::ALIGN_CENTER;
	}
	else if (text == "right")
	{
		return PEngine::TextGenerator::TextAlign::ALIGN_RIGHT;
	}

	LOG_WARNING("WARNING!" + text + " is not a valid alignment type. Defaulting to center.");
	return PEngine::TextGenerator::TextAlign::ALIGN_CENTER;
}

std::shared_ptr<PEngine::ImageComponent> PEngine::UILoader::LoadImage(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset)
{
	std::shared_ptr<ImageComponent> image = entity->AddComponent<ImageComponent>();
	ImageTemplate imageTemplate = ImageTemplate();
	//following if checks ensure the value being loaded is valid

	if (jsonData["style"].is_string())
	{
		try
		{
			//attempts to populate ui element
			imageTemplate = std::get<ImageTemplate>(s_instance->m_uiStyles[jsonData["style"].get<std::string>()]);
			
		}
		catch (const std::out_of_range&)
		{
			LOG_WARNING("ERROR! Style " + jsonData["style"].get<std::string>() + " does not exist. Loading default element");
		}

		imageTemplate.size.x = imageTemplate.size.x == -1 ? RenderServer::GetWindowSize().x : imageTemplate.size.x;
		imageTemplate.size.y = imageTemplate.size.y == -1 ? RenderServer::GetWindowSize().y : imageTemplate.size.y;

		image->SetSize(imageTemplate.size);
		//image->GetBoxComponent()->SetScale({ 0.2f, 0.2f });
		image->GetBoxComponent()->SetAnchor(imageTemplate.horzAlign, imageTemplate.vertAlign);
		image->GetBoxComponent()->SetDimensions(imageTemplate.size);
		image->GetBoxComponent()->UpdatePosition();

	}
	else
	{
		LOG_WARNING("WARNING! An image's 'style' JSON value is not a string and so applying a style will be skipped.");

	}

	if (jsonData["filePath"].is_string())
	{
		image->SetTexture(jsonData["filePath"].get<std::string>());
	}
	else
	{
		LOG_WARNING("WARNING! An image's 'file path' JSON value is not a string and so setting a texture will be skipped.");
	}
	
	if (jsonData.contains("offset_type"))
	{
		if (jsonData["offset_type"].is_string())
		{
			std::string offsetType = jsonData["offset_type"].get<std::string>();

			if (offsetType == "percentage")
			{
				image->GetBoxComponent()->SetPositionType(PERCENTAGE);
			}
			else if (offsetType == "pixel")
			{
				image->GetBoxComponent()->SetPositionType(PIXEL);
			}
			else
			{
				LOG_WARNING("WARNING! An image's 'offset_type' JSON value is not 'percentage' or 'pixel'. Type will default to 'pixel'.");
			}
		}
		else
		{
			LOG_WARNING("WARNING! An image's 'position_x or position_y' JSON value is not a number and so offset type will be set to 'pixel'.");
			image->GetBoxComponent()->SetPositionType(PIXEL);
		}
	}
	
	if (jsonData.contains("position_x") && jsonData.contains("position_y"))
	{
		if (jsonData["position_x"].is_number() && jsonData["position_y"].is_number())
		{
			//sets image position
			glm::fvec2 positionOffset = { jsonData["position_x"].get<int>(), jsonData["position_y"].get<int>() };
			positionOffset += flowOffset.flowPosition;
			image->GetBoxComponent()->SetPosition(positionOffset);
		}
		else
		{
			LOG_WARNING("WARNING! An image's 'position_x or position_y' JSON value is not a number and so setting an offset will be skipped.");
		}
	}
	
	image->SetImage();

	return image;
}

std::shared_ptr<PEngine::IconComponent> PEngine::UILoader::LoadIcon(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset)
{
	std::shared_ptr<IconComponent> icon = entity->AddComponent<IconComponent>();
	IconTemplate iconTemplate = IconTemplate();
	//following if checks ensure the value being loaded is valid

	//auto jsonElement = jsonData["tree"]["children"].at(index);

	if (jsonData["style"].is_string())
	{
		try
		{
			//attempts to populate ui element
			iconTemplate = std::get<IconTemplate>(s_instance->m_uiStyles[jsonData["style"].get<std::string>()]);

		}
		catch (const std::out_of_range&)
		{
			LOG_WARNING("ERROR! Style " + jsonData["style"].get<std::string>() + " does not exist. Loading default element");
		}

		//icon->SetSize(iconTemplate.size);
		icon->GetBoxComponent()->SetAnchor(iconTemplate.horzAlign, iconTemplate.vertAlign);
		//icon->GetBoxComponent()->SetDimensions(imageTemplate.size);
		icon->GetBoxComponent()->UpdatePosition();
	}
	else
	{
		LOG_WARNING("WARNING! An image's 'style' JSON value is not a string and so applying a style will be skipped.");

	}

	if (jsonData["id"].is_string())
	{
		//if the id is a string, means dev is attempting to load a preset icon translation
		//uses data stored in the icon translater and ignores any other filepath or atlas data set in the json

		IconTranslator::ButtonTypes type = IconTranslator::ConvertStringToButtonType(jsonData["id"].get<std::string>());
		if (type != IconTranslator::ButtonTypes::MAX_TYPE)
		{
			icon->SetTexture(IconTranslator::GetAtlas(), IconTranslator::GetAtlasDimensions());
			icon->SetIconID(IconTranslator::GetIDFromButtonLabel(IconTranslator::GetLabelFromButtonType(type)));

		}
		else
		{
			icon->SetTexture(DEFAULT_TEXTURE, {10,10});
		}		
	}
	else if (jsonData["id"].is_number() && jsonData["filePath"].is_string() && jsonData["atlas_rows"].is_number() && jsonData["atlas_columns"].is_number())
	{
		//otherwise, it checks to see if the all the necessary information is present to load an icon directly
		icon->SetTexture(jsonData["filePath"].get<std::string>(), 
			{ jsonData["atlas_columns"].get<int>(), jsonData["atlas_rows"].get<int>() });

		icon->SetIconID(jsonData["id"].get<int>());
	}
	else
	{
		icon->SetTexture(DEFAULT_TEXTURE,{ 10, 10});

		icon->SetIconID(0);
		LOG_WARNING("WARNING! The atlas icon's filepath, id, or atlas dimensions are invalid.");
	}

	if (jsonData.contains("offset_type"))
	{
		if (jsonData["offset_type"].is_string())
		{
			std::string offsetType = jsonData["offset_type"].get<std::string>();

			if (offsetType == "percentage")
			{
				icon->GetBoxComponent()->SetPositionType(PERCENTAGE);
			}
			else if (offsetType == "pixel")
			{
				icon->GetBoxComponent()->SetPositionType(PIXEL);
			}
			else
			{
				LOG_WARNING("WARNING! An image's 'offset_type' JSON value is not 'percentage' or 'pixel'. Type will default to 'pixel'.");
			}
		}
		else
		{
			LOG_WARNING("WARNING! An image's 'position_x or position_y' JSON value is not a number and so offset type will be set to 'pixel'.");
			icon->GetBoxComponent()->SetPositionType(PIXEL);
		}
	}
	else
	{
		icon->GetBoxComponent()->SetPositionType(PIXEL);
	}
	
	if (jsonData.contains("position_x") && jsonData.contains("position_y"))
	{
		if (jsonData["position_x"].is_number() && jsonData["position_y"].is_number())
		{
			//sets image position
			glm::fvec2 positionOffset = { jsonData["position_x"].get<int>(), jsonData["position_y"].get<int>() };
			positionOffset += flowOffset.flowPosition;
			icon->GetBoxComponent()->SetPosition(positionOffset);
		}
		else
		{
			LOG_WARNING("WARNING! An image's 'position_x or position_y' JSON value is not a number and so setting an offset will be skipped.");
		}
	}

	icon->SetImage();
	return icon;
}

std::shared_ptr<PEngine::TextComponent> PEngine::UILoader::LoadText(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset)
{
	std::shared_ptr<TextComponent> text = entity->AddComponent<TextComponent>();
	TextTemplate textTemplate = TextTemplate();
	//following if checks ensure the value being loaded is valid

	if (jsonData["style"].is_string())
	{
		try
		{
			//attempts to populate ui element
			textTemplate = std::get<TextTemplate>(s_instance->m_uiStyles[jsonData["style"].get<std::string>()]);

		}
		catch (const std::out_of_range&)
		{
			LOG_WARNING("ERROR! Style " + jsonData["style"].get<std::string>() + " does not exist. Loading default element");
		}
		catch (const std::bad_variant_access&)
		{
			LOG_WARNING("WARNING! The style attempted to be loaded is requesting a different template type to the one that is being loaded. (Alternative instead of a text template)");
		}

		text->SetAppearance(textTemplate.bold, textTemplate.italic, textTemplate.color, textTemplate.spacing);
		Transform* transform = entity->GetComponent<Transform>();

		glm::vec3 scale = transform->GetScale();
		/*scale *= (float)textTemplate.fontSize / 100.0f;
		entity->GetComponent<Transform>()->SetScale(scale);*/
		text->SetTextSize(textTemplate.fontSize);
		
		text->SetTextWrap(textTemplate.wrapText);
		text->SetTextAlignmentType(textTemplate.textAlign);
		text->GetBoxComponent()->SetAnchor(BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ, textTemplate.vertAlign);
		//text->GetBoxComponent()->UpdatePosition();

		Hierarchy* parent = entity->GetComponent<Hierarchy>();

		if (parent)
		{
			BoxTransformComponent* parentBox = parent->GetEntity()->GetComponent<BoxTransformComponent>();

			if (parentBox)
			{
				textTemplate.boxDimension.x = textTemplate.boxDimension.x == -1 ? parentBox->GetDimensions().x : textTemplate.boxDimension.x;
				textTemplate.boxDimension.y = textTemplate.boxDimension.y == -1 ? parentBox->GetDimensions().y : textTemplate.boxDimension.y;
				text->GetBoxComponent()->SetDimensions(textTemplate.boxDimension);
			}
		}
	}
	else
	{
		LOG_WARNING("WARNING! An text's 'style' JSON value is not a string and so applying a style will be skipped.");

	}

	if (jsonData.contains("offset_type"))
	{
		if (jsonData["offset_type"].is_string())
		{
			std::string offsetType = jsonData["offset_type"].get<std::string>();

			if (offsetType == "percentage")
			{
				text->GetBoxComponent()->SetPositionType(PERCENTAGE);
			}
			else if (offsetType == "pixel")
			{
				text->GetBoxComponent()->SetPositionType(PIXEL);
			}
			else
			{
				LOG_WARNING("WARNING! An text's 'offset_type' JSON value is not 'percentage' or 'pixel'. Type will default to 'pixel'.");
			}
		}
		else
		{
			LOG_WARNING("WARNING! An text's 'offset_type' JSON value is not a string and so setting an offset will be skipped. Type will default to 'pixel'.");
			text->GetBoxComponent()->SetPositionType(PIXEL);
		}
	}
	else
	{
		text->GetBoxComponent()->SetPositionType(PIXEL);
	}
	

	//sets image position
	glm::fvec2 positionOffset = VEC2_ZERO;

	if (jsonData.contains("position_x") && jsonData.contains("position_y"))
	{
		if (jsonData["position_x"].is_number() && jsonData["position_y"].is_number())
		{
			positionOffset = { jsonData["position_x"].get<int>(), jsonData["position_y"].get<int>() };
		}
		else
		{
			LOG_WARNING("WARNING! An text's 'position_x or position_y' JSON value is not a number and so setting an offset will be skipped.");
		}
	}
	
	if (text->GetBoxComponent()->GetPositionType() == PERCENTAGE)
	{
		//converts the pixel collision offset into a percentage offset
		positionOffset += flowOffset.flowPosition / ((static_cast<glm::fvec2>(RenderServer::GetWindowSize()) / 2.0f)) * 100.0f;
	}
	else
	{
		positionOffset += flowOffset.flowPosition;
	}

	text->GetBoxComponent()->SetPosition(positionOffset);


	if (jsonData["text"].is_string())
	{
		text->SetText(jsonData["text"].get<std::string>());
	}
	else
	{
		LOG_WARNING("WARNING! A text's 'text' JSON value is not a string and so setting the will be skipped.");
	}

	return text;
	
}

void PEngine::UILoader::LoadButton(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset)
{
	std::shared_ptr<ButtonComponent> button = entity->AddComponent<ButtonComponent>();
	button->ResetTargetImage();

	//removes the old components
	entity->RemoveComponent<BoxTransformComponent>();
	entity->RemoveComponent<ImageComponent>();
	
	//loads a new image components and assigns it as the button render image
	//flow offset gets passed because the image is the one managing the box component
	button->SetTargetImage(LoadImage(entity, index, jsonData, flowOffset));

	if (jsonData.contains("has_label"))
	{
		if (jsonData["has_label"].is_boolean())
		{
			//send in the child entity to make the text label parented to the button entity  
			button->SetLabelReference(LoadText(entity->GetComponent<Hierarchy>()->GetChildren()[0], index, jsonData["label"]));
		}
	}
	
}

void PEngine::UILoader::LoadCheckbox(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset)
{
	std::shared_ptr<CheckboxComponent> checkbox = entity->AddComponent<CheckboxComponent>();
	checkbox->ResetTargetImage();

	checkbox->GetEntity()->GetComponent<Hierarchy>()->RemoveChild(checkbox->GetLabelRefernce().lock()->GetEntity());
	//destroys the pre-made child to get ready to load a new one
	checkbox->GetLabelRefernce().reset();


	//removes the old components
	entity->RemoveComponent<BoxTransformComponent>();
	entity->RemoveComponent<ImageComponent>();

	//loads a new image components and assigns it as the button render image
	//flow offset gets passed because the image is the one managing the box component
	checkbox->SetTargetImage(LoadImage(entity, index, jsonData, flowOffset));

	//send in the child entity to make the text label parented to the button entity  
	checkbox->SetLabelReference(LoadIcon(entity->GetComponent<Hierarchy>()->GetChildren()[0], index, jsonData["label"]));
}

void PEngine::UILoader::LoadElement(std::shared_ptr<Scene> scene, Hierarchy* parent, const int index, Json& jsonData, int level, FlowData flowOffset)
{
	//std::string s = child.value();
	std::shared_ptr<Entity> entity = scene->AddEntity(parent->GetEntity()); //creates an entity for the new ui element
	//entity->GetComponent<Hierarchy>()->SetParent();
	Hierarchy* parentToPass = parent;

	auto jsonElement = level == 0 ? jsonData["tree"]["children"].at(index) : jsonData["children"].at(index);
	bool parentIsGroup = false;
	bool startPointSet = false;
	if (entity)
	{
		if (jsonElement.contains("tag"))
		{
			if (jsonElement["tag"].is_string())
			{
				//sets the entity name for engine lookup
				entity->SetEntityName(jsonElement["tag"].get<std::string>());
			}
			else
			{
				LOG_WARNING("WARNING! A UI element's 'tag' JSON value is not a string. The entity name will not be updated.\n\n");
			}
			
		}

		
		//loads a image template
		if (jsonElement["type"] == "image")
		{
			if (jsonElement["is_button"].is_boolean())
			{
				if (jsonElement["is_button"].get<bool>())
				{
					//if (jsonElement["has_label"].is_boolean())
					//{
					//	//loops through and creates entities for all ui elements in the tree
					//	int index = -1;
					//	for (auto& child : jsonElement["children"].items())
					//	{
					//		LoadElement(scene, entity->GetComponent<Hierarchy>(), std::stoi(child.key()), jsonElement, level + 1, VEC2_ZERO);
					//	}
					//}
					//adds a child 
					scene->AddEntity(entity);
					//childEntity->GetComponent<Hierarchy>()->SetParent(entity);
					//Adds and populate's a button component
					LoadButton(entity, index, jsonElement, flowOffset);
				}
				else
				{
					//Adds and populate's an image component
					LoadImage(entity, index, jsonElement, flowOffset);
				}
			}
			else
			{
				LOG_WARNING("WARNING! An image element's 'is_button' JSON value is not a bool. Assuming it is a static image.");
				
				//Adds and populate's an image component
				LoadImage(entity, index, jsonElement, flowOffset);
			}
			

		}
		else if (jsonElement["type"] == "text") //loads a image template
		{
			//Adds and populate's an image component
			LoadText(entity, index, jsonElement, flowOffset);

		}
		else if (jsonElement["type"] == "icon")
		{
			LoadIcon(entity, index, jsonElement, flowOffset);
		}
		else if (jsonElement["type"] == "checkbox")
		{
			scene->AddEntity(entity);
			LoadCheckbox(entity, index, jsonElement, flowOffset);
		}
		else if (jsonElement["type"] == "group")
		{
			flowOffset = flowOffset.childLevel == INT_MAX ? FlowData() : flowOffset;
			//loads flow data for the group layout

			if (jsonElement.contains("horz_flow"))
			{
				if (jsonElement["horz_flow"].is_number())
				{
					flowOffset.offset.x = jsonElement["horz_flow"].get<float>();
					flowOffset.childLevel = level;
					//flowOffset.childLevel = level - 1;
				}
				else
				{
					LOG_WARNING("WARNING! An element's 'horz_flow' JSON value is not a number and so will be skipped.");
				}
			}
			
			if (jsonElement.contains("vert_flow"))
			{
				if (jsonElement["vert_flow"].is_number())
				{
					flowOffset.offset.y = jsonElement["vert_flow"].get<float>();
					flowOffset.childLevel = level;
					//flowOffset.childLevel = level - 1;
				}
				else
				{
					LOG_WARNING("WARNING! An element's 'vert_flow' JSON value is not a number and so will be skipped.");
				}
			}
			
			parentIsGroup = true;

		}
		else
		{
			LOG_WARNING("WARNING! Provided element type is an invalid element type. Refer to docs for valid element types.");
		}

		if (jsonElement["children"].is_array())
		{
			//groups are a JSON element ONLY so cannot be scene parents (because they represent no element)
			if (parentIsGroup)
			{
				parentToPass = parent;

				if (level == flowOffset.childLevel)
				{
					if (jsonElement.contains("offset_x"))
					{
						//offsets the group position 
						if (jsonElement["offset_x"].is_number())
						{
							flowOffset.flowPosition.x += jsonElement["offset_x"].get<float>();
						}
					}
					
					if (jsonElement.contains("offset_y"))
					{
						if (jsonElement["offset_y"].is_number())
						{
							flowOffset.flowPosition.y += jsonElement["offset_y"].get<float>();
						}
					}
				}
			}
			else
			{
				parentToPass = entity->GetComponent<Hierarchy>();
				startPointSet = true; //skips the starting point offset check
			}


			//loops through and creates entities for all ui elements in the tree
			int index = -1;
			for (auto& child : jsonElement["children"].items())
			{

				if (level == flowOffset.childLevel)
				{
					//level is not incrimented in a group setting because groups cannot be parents
					//level = parentIsGroup ? level : level + 1;
					LoadElement(scene, parentToPass, std::stoi(child.key()), jsonElement, level + 1, flowOffset);
					flowOffset.flowPosition += flowOffset.offset; //ensures subsequent children's positions are also offset
				}
				else
				{
					FlowData flowData = FlowData(); //empty default flowoffset value
					LoadElement(scene, parentToPass, std::stoi(child.key()), jsonElement, level + 1, flowData);
				}
			}
		}
	}
}

void PEngine::UILoader::LoadUI(std::shared_ptr<Scene> scene, const std::vector<std::string>& styleJSONs = {}, const std::vector<std::string>& contentJSONs = {})
{
	Json styleJSONData;
	Json contentJSONData;

	ImageTemplate imageTemplate = ImageTemplate();
	TextTemplate textTemplate = TextTemplate();
	IconTemplate iconTemplate = IconTemplate();
	//CheckboxTemplate checkboxTemplate = CheckboxTemplate();
	
	std::shared_ptr<Entity> entity = nullptr;
	std::shared_ptr<Entity> childEntity = nullptr;
	std::shared_ptr<CanvasComponent> canvas = nullptr;
	Hierarchy* hierachy = nullptr;


	std::shared_ptr<TextComponent> text = nullptr;
	std::shared_ptr<ButtonComponent> button = nullptr;

	FlowData flowData = FlowData(); //default FlowData value

	glm::ivec2 size = VEC2_ZERO;

	//loads all the style guides provided
	for (auto jsonFile : styleJSONs)
	{
		std::vector<uint8_t> styleData = Filesystem::Load(jsonFile);

		if (!styleData.empty())
		{
			try
			{
				styleJSONData = Json::parse(styleData);

				if (styleJSONData.is_null())
				{
					LOG_WARNING("ERROR! Json file " + jsonFile + " is empty/cannot be loaded. It returned null.");
				}
				else
				{
					if (styleJSONData["styles"].is_array())
					{
						for (auto element : styleJSONData["styles"].items())
						{

							//loads a image template
							if (element.value()["element"] == "image")
							{
								imageTemplate = ImageTemplate();
								//following if checks ensure the value being loaded is valid

								if (element.value()["attributes"].contains("image_width"))
								{
									if (element.value()["attributes"]["image_width"].is_number())
									{
										imageTemplate.size.x = element.value()["attributes"]["image_width"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! An image element's 'image width' JSON value is not a number and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("image_height"))
								{
									if (element.value()["attributes"]["image_height"].is_number())
									{
										imageTemplate.size.y = element.value()["attributes"]["image_height"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! An image element's 'image height' JSON value is not a number and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("horz_align"))
								{
									if (element.value()["attributes"]["horz_align"].is_string())
									{
										imageTemplate.horzAlign = StringToHorzAlign(element.value()["attributes"]["horz_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An image element's 'horz align' JSON value is not a string and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("vert_align"))
								{
									if (element.value()["attributes"]["vert_align"].is_string())
									{
										imageTemplate.vertAlign = StringToVertAlign(element.value()["attributes"]["vert_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An image element's 'vert align' JSON value is not a string and so will be skipped.");
									}
								}
								
								//stores the template if the tag is valid
								//overwrites and existing template if the tag is duplicated
								if (element.value()["tag"].is_string())
								{
									s_instance->m_uiStyles.insert_or_assign(element.value()["tag"].get<std::string>(), imageTemplate);
								}
								else
								{
									LOG_WARNING("WARNING! Tag is not a string and so is invalid. Template has not been added to the list of availible styles");
								}

							}
							else if (element.value()["element"] == "icon")
							{
								iconTemplate = IconTemplate();
								//following if checks ensure the value being loaded is valid

								if (element.value()["attributes"].contains("scale"))
								{
									if (element.value()["attributes"]["scale"].is_number())
									{
										iconTemplate.scale = element.value()["attributes"]["scale"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! An icon element's 'scale' JSON value is not a float and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("horz_align"))
								{
									if (element.value()["attributes"]["horz_align"].is_string())
									{
										iconTemplate.horzAlign = StringToHorzAlign(element.value()["attributes"]["horz_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An icon element's 'horz_align' JSON value is not a string and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("vert_align"))
								{
									if (element.value()["attributes"]["vert_align"].is_string())
									{
										iconTemplate.vertAlign = StringToVertAlign(element.value()["attributes"]["vert_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An icon element's 'vert_align' JSON value is not a string and so will be skipped.");
									}
								}

								

								//stores the template if the tag is valid
								//overwrites and existing template if the tag is duplicated
								if (element.value()["tag"].is_string())
								{
									s_instance->m_uiStyles.insert_or_assign(element.value()["tag"].get<std::string>(), iconTemplate);
								}
								else
								{
									LOG_WARNING("WARNING! Tag is not a string and so is invalid. Template has not been added to the list of availible styles");
								}

							}
							else if (element.value()["element"] == "checkbox")
							{
								imageTemplate = ImageTemplate();
								//following if checks ensure the value being loaded is valid

								if (element.value()["attributes"].contains("scale"))
								{
									if (element.value()["attributes"]["scale"].is_number())
									{
										imageTemplate.size.x = element.value()["attributes"]["scale"].get<float>();
										imageTemplate.size.y = element.value()["attributes"]["scale"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! An checkbox element's 'scale' JSON value is not a string and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("horz_align"))
								{
									if (element.value()["attributes"]["horz_align"].is_string())
									{
										imageTemplate.horzAlign = StringToHorzAlign(element.value()["attributes"]["horz_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An checkbox element's 'horz_align' JSON value is not a string and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("vert_align"))
								{
									if (element.value()["attributes"]["vert_align"].is_string())
									{
										imageTemplate.vertAlign = StringToVertAlign(element.value()["attributes"]["vert_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! An checkbox element's 'vert_align' JSON value is not a string and so will be skipped.");
									}

								}
								

								//stores the template if the tag is valid
								//overwrites and existing template if the tag is duplicated
								if (element.value()["tag"].is_string())
								{
									s_instance->m_uiStyles.insert_or_assign(element.value()["tag"].get<std::string>(), imageTemplate);
								}
								else
								{
									LOG_WARNING("WARNING! Tag is not a string and so is invalid. Template has not been added to the list of availible styles");
								}

							}
							else if (element.value()["element"] == "text")
							{
								textTemplate = TextTemplate();
								// following if checks ensure the value being loaded is valid

								if (element.value()["attributes"].contains("line_spacing"))
								{
									if (element.value()["attributes"]["line_spacing"].is_number())
									{
										textTemplate.spacing.y = element.value()["attributes"]["line_spacing"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'line_spacing' JSON value is not an int and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("kerning"))
								{
									if (element.value()["attributes"]["kerning"].is_number())
									{
										textTemplate.spacing.x = element.value()["attributes"]["kerning"].get<float>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'kerning' JSON value is not an int and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("font_size"))
								{
									if (element.value()["attributes"]["font_size"].is_number())
									{
										textTemplate.fontSize = element.value()["attributes"]["font_size"].get<int>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'font_size' JSON value is not an int and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("wrap_text"))
								{
									if (element.value()["attributes"]["wrap_text"].is_boolean())
									{
										textTemplate.wrapText = element.value()["attributes"]["wrap_text"].get<bool>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'wrap_text' JSON value is not a bool and so will be skipped.");
									}
								}

								
								if (element.value()["attributes"].contains("italic"))
								{
									if (element.value()["attributes"]["italic"].is_boolean())
									{
										textTemplate.italic = element.value()["attributes"]["italic"].get<bool>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'italic' JSON value is not a bool and so will be skipped.");
									}
								}

								if (element.value()["attributes"].contains("italic"))
								{
									if (element.value()["attributes"]["bold"].is_boolean())
									{
										textTemplate.italic = element.value()["attributes"]["bold"].get<bool>();
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'bold' JSON value is not a bool and so will be skipped.");
									}
								}

								if (element.value()["attributes"].contains("horz_align"))
								{
									if (element.value()["attributes"]["horz_align"].is_string())
									{
										textTemplate.textAlign = StringToTextAlign(element.value()["attributes"]["horz_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'horz align' JSON value is not a string and so will be skipped.");
									}
								}

								if (element.value()["attributes"].contains("vert_align"))
								{
									if (element.value()["attributes"]["vert_align"].is_string())
									{
										textTemplate.vertAlign = StringToVertAlign(element.value()["attributes"]["vert_align"].get<std::string>());
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'vert align' JSON value is not a string and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("box_width"))
								{
									if (element.value()["attributes"]["box_width"].is_number())
									{
										textTemplate.boxDimension.x = element.value()["attributes"]["box_width"].get<float>();
										//textTemplate.boxDimension.x = textTemplate.boxDimension.x == -1 ? RenderServer::GetWindowSize().x : textTemplate.boxDimension.x;
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'box width' JSON value is not a number and so will be skipped.");
									}
								}
								
								if (element.value()["attributes"].contains("box_height"))
								{
									if (element.value()["attributes"]["box_height"].is_number())
									{
										textTemplate.boxDimension.y = element.value()["attributes"]["box_height"].get<float>();
										//textTemplate.boxDimension.y = textTemplate.boxDimension.y == -1 ? RenderServer::GetWindowSize().y : textTemplate.boxDimension.y;
									}
									else
									{
										LOG_WARNING("WARNING! A text element's 'box height' JSON value is not a number and so will be skipped.");
									}
								}
								

								//stores the template if the tag is valid
								//overwrites and existing template if the tag is duplicated
								if (element.value()["tag"].is_string())
								{
									s_instance->m_uiStyles.insert_or_assign(element.value()["tag"].get<std::string>(), textTemplate);
								}
								else
								{
									LOG_WARNING("WARNING! Tag is not a string and so is invalid. Template has not been added to the list of availible styles");
								}

							}
							else
							{
								LOG_WARNING("WARNING! Provided element type is an invalid element type. Refer to docs for valid element types.");
							}

						}
					}
					else
					{
						LOG_WARNING("WARNING! Current style is not set as a json array and so will not be loaded");
					}
				}
			}
			catch (const std::exception&)
			{
				LOG_WARNING("ERROR! Unable to parse JSON. File may be invalid.");
			}
			

		}
		else
		{
			LOG_WARNING("ERROR! JSON file" + jsonFile + " could not be loaded via filesytem.");
		}
	}

	//loads all the style guides provided
	for (auto jsonFile : contentJSONs)
	{
		std::vector<uint8_t> contentData = Filesystem::Load(jsonFile);

		if (!contentData.empty())
		{
			contentJSONData = Json::parse(contentData);

			if (contentJSONData.is_null())
			{
				LOG_ERROR("ERROR! Json file " + jsonFile + " is empty/cannot be loaded. It returned null.");
			}
			else
			{
				entity = scene->AddEntity();
				hierachy = entity->GetComponent<Hierarchy>();
				//creates a new canvas for the tree and sets it's size
				canvas = entity->AddComponent<CanvasComponent>();

				if (contentJSONData["tree"].contains("tag"))
				{
					if (contentJSONData["tree"]["tag"].is_string())
					{
						entity->SetEntityName(contentJSONData["tree"]["tag"].get<std::string>());
					}
					else
					{
						LOG_WARNING("WARNING! A canvas element's 'tag' JSON value is not a string. Naming the entity will be skipped.");
					}
				}
				

				int index = -1;
				//loops through and creates entities for all ui elements in the tree
				for (auto& child : contentJSONData["tree"]["children"].items())
				{
					flowData = FlowData();
					LoadElement(scene, hierachy, std::stoi(child.key()), contentJSONData, index + 1, flowData);
				}

			}


		}
		else
		{
			LOG_WARNING("ERROR! JSON file" + jsonFile + " could not be loaded via filesytem.");
		}
	}
}

#pragma endregion

