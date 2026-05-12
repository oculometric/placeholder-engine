#include <entity.h>
#include <glm/vec3.hpp>
#include <input.h>
#include <ui_rendering.h>
#include <logger.h>
#include <unordered_map>
#include "eventmanager.h"
#include "../../lib/json/json.hpp"
#include <variant>

namespace PEngine
{
#define VEC3_ZERO glm::vec3(0,0,0)
#define VEC2_ZERO glm::vec2(0,0)
#define DEFAULT_TEXTURE "res://textures/MissingTexture.png"

	class Scene;

	
	//Shorthands for common colours
	enum Colour
	{
		WHITE,
		BLACK,
		RED,
		BLUE,
		GREEN,
		ORANGE,
		YELLOW,
		PURPLE,
		PINK,
		GREY
	};

	
	//Types of vertical alignment
	enum class BoxAlignmentVertical
	{
		ALIGN_TOP,
		ALIGN_MIDDLE,
		ALIGN_BOTTOM,
		ALIGN_DEFAULT_VERT
	};

	//Types of horizontal alignment
	enum class BoxAlignmentHorizontal
	{
		ALIGN_LEFT,
		ALIGN_CENTER,
		ALIGN_RIGHT,
		ALIGN_DEFAULT_HORIZ
	};

	//Types of states UI elements can be in (to signal transitions)
	enum ColourState
	{
		DEFAULT,
		ACTIVE,
		HOVERED,
		DEACTIVATED
	};

	//Default button event types
	enum class ButtonEventTypes
	{
		CLICKED
	};

	//Types of position offsets
	enum PositionTypes
	{
		PIXEL,
		PERCENTAGE
	};

	//Types of alignment
	enum AlignmentTypes
	{
		HORIZONTAL_ALIGNMENT,
		VERTICAL_ALIGNMENT
	};

	//foward declaring a dispatcher
	template class Dispatcher<ButtonEventTypes>;

	/**
	 * Custom Defined Class which defines a new type of event buttons can use 
	 *
	 * @author Kal Ansah
	 */
	class ButtonEvent : public Event<ButtonEventTypes>
	{
	public:

		/**
		 * @brief Constructs a new type of button event. Empty constructors will default to turning the event into a "ButtonEventTypes" event
		 */
		ButtonEvent() : Event<ButtonEventTypes>(ButtonEventTypes::CLICKED, "") {};
		
		/**
		 * @brief Constructs a new type of button event.
		 * @param type The event's type (defined by the enum of subtypes it can use)
		 * @param text A string value bundled with the event that can be passed as a message 
		 */
		template<typename T>
		ButtonEvent(T type = ButtonEventTypes::CLICKED, const std::string& text = "") : Event<ButtonEventTypes>(type, text) {};
		virtual ~ButtonEvent() = default;
	};

	/**
	* @brief Converts co-ordinates from a cartersian system to a translated screen co-ordinate system position
	* @param cartesian The cartesian co-ordinate to be converted
	* @return The converted screen co-ordinate
	*/
	glm::ivec2 ConvertScreenToCart(const glm::ivec2 screenCoOrds);

	/**
	* @brief Finds a given canvas in a scene and disables it and all of it's children
	* @param The name of the canvas's entity to find
	*/
	void DisableCanvasInScene(const std::string& canvasEntityName);

	/**
	* @brief Finds a given canvas in a scene and enables it and all of it's children
	* @param The name of the canvas's entity to find
	*/
	void EnableCanvasInScene(const std::string& canvasEntityName);

	
	/**
	 * Class which handles managing a rect transform component (2D screen co-ordinate alternative to the 3D transform component)
	 *
	 * @author Kal Ansah
	 */
	class BoxTransformComponent : public Component
	{
	public:

		//getters
		glm::fvec2 GetDimensions() { return m_dimensions; }
		glm::fvec2 GetDimensionScale() { return m_dimensionScale; }
		glm::fvec2 GetPosition() { return m_position; }
		glm::fvec2 GetPositionPix() { return m_positionPixel; }
		glm::fvec2 GetPositionPerc() { return m_positionPercent; }
		glm::fvec2 GetContentSize() { return m_contentSize; }
		PositionTypes GetPositionType() { return m_positionType; }
		BoxAlignmentVertical GetVerticalAligment() { return std::get<1>(m_anchor); }
		BoxAlignmentHorizontal GetHoriztonalAligment() { return std::get<0>(m_anchor); }
		glm::vec2 GetScale() { return m_transform->GetWorldScale(); }

		
		void SetContentSize(const glm::fvec2 size) { m_contentSize = size; }
		void OffsetPosition(const glm::fvec2 position) { m_position += position; }

		/**
		* @brief Sets the new dimensions of the box
		* @param dimensions New box dimensions
		*/
		void SetDimensions(const glm::ivec2 dimensions);

		/**
		* @brief Sets the new position offset
		* @param position New position offset
		*/
		void SetPosition(const glm::fvec2 position);

		/**
		* @brief Sets the box's absolute position. THE POSITIONING SYSTEM WAS NOT DESIGNED TO SUPPORT ABSOLUTE POSITIONING. SHOULD ONLY BE USED AS A LAST RESORT. 
		* Use may result in undefined behaviours.
		* @param position New position
		*/
		void SetAbsolutePosition(const glm::fvec2 position);

		/**
		* @brief Sets the new position type
		* @param type New position type
		*/
		void SetPositionType(const PositionTypes type);

		/**
		* @brief Recalculates the box's cartesian co-ordinates
		*/
		void UpdatePosition();

		/**
		* @brief Sets the box's new anchor locations (used to calculate positions via offsets)
		* @param horizontalAlignment New horizontal alignment
		* @param verticalAlignment New vertical alignment
		*/
		void SetAnchor(BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ,
			BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_DEFAULT_VERT);

		/**
		* @brief Sets the box's new horiztonal anchor location (used to calculate positions via offsets)
		* @param horizontalAlignment New horizontal alignment
		*/
		void SetAnchorHorz(BoxAlignmentHorizontal horizontalAlignment);
		
		/**
		* @brief Sets the box's new vertical anchor locations (used to calculate positions via offsets)
		* @param verticalAlignment New vertical alignment
		*/
		void SetAnchorVert(BoxAlignmentVertical verticalAlignment);

		/**
		* @brief Sets the box's scale (this is calculated with respect to it's entity's current scale)
		* @param scale New box scale
		*/
		void SetScale(const glm::vec2 scale);
		
		/**
		* @brief Snaps the box to the default screen anchors
		*/
		void SnapToAnchor();

		/**
		* @brief Snaps the box to the default horizontal screen anchors
		*/
		void SnapToAnchorHorz();

		/**
		* @brief Snaps the box to the default vertical screen anchors
		*/
		void SnapToAnchorVert();

		/**
		* @brief Nullifies pixel and position offsets (essentially snaps a box to it's parent anchor)
		*/
		void ResetPositions();

		/**
		* @brief Init function for box components
		*/
		void Start() override;

		~BoxTransformComponent() override;
	private:

		glm::fvec2 m_dimensions = VEC2_ZERO; //box width/height

		glm::fvec2 m_position = { 0, 0 }; //absolute position
		glm::fvec2 m_positionPixel = { 0, 0 }; //anchor offset in pixel terms
		glm::fvec2 m_positionPercent = { 0, 0 }; //anchor offset in percentage terms

		//alignment settings
		std::tuple<BoxAlignmentHorizontal, BoxAlignmentVertical> m_anchor = 
		{ BoxAlignmentHorizontal::ALIGN_CENTER, BoxAlignmentVertical::ALIGN_MIDDLE };

		PositionTypes m_positionType = PIXEL; //type of position offset applied

		glm::fvec2 m_dimensionScale = VEC2_ZERO; //holds the proportion of box dimensions to screen dimensions
		glm::fvec2 m_contentSize = VEC2_ZERO; //holds the size of the content stored in the box
		Transform* m_transform = nullptr; //holds a reference to the entity's current transform
		
	};

	/**
	 * Class which handles managing a canvas (2D rect used to encapulate UI elements and provided a cartesian co-ordinate driven plane)
	 *
	 * @author Kal Ansah
	 */
	class CanvasComponent : public Component
	{
	public:

		/**
		* @brief Init function for box components
		*/
		void Start() override;
		~CanvasComponent() override = default;

		/**
		* @brief Toggles the visibility of all the UI elements attached to the canvas
		* @param visible states if elements should be enabled
		*/
		void SetUIVisibility(const bool visible);
		 
		/**
		* @brief Recursively runs through every element in the canvas and runs it's update function
		* @param parent the parent who's hierachy branch is currently being navigated
		*/
		void UpdateChildUI(Hierarchy* parent);

	private:

		glm::ivec2 m_size = VEC2_ZERO; //canvas dimensions
		bool m_visible = true; //states if canvas and it's element's are visible
		
		/**
		* @brief Offsets all ui elements to match the new dimensions of the rescaled canvas
		* @param event the server event used to trigger this callback
		*/
		void RepositionUI(const Event<RenderServerEvents>& event);

		/**
		* @brief Recalculates the offset position values to ensure the elements are offset the same amount in a resized canvas
		* @param childBox the box of the element who's position needs to be recalculated
		*/
		void CalculateRelativePosition(BoxTransformComponent* childBox);

		/**
		* @brief Recursively toggles the visibility of all components of all children of the given parent
		* @param child the parent (recursive) child to navigate
		*/
		void SetChildVisibility(std::weak_ptr<Entity> child, const bool visible);
	};


	/**
	 * Default class for UI Elements (SHOULD NOT BE INSTANTIATED FROM AS IT'S A PARENT MANAGER)
	 *
	 * @author Kal Ansah
	 */
	class UIElement : public Component
	{
	public:

		glm::vec3 GetColourRGB(Colour colour);
		glm::vec3 GetColourHSV(Colour colour);
		glm::vec3 GetColourHSV(glm::vec3 colour);
		glm::fvec2 GetPosition() { return m_boxComponent->GetPosition(); }

		/**
		* @brief Runs a nullcheck and returns a valid pointer to the UI Element's box component
		* @return the element's box component. If the box component was invalid, a new one will be made and it's pointer set to be 
		* the current box component (with default paramters)
		*/
		std::shared_ptr<BoxTransformComponent> GetBoxComponent();


		virtual void SetColourState(ColourState state) { m_colourState = state; }

		/**
		* @brief Updates the element's pixel co-ordinates and set's it's new world position
		* @param the new co-ordinates
		*/
		void SetPosition(const glm::ivec2 position);
		
		/**
		* @brief Init function for box components
		*/
		void Start() override;

		/**
		* @brief Child-specific Init function
		*/
		virtual void UIStart() {};

		/**
		* @brief Wrapper function to call a child element's update function via the default parent UI class
		*/
		void UpdateUI() { ChildUpdateUI(); };

		/**
		* @brief Child-specific Update function
		*/
		virtual void ChildUpdateUI() {};

		/**
		* @brief Calculates the offset position for an aligned element
		* @param elementPosition UI element's current position
		* @param elementDimensions UI element's current size/dimensions
		* @return New aligned position
		*/
		glm::fvec2 CalculateAlignedPosition(glm::fvec2 elementPosition, const glm::fvec2 elementDimensions);
	
		/**
		* @brief Changes the colour of the ui element to the colour dictated by it's current colour state
		*/
		virtual void ApplyStateColour() {};

		/**
		* @brief Changes the colour assigned to the specified state
		* @param state the state to change the colour of
		* @param colour the new colour (signified by colour enum) to be set by the given state
		*/
		void ChangeStateColour(ColourState state, Colour colour);

		/**
		* @brief Changes the colour assigned to the specified state
		* @param state the state to change the colour of
		* @param colour the new colour (in RGB) to be set by the given state
		*/
		void ChangeStateColour(ColourState state, glm::vec3 colour);

		~UIElement() override;
	protected:

		/**
		* @brief Converts a state enum and colour enum into a colour pair
		* @param state the state represented by the colour
		* @param colour the colour (specified in the enum) to be set by the given state
		* @return a colour state containing the given state and colour (in RGB form)
		*/
		std::pair<ColourState, glm::vec3> ColourPair(ColourState state, Colour colour) { return std::pair<ColourState, glm::vec3>(state, GetColourRGB(colour)); }

		/**
		* @brief Converts a state enum and colour enum into a colour pair
		* @param state the state represented by the colour
		* @param colour the colour (in RGB) to be set by the given state
		* @return a colour state containing the given state and colour
		*/
		std::pair<ColourState, glm::vec3> ColourPair(ColourState state, glm::vec3 colour) { return std::pair<ColourState, glm::vec3>(state, colour); }

		BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_MIDDLE; //element's current vertical alignment
		BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_CENTER; //element's current horizontla alignment

		std::shared_ptr<UniformBuffer> m_objectUniforms = nullptr; // Object-specific uniforms - e.g. the model-to-world matrix

		std::shared_ptr<BoxTransformComponent> m_boxComponent = nullptr; //a reference to the element's box component
	
		/**
		* @brief Changes the colour represented by the given state and applies the change
		* @param state the state represented by the colour
		* @param colour the colour (in RGB) to be set by the given state
		* @return a colour state containing the given state and colour
		*/
		virtual void UpdateStateColour(ColourState state, Colour colour) {};

		/**
		* @brief Changes the colour represented by the given state and applies the change
		* @param state the state represented by the colour
		* @param colour the colour (in RGB) to be set by the given state
		* @return a colour state containing the given state and colour
		*/
		virtual void UpdateStateColour(ColourState state, glm::vec3) {};

		std::map<ColourState, glm::vec3> m_colourStates = {}; //holds all possible states and the colours they represent
		ColourState m_colourState = DEFAULT; //holds the current state
		ColourState m_oldColourState = DEFAULT; //holds the previous colour state		
	};

	/**
	 * Class for adding outlines to UI elements (DEPCRIATED/UNFINSIHED. DO NOT INTALISE FROM)
	 *
	 * @author Kal Ansah
	 */
	class OutlineComponent : public UIElement
	{
	public:
		void Start() override;
		void SetTexture(const std::shared_ptr<Texture> textureToOutline);
		void SetTexture(const std::string filepath);
		void SetThickness(const int thickness);
		void SetColour(const Colour COLOUR);

		~OutlineComponent() override = default;
	private:

		int m_thickness = 0;

		std::shared_ptr<Texture> m_texture = nullptr;

		std::shared_ptr<NineSliceGenerator> m_nsGenerator = nullptr;
		std::shared_ptr<ImageGenerator> m_imgGenerator = nullptr;

		glm::vec3 m_colour = VEC3_ZERO;
	};

	/**
	 * Class for customising and managing text rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class TextComponent : public UIElement
	{
	public:

		int GetLineSpacing() { return m_lineSpacing; }
		std::string GetText() { return m_text; }
		bool IsTextWrapped();
		bool IsBold() { return m_bold; }
		bool IsItalic() { return m_italic; }
		glm::ivec3 GetColour() { return m_colour; }
		glm::ivec2 GetCharacterSpacing() { return m_generator->m_characterSpacing; }
		int GetTextSize() { return m_textSize; }


		/**
		* @brief Sets the text alignment type and sets the box alignment to be the same thing
		* @param alignment new horizontal alignment
		*/
		void SetTextAlignmentType(TextGenerator::TextAlign alignment = TextGenerator::ALIGN_LEFT);

		/**
		* @brief Renders the given text to the screen using the paramters and positions specified in the element and it's generator
		* @param text The text to render
		*/
		void SetText(const std::string& text);

		/**
		* @brief Sets the visual appearance of the text rendered via the element
		* @param italic Should text be italic
		* @param bold Should text be bold
		* @param colour Current colour of text (will get overriden if ApplyColourState() is called)
		* @param characterSpacing States the level of kerning and line spacing applied to text blocks 
		*/
		void SetAppearance(const bool italic, const bool bold, const Colour colour, const glm::ivec2 characterSpacing);

		/**
		* @brief Sets the visual appearance of the text rendered via the element
		* @param italic Should text be italic
		* @param bold Should text be bold
		* @param colour Current colour of text (will get overriden if ApplyColourState() is called)
		* @param characterSpacing States the level of kerning and line spacing applied to text blocks
		*/
		void SetAppearance(const bool italic, const bool bold, const glm::ivec3 colour, const glm::ivec2 characterSpacing);

		/**
		* @brief Sets the font used to render text
		* @param font New font to use
		*/
		void SetFont(const std::shared_ptr<Font> font);

		/**
		* @brief Sets the status of text wrapping
		* @param wrapText States if text should wrap at parent box edges
		*/
		void SetTextWrap(const bool wrapText);

		/**
		* @brief Sets size of the rendered text (with respect to the entity's current scale)
		* @param textSize new text size
		*/
		void SetTextSize(const int textSize = 1);
		
		/**
		 * @brief Triggers a render command to draw text. Should only be called during as part of a
		 * `RenderServer::RecordRenderCommands` call stack.
		 *
		 * @param commandBuffer A GPU command buffer object handle for draw commands that will be emitted.
		 * @param frameIndex Index of the frame being drawn; used for certain in-flight GPU resources such as descriptor sets.
		 */
		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

		/**
		* @brief Initalises text component
		*/
		void UIStart() override;

		/**
		* @brief Changes the colour of the ui element to the colour dictated by it's current colour state
		*/
		void ApplyStateColour() override;

		/**
		* @brief Child-specific Update function that can be called from the parent UI Element class
		*/
		void ChildUpdateUI() override { SetText(m_text); }

		~TextComponent() override;

	private:

		std::shared_ptr<TextGenerator> m_generator = nullptr; //reference to the text generator used to render text
		std::shared_ptr<Font> m_font = nullptr; //reference the font used to render the text

		std::string m_text = ""; //the text being rendered
		TextGenerator::TextAlign m_textAlignmentType = TextGenerator::ALIGN_LEFT; //type of horizontal alignment
		std::vector<std::string> m_textLines = {}; //holds the individual text lines to maintain text wrapping format.

		glm::vec3 m_colour = { 255, 255, 255 }; //current text colour
		bool m_bold = false; //states if text should render in bold
		bool m_italic = false; //states if text should render italicised
		bool m_wrapText = true; //states if text should wrap at the edge of the parent's box

		int m_lineSpacing = 0; //the gap between lines in a paragraph
		int m_kerning = 0; //the gap between letters in a sentence/word
		int m_textSize = 1; //current size of text rendered
		float m_longestLineLength = 0; //holds the width of the longest line calculated in the wrap
		
		/**
		 * @brief Entry function to begin word wrap proccess. Converts m_text into a vector of words to pass into CalculateWrapCost()
		 */
		void CalculateWordWrap();

		/**
		 * @brief Splits a paragraph into a vector of single text lines. Delimeter is "\n"
		 */
		void CreateTextLines(std::vector<std::string>& outputVector);

		/**
		 * @brief Splits the current stored text into text wrap lines. Should only be called as part of CalculateWordWrap()
		 * @param boxWidth Width limit for line length
		 * @param splitWordArray An array of individual words in the text component (created by CreateTextLines()).
		 */
		void CalculateWrapCost(const float boxWidth, const std::vector<std::string>& splitWordArray);
		
		/**
		 * @brief Initalises text generator (renderer)
		 */
		void SetupGenerator();
	};

	/**
	 * Class for customising and managing images rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class ImageComponent : public UIElement
	{

	public:

		glm::ivec2 GetSize() const { return m_size; }

		/**
		* @brief Sets a new texture to render on the image
		* @param texturePath The file path to the desired texture
		*/
		virtual void SetTexture(std::string texturePath);

		/**
		* @brief Sets a new texture to render on the image
		* @param texture A reference to the desired initalised texture
		*/
		virtual void SetTexture(std::shared_ptr<Texture> texture);

		
		/**
		* @brief Sets the size of the image
		* @param size New Image Size
		*/
		virtual void SetSize(const glm::fvec2 size);

		/**
		* @brief Initalises component
		*/
		void UIStart() override;

		/**
		* @brief Renders the an image to the screen using the textures, positions and paremeters specified in the element and it's generator
		*/
		virtual void SetImage();

		/**
		 * @brief Triggers a render command to draw text. Should only be called during as part of a
		 * `RenderServer::RecordRenderCommands` call stack.
		 *
		 * @param commandBuffer A GPU command buffer object handle for draw commands that will be emitted.
		 * @param frameIndex Index of the frame being drawn; used for certain in-flight GPU resources such as descriptor sets.
		 */
		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

		/**
		* @brief Child-specific Update function that can be called from the parent UI Element class
		*/
		void ChildUpdateUI() override { SetImage(); }

		~ImageComponent() override;

		/**
		* @brief Changes the colour represented by the given state and applies the change
		* @param state the state represented by the colour
		* @param colour the colour (specified by the colour enum) to be set by the given state
		* @return a colour state containing the given state and colour
		*/
		void UpdateStateColour(ColourState state, Colour colour) override;

		/**
		* @brief Changes the colour represented by the given state and applies the change
		* @param state the state represented by the colour
		* @param colour the colour (in RGB) to be set by the given state
		* @return a colour state containing the given state and colour
		*/
		void UpdateStateColour(ColourState state, glm::vec3) override;

		/**
		* @brief Changes the colour of the ui element to the colour dictated by it's current colour state
		*/
		void ApplyStateColour() override;

		/**
		* @brief Direct call to run the generator (NOT RECCOMMENDED TO BE CALL AS ELEMENT PARAMETERS ARE NOT GUARENTEED TO BE SET)
		*/
		virtual void RunGenerator(){ m_generator->UpateMesh(GetPosition(), m_size); }

	protected:

		std::shared_ptr<Texture> m_texture = nullptr; //reference 
		glm::ivec2 m_size = { 100, 100 }; //size of image 

	private:
	
		std::shared_ptr<ImageGenerator> m_generator = nullptr; //reference to image generator
	};

	/**
	 * Class for customising and managing icons rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class IconComponent : public ImageComponent
	{
	public:
		~IconComponent() override;

		/**
		* @brief Initalises component
		*/
		void UIStart() override;

		/**
		* @brief An override that renders an icon to the screen using the textures, positions and paremeters specified in the element and it's generator
		*/
		void SetImage() override;

		/**
		* @brief Direct call to run the generator (NOT RECCOMMENDED TO BE CALL AS ELEMENT PARAMETERS ARE NOT GUARENTEED TO BE SET)
		*/
		void RunGenerator() override { m_generator->AddIcon(GetPosition(), m_iconID, m_colourStates[m_colourState]); }

		/**
		* @brief Sets a new atlas to render icons from
		* @param texturePath The file path to the desired atlas texture
		*/
		void SetTexture(std::string texturePath) override;

		/**
		* @brief Sets a new atlas to render icons from
		* @param texture A reference to the desired initalised atlas texture
		*/
		void SetTexture(std::shared_ptr<Texture> texture) override;

		/**
		* @brief Sets a new texture to render on the image
		* @param texture The file path to the desired initalised atlas texture
		* @param itemLayoutCount A vec2 of the number of rows and columns in the atlas
		*/
		void SetTexture(const std::string filePath, const glm::ivec2 itemLayoutCount);

		/**
		* @brief Sets the ID of the icon to render (navigates icon IDs from top left -> bottom right)
		* @param id The icon ID
		*/
		void SetIconID(const int id) { m_iconID = id; }

		/**
		 * @brief Triggers a render command to draw text. Should only be called during as part of a
		 * `RenderServer::RecordRenderCommands` call stack.
		 *
		 * @param commandBuffer A GPU command buffer object handle for draw commands that will be emitted.
		 * @param frameIndex Index of the frame being drawn; used for certain in-flight GPU resources such as descriptor sets.
		 */
		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

		/**
		* @brief Sets the size of the icon. Icons a capped at a 1:1 ratio so the set size will be {width, width}
		* @param size New Icon Size
		*/
		void SetSize(const glm::fvec2 size) override;

		/**
		* @brief Sets the size of the icon. Icons a capped at a 1:1 ratio so the set size will be {size, size}
		* @param size New Icon Size
		*/
		void SetSize(const float size);

		/**
		* @brief Sets ability for icon size to be altered
		* @param size States if size should be locked
		*/
		void SetSizeLock(const bool sizeIsLocked) { m_lockSize = sizeIsLocked; }
		bool IsSizeLocked() const { return m_lockSize; }

	private:
		std::shared_ptr<IconAtlasGenerator> m_generator = nullptr; //reference to icon generator
		int m_iconID = 0; //icon's ID in the atlas
		bool m_lockSize = true; //states if the icon's size can be changed
	};

	/**
	 * Class for customising and managing buttons rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class ButtonComponent : public UIElement
	{

	public:

		/**
		* @brief Function that triggers if the button was "clicked"
		*/
		virtual void OnClick() {};

		~ButtonComponent() override;


		std::shared_ptr<ImageComponent> GetTargetImage() { return m_targetImage; }
		std::weak_ptr<TextComponent> GetLabelRefernce() const { return m_label; }

		/**
		* @brief Sets the reference to point to a new target image
		* @param targetImage The new target image
		*/
		void SetTargetImage(std::shared_ptr<ImageComponent> image);
		void SetLabelReference(std::shared_ptr<TextComponent> label) { m_label = label; }

		/**
		* @brief Calls reset() on the button's shared pointer reference to it's image component
		*/
		void ResetTargetImage() {m_targetImage.reset(); }

		/**
		* @brief Calls reset() on the button's shared pointer reference to it's label component
		*/
		virtual void ResetLabelRefernece() { m_label.reset(); }

		/**
		* @brief Alters the button's interactivity state and change it's colour state to match
		* @param interactable Bool stating if the object is interactable
		*/
		void SetIsInteractable(const bool interactable);

		/**
		* @brief Changes the current colour state
		* @param state The new state
		*/
		void SetColourState(const ColourState state) override;
		
		/**
		* @brief Child-specific Update function that can be called from the parent UI Element class
		*/
		void ChildUpdateUI() override { m_targetImage->ChildUpdateUI(); }

		/**
		* @brief Changes the colour of the ui element to the colour dictated by it's current colour state
		*/
		void ApplyStateColour() override;

		/**
		* @brief Get a reference to the dispatcher to manage button events
		* @return A reference to the button event dispatcher
		*/
		std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> GetDispatcher() { return m_dispatcher;}; 

	protected:

		std::shared_ptr<ImageComponent> m_targetImage = nullptr;  //reference to the image component used to reference button visuals
		std::shared_ptr<ButtonEvent> m_OnClickEvent = nullptr; //specific event to be invoked.

		//Dispatcher to allow button events to be triggered, raised and subscribed to.
		std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> m_dispatcher = nullptr;

		bool m_isClicked = false; //states if the button has been clicked
		bool m_isInteractable = true; //states if the button can be interacted with (hovered and/or clicked)
		bool m_isHoveredOver = false; //states if the button has been hovered over

	private:
		
		/**
		* @brief Runs an update function constantly checking for an interaction with the button
		* @param deltatime The time since the last frame
		*/
		void Update(float deltatime) override;

		/**
		* @brief Initalises component
		*/
		void UIStart() override;


		std::shared_ptr<TextComponent> m_label = nullptr; //reference to the button's text label
		
	};

	/**
	 * Class for customising and managing buttons rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class CheckboxComponent : public ButtonComponent
	{

	public:
		
		~CheckboxComponent() override;

		void SetLabelReference(std::shared_ptr<IconComponent> label) { m_label = label; }
		bool IsOn() const { return m_isOn; }
		std::weak_ptr<IconComponent> GetLabelRefernce() const { return m_label; }

		/**
		* @brief Calls reset() on the button's shared pointer reference to it's image component
		*/
		void ResetLabelRefernece() override { m_label.reset(); }
		
		/**
		* @brief Sets the current "On/Off" state and toggles the label icon accordingly
		*/
		void SetState(const bool state);

	private:
		
		bool m_isOn = true; //states if the toggle state is set to ON

		/**
		* @brief The function is called when the button is clicked. Can be overriden for custom functionality
		*/
		virtual void OnClick() override;

		/**
		* @brief Initalises component
		*/
		void UIStart() override;

		std::shared_ptr<IconComponent> m_label = nullptr; //reference to icon label
	};

	//Template for populating parameters on deserialised images
	struct ImageTemplate
	{
		glm::fvec2 size = { 100.0f, 100.0f }; //image scale (width, height)
		BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
		BoxAlignmentHorizontal horzAlign = BoxAlignmentHorizontal::ALIGN_CENTER; //horizontal alignment
		glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	};


	//Template for populating parameters on deserialised text
	struct TextTemplate
	{
		BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
		TextGenerator::TextAlign textAlign = TextGenerator::ALIGN_CENTER; //horizontal alignment
		glm::fvec2 boxDimension = RenderServer::GetWindowSize(); //bounds of box used to calculate text-wrapping
		glm::ivec3 color = { 1, 1, 1 }; //the colour the text should be set to
		glm::fvec2 spacing = { 20, 20 }; //states how much kerning and line spacing should be applied to a body of text
		int fontSize = 100; //font size is just rescaling the text entity. so 100 is default size 
		bool wrapText = true; //states if text should be wrapped
		bool bold = false; //states if text should be bold
		bool italic = false; //states if text should be italicised
		glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	};


	//Template for populating parameters on deserialised icon
	struct IconTemplate
	{
		float scale = 10.0f; //icons keep their aspect ratio so a scale is applied to dictate their size
		BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
		BoxAlignmentHorizontal horzAlign = BoxAlignmentHorizontal::ALIGN_CENTER; //horizontal alignment
		glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	};

	//Contains parameters to auto layout deserialised elements
	struct FlowData
	{
		FlowData() = default;

		glm::fvec2 offset = VEC2_ZERO; //pixel position to offset data
		glm::fvec2 startOffset = VEC2_ZERO; //amount to offset the start position of a in-flow element
		glm::fvec2 flowPosition = VEC2_ZERO; //the final offset position of the in-flow
		
		int childLevel = INT_MAX; //current level of child to apply the offset to
	};

	/**
	 * Class for customising and managing buttons rendered to screens
	 *
	 * @author Kal Ansah
	 */
	class UILoader
	{
	public:
		using Json = nlohmann::json; 
		DELETE_COPY_AND_MOVE(UILoader);

		/**
		* @brief Initalise component
		* @return States if initalisation was successful
		*/
		static bool Init();

		/**
		* @brief Deserialise UI styles and  UI elements as children of a new canvas
		* @param scene The scene to add the canvas (and thus the subsequent UI elements) to
		* @param styleJSONs A list of JSON files with the styles used to populate element templates
		* @param contentJSONs A list of JSON files with data used to position and specify UI elements to load
		*/
		static void LoadUI(std::shared_ptr<Scene> scene, const std::vector<std::string>& styleJSONs, const std::vector<std::string>& contentJSONs);

		/**
		* @brief Destructor
		*/
		static void Destroy();

	private:
		UILoader() = default;

		/**
		* @brief Returns a reference to the current singleton instance
		* @return The current singleton instance
		*/
		static UILoader* GetInstance();

		/**
		* @brief Returns a BoxAlignmentVertical enum watching the string equivalent given
		* @param text The alignment enum equivalent to return
		* @return The converted BoxAlignmentVertical enum
		*/
		static BoxAlignmentVertical StringToVertAlign(const std::string text);

		/**
		* @brief Returns a BoxAlignmentHorizontal enum watching the string equivalent given
		* @param text The alignment enum equivalent to return
		* @return The converted BoxAlignmentHorizontal enum
		*/
		static BoxAlignmentHorizontal StringToHorzAlign(const std::string text = "");

		/**
		* @brief Returns a TextAlign enum watching the string equivalent given
		* @param text The alignment enum equivalent to return
		* @return The converted TextAlign enum
		*/
		static PEngine::TextGenerator::TextAlign StringToTextAlign(const std::string text = "");

		/**
		* @brief Instantiates a new Image Component and populates it with the parameters of a given style
		* @param entity The entity to add the instantiated component to
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @param flowOffset Offset data used to position the component in a layout
		* @return A shared ptr to the instantiated image component
		*/
		static std::shared_ptr<PEngine::ImageComponent> LoadImage(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());

		/**
		* @brief Instantiates a new Icon Component and populates it with the parameters of a given style
		* @param entity The entity to add the instantiated component to
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @param flowOffset Offset data used to position the component in a layout
		* @return A shared ptr to the instantiated icon component
		*/
		static std::shared_ptr<PEngine::IconComponent> LoadIcon(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());

		/**
		* @brief Instantiates a new Text Component and populates it with the parameters of a given style
		* @param entity The entity to add the instantiated component to
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @param flowOffset Offset data used to position the component in a layout
		* @return A shared ptr to the instantiated text component
		*/
		static std::shared_ptr<TextComponent> LoadText(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());

		/**
		* @brief Instantiates a new Button Component and populates it with the parameters of a given style
		* @param entity The entity to add the instantiated component to
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @param flowOffset Offset data used to position the component in a layout
		*/
		static void LoadButton(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());

		/**
		* @brief Instantiates a new Checkbox Component and populates it with the parameters of a given style
		* @param entity The entity to add the instantiated component to
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @param flowOffset Offset data used to position the component in a layout
		* @return A shared ptr to the instantiated image component
		*/
		static void LoadCheckbox(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());

		/**
		* @brief Recursively a UI Element by calling the correct Load[x] function
		* @param scene The scene to add the UI element's entity to
		* @param parent The entity's new parent (the previous entity that called the function)
		* @param index The component's index in the parent's child array
		* @param jsonData The data containing the content used to populate the new component
		* @level the current depth of the UI tree
		* @param flowOffset Offset data used to position the component in a layout
		* @return A shared ptr to the instantiated image component
		*/
		static void LoadElement(std::shared_ptr<Scene> scene, Hierarchy* parent, const int index, Json& jsonData, int level,
			FlowData flowOffset);
		std::unordered_map<std::string, std::variant<ImageTemplate, TextTemplate, IconTemplate>> m_uiStyles = {};
	};

	/**
	 * Class for switching UI icons and control layouts depending on the current platform
	 *
	 * @author Kal Ansah
	 */
	class IconTranslator
	{
	public:
	
		enum class ControllerType
		{
			KEYBOARD,
			STEAMDECK,
			VR, 
			XBOX //used as default
		};

		enum class ButtonTypes
		{
			BUTTON_CONFIRM, //main button used to navigate through or confirm menu inputs
			BUTTON_CANCEL, //main button used to navigate back or cancel menu inputs
			BUTTON_EXIT, //main button used to exit menus
			BUTTON_LEFT, //main button used to shift left through menus or options
			BUTTON_RIGHT, //main button used to shift right through menus or options
			BUTTON_UP, //main button used to shift up through menus or options
			BUTTON_DOWN, //main button used to shift down through menus or options
			BUTTON_NORTH, //up face button
			BUTTON_SOUTH, //down face button
			BUTTON_EAST, //right face button
			BUTTON_WEST, //left face button
			MAX_TYPE
		};

		struct ControllerInputData
		{
			ControllerInputData() = default;
			std::string atlas = "res://textures/MissingTexture.png"; //stores the atlas holding the platform's icons
			glm::ivec2 atlasDimensions = {1, 1};

			//holds the icon's assigned to standard navigation functions (e.g. "confirm" and "exit")
			std::unordered_map<ButtonTypes, std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton>> iconAssignments = {};

			//holds the icon atlas id's for the the equivalent button label
			std::unordered_map<std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton>, int> iconIds = {}; 

		};

		DELETE_COPY_AND_MOVE(IconTranslator);
		
		/**
		* @brief Sets the current controller the translator should attempt to run for
		* @param type The type of controller being used
		*/
		static void SetControllerType(const ControllerType type);

		/** 
		* @brief returns the input label (button input) assigned to the given button type
		* @param type The type of button input to return
		* @return The button label assigned to the given type
		*/
		static std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton> GetLabelFromButtonType(const ButtonTypes type)
			{ return GetInstance()->m_currentController.iconAssignments[type]; }

		
		static int GetIDFromButtonLabel(const std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton> label)
			{ return GetInstance()->m_currentController.iconIds[label]; }

		static std::string GetAtlas() { return GetInstance()->m_currentController.atlas; }
		static glm::ivec2 GetAtlasDimensions() { return GetInstance()->m_currentController.atlasDimensions; }

		/**
		* @brief Adds the given data to the list of supported controllers
		* @param type The type of controller being supported by the given data
		* @param data Atlas texture, dimensions and button information for the given controller type
		*/
		static void AddControllerData(const ControllerType type, const ControllerInputData& data);

		/**
		* @brief Returns a button type based on the given string
		* @param string The string to convert into a button type
		* @return The converted button type
		*/
		static ButtonTypes ConvertStringToButtonType(const std::string& string);

		/**
		* @brief Initalises Singleton
		* @returns Whether initialision succeeded
		*/
		static bool Init();

		/**
		* @brief Destroys Singleton
		*/
		static void Destroy();


	private:

		//holds a map of all controler bindings supported (and their data)
		std::unordered_map<ControllerType, ControllerInputData> m_controllerData = {}; 

		ControllerInputData m_currentController = ControllerInputData();
		
		
		/**
		* @brief Returns the current singleton instance
		* @returns Reference to singleton
		*/
		static IconTranslator* GetInstance();

		IconTranslator() = default;
		~IconTranslator() = default;

		ControllerType m_controllerType = ControllerType::KEYBOARD; //states the type of the current connected controlller (or keyboard)
	};
}
