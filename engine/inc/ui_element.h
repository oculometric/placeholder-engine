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

	enum class BoxAlignmentVertical
	{
		ALIGN_TOP,
		ALIGN_MIDDLE,
		ALIGN_BOTTOM,
		ALIGN_DEFAULT_VERT
	};
	enum class BoxAlignmentHorizontal
	{
		ALIGN_LEFT,
		ALIGN_CENTER,
		ALIGN_RIGHT,
		ALIGN_DEFAULT_HORIZ
	};

	enum ColourState
	{
		DEFAULT,
		ACTIVE,
		HOVERED,
		DEACTIVE
	};

	enum class ButtonEventTypes
	{
		CLICKED,
		OTHER_CLICKED
	};

	enum PositionTypes
	{
		PIXEL,
		PERCENTAGE
	};

	enum AlignmentTypes
	{
		HORIZONTAL_ALIGNMENT,
		VERTICAL_ALIGNMENT
	};

	template class Dispatcher<ButtonEventTypes>;

	//Button Event 
	class ButtonEvent : public Event<ButtonEventTypes>
	{
	public:

		ButtonEvent() : Event<ButtonEventTypes>(ButtonEventTypes::CLICKED, "") {};

		template<typename T>
		ButtonEvent(T type = ButtonEventTypes::CLICKED, const std::string& name = "") : Event<ButtonEventTypes>(type, name) {};
		virtual ~ButtonEvent() = default;
	};

	glm::ivec2 ConvertCartToScreen(const glm::ivec2 cartesian);
	void DisableCanvasInScene(const std::string& canvasEntityName);
	void EnableCanvasInScene(const std::string& canvasEntityName);

	

	class BoxTransformComponent : public Component
	{
	public:

		glm::fvec2 GetDimensions() { return m_dimensions; }
		void SetDimensions(const glm::ivec2 dimensions);
		glm::fvec2 GetDimensionScale() { return m_dimensionScale; }
		glm::fvec2 GetPosition() { return m_position; }
		glm::fvec2 GetPositionPix() { return m_position_pixel; }
		glm::fvec2 GetPositionPerc() { return m_position_percent; }

		void SetPosition(const glm::fvec2 position);
		void SetAbsolutePosition(const glm::fvec2 position);
		void SetContentSize(const glm::fvec2 size) { m_contentSize = size; }
		glm::fvec2 GetContentSize() { return m_contentSize; }

		void OffsetPosition(const glm::fvec2 position) { m_position += position; }

		void SetPositionType(const PositionTypes type);
		void UpdatePosition();

		PositionTypes GetPositionType() { return m_positionType; }

		BoxAlignmentVertical GetVerticalAligment() { return std::get<1>(m_anchor); }
		BoxAlignmentHorizontal GetHoriztonalAligment() { return std::get<0>(m_anchor); }

		void SetAnchor(BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ,
			BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_DEFAULT_VERT);

		void SetAnchorHorz(BoxAlignmentHorizontal horizontalAlignment);
		void SetAnchorVert(BoxAlignmentVertical verticalAlignment);

		void SetScale(const glm::vec2 scale);
		glm::vec2 GetScale() { return m_transform->GetScale(); }

		void SnapToAnchor();
		void SnapToAnchorHorz();
		void SnapToAnchorVert();
		void ResetPositions();
		void Start() override;
		~BoxTransformComponent() override;
	private:

		glm::fvec2 m_dimensions = VEC2_ZERO; //box width/height

		glm::fvec2 m_position = { 0, 0 };
		glm::fvec2 m_position_pixel = { 0, 0 }; //aligned position
		glm::fvec2 m_position_percent = { 0, 0 }; //aligned position
		//glm::ivec2 m_anchor = { 0, 0 }; //anchor position (used to align elements). Defaults to top left
		std::tuple<BoxAlignmentHorizontal, BoxAlignmentVertical> m_anchor = { BoxAlignmentHorizontal::ALIGN_CENTER, 
			BoxAlignmentVertical::ALIGN_MIDDLE };

		//glm::vec2 m_scale = { 1, 1 };

		PositionTypes m_positionType = PIXEL;

		glm::fvec2 m_dimensionScale = VEC2_ZERO; //holds the proportion of box dimensions to screen dimensions

		glm::fvec2 m_contentSize = VEC2_ZERO; //holds the size of the content stored in the box
		
		Transform* m_transform = nullptr;
		
	};

	class CanvasComponent : public Component
	{
	public:

		void Start() override;
		~CanvasComponent() override = default;

		void SetUIVisibility(const bool visible);
		
		/*glm::ivec2 GetSize() { return m_size; }
		void SetSize(const glm::ivec2 size) { m_size = size; }*/
		
		void UpdateChildUI(Hierarchy* parent);

	private:

		glm::ivec2 m_size = VEC2_ZERO;
		bool m_visible = true;
		void RepositionUI(const Event<RenderServerEvents>& event);
		void CalculateRelativePosition(BoxTransformComponent* childBox);
		void SetChildVisibility(std::weak_ptr<Entity> child, const bool visible);
	};

	class UIElement : public Component
	{
	public:


		/**
		* @brief Updates the element's pixel co-ordinates and set's it's new world position
		* @param the new co-ordinates
		*/
		void SetPosition(const glm::ivec2 position);
		//void OffsetPosition(const glm::ivec2 position);

		glm::vec3 GetColourRGB(Colour colour);
		glm::vec3 GetColourHSV(Colour colour);
		glm::vec3 GetColourHSV(glm::vec3 colour);

		
		glm::fvec2 GetPosition() { return m_boxComponent->GetPosition(); }

		//void SetBoxAlignment(BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_MIDDLE,
			//BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_CENTER);

		void Start() override;
		virtual void UIStart() {};

		void UpdateUI() { ChildUpdateUI(); };
		virtual void ChildUpdateUI() {};

		/**
		* @brief Calculates the offset position for an aligned element
		* @param elementPosition UI element's current position
		* @param elementDimensions UI element's current size/dimensions
		* @return New aligned position
		*/
		glm::fvec2 CalculateAlignedPosition(glm::fvec2 elementPosition, const glm::fvec2 elementDimensions);


		

		
		void SetColourState(ColourState state);
		virtual void ApplyStateColour() {};


		void ChangeStateColour(ColourState state, Colour colour);
		void ChangeStateColour(ColourState state, glm::vec3 colour);

		std::shared_ptr<BoxTransformComponent> GetBoxComponent();

		~UIElement() override;
	protected:

		//std::shared_ptr<PEngine::Transform> m_transform = nullptr;
		//std::shared_ptr<PEngine::Entity> m_CanvasParent = nullptr; //holds the reference to the Canvas it's apart of
		//Renderable m_renderable; //holds the UI's render information

		std::pair<ColourState, glm::vec3> ColourPair(ColourState state, Colour colour) { return std::pair<ColourState, glm::vec3>(state, GetColourRGB(colour)); }
		std::pair<ColourState, glm::vec3> ColourPair(ColourState state, glm::vec3 colour) { return std::pair<ColourState, glm::vec3>(state, colour); }


		BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_MIDDLE;
		BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_CENTER;

		std::shared_ptr<UniformBuffer> m_objectUniforms; // Object-specific uniforms - e.g. the model-to-world matrix

		std::shared_ptr<BoxTransformComponent> m_boxComponent = nullptr;

		
		void UIUpdate() {};

		void SetMesh(std::shared_ptr<Mesh> mesh);

		void SetMaterial(std::shared_ptr<Material> material);

		virtual void UpdateStateColour(ColourState state, Colour colour) {};
		virtual void UpdateStateColour(ColourState state, glm::vec3) {};

		std::map<ColourState, glm::vec3> m_colourStates; //holds current state and RGB colour
		ColourState m_colourState = DEFAULT;
		ColourState m_oldColourState = DEFAULT;

	private:

		//void Update() override;
		
	};

	class PanelComponent : public UIElement
	{
	public:

		void Start() override;
		~PanelComponent() override = default;

		/*glm::ivec2 GetSize() { return m_size; }
		void SetSize(const glm::ivec2 size) { m_size = size; }*/

		void SetSize(glm::ivec2 size) { GetBoxComponent()->SetDimensions(size); }
		glm::ivec2 GetSize() { return GetBoxComponent()->GetDimensions(); }
	private:

	};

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

		
		void UpdateOutline();
	};

	class TextComponent : public UIElement
	{
	public:
		//DELETE_COPY_AND_MOVE(TextComponent)


		void SetTextAlignmentType(TextGenerator::TextAlign alignment = TextGenerator::ALIGN_LEFT);

		void SetText(const std::string& text);
		void SetAppearance(const bool italic, const bool bold, const Colour colour, const glm::ivec2 characterSpacing);
		void SetAppearance(const bool italic, const bool bold, const glm::ivec3 colour, const glm::ivec2 characterSpacing);
		void SetFont(const std::shared_ptr<Font> font);
		void SetTextWrap(const bool wrapText);

		void SetLineSpacing(const int spacing);
		int GetLineSpacing();
		std::string GetText() { return m_text; }
		bool IsTextWrapped();
		bool IsBold();
		bool IsItalic();
		glm::ivec3 GetColour();
		glm::ivec2 GetCharacterSpacing();

		void SetTextSize(const int textSize = 1);
		int GetTextSize() { return m_textSize; }


		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;
		void UIStart() override;

		void ApplyStateColour() override;

		void ChildUpdateUI() override { SetText(m_text); }
		~TextComponent() override;

	private:

		std::shared_ptr<TextGenerator> m_generator = nullptr;

		std::string m_text = "";
		TextGenerator::TextAlign m_textAlignmentType = TextGenerator::ALIGN_LEFT;
		

		glm::vec3 m_colour = { 255, 255, 255 };
		bool m_bold = false;
		bool m_italic = false;

		//glm::vec2 m_offset = { 0, 0 }; //text's local position. Changed with the box alignment

		std::shared_ptr<Font> m_font = nullptr;

		int m_lineSpacing = 0;
		int m_kerning = 0;

		
		std::vector<std::string> m_textLines = {}; //holds the individual text lines to maintain text wrapping format.

		bool m_wrapText = false;

		int m_textSize = 1;
		
		/**
		 * @brief Entry function to begin word wrap proccess
		 */
		void CalculateWordWrap();

		void CreateTextLines(std::vector<std::string>& outputVector);

		/**
		 * @brief Splits the current stored text into text wrap lines. Should only be called as part of CalculateWordWrap
		 *
		 * @param boxWidth Width limit for line length
		 * @param splitWordArray An array of individual words in the text component.
		 */
		void CalculateWrapCost(const float boxWidth, const std::vector<std::string>& splitWordArray);
		
		void SetupGenerator();

		float m_longestLineLength = 0;
		
	};

	class ImageComponent : public UIElement
	{

	public:

		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		virtual void SetTexture(std::string texturePath);
		virtual void SetTexture(std::shared_ptr<Texture> texture);

		void UIStart() override;
		virtual void SetImage();
		virtual void SetSize(const glm::fvec2 size);
		glm::ivec2 GetSize() const { return m_size; }
		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

		void ChildUpdateUI() override { SetImage(); }
		~ImageComponent() override;

		void UpdateStateColour(ColourState state, Colour colour) override;
		void UpdateStateColour(ColourState state, glm::vec3) override;

		void ApplyStateColour() override;

		virtual void RunGenerator(){ m_generator->UpateMesh(GetPosition(), m_size); }

	protected:

		std::shared_ptr<Texture> m_texture = nullptr;
		glm::ivec2 m_size = { 100, 100 };

	private:
	
		//bool m_isIcon = false;
		//std::shared_ptr<std::variant<ImageGenerator, IconAtlasGenerator>> m_generator = nullptr;
		std::shared_ptr<ImageGenerator> m_generator = nullptr;
		
		

		//glm::ivec2 m_CoOrdToScreenOffset = { (RenderServer::GetWindowSize().x / 2), (RenderServer::GetWindowSize().y / 2) };

		//std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
		//add text component
		//add 2D box collission component

	};

	class IconComponent : public ImageComponent
	{
	public:
		~IconComponent() override;

		void UIStart() override;
		void SetImage() override;
		void RunGenerator() override { m_generator->AddIcon(GetPosition(), m_iconID, m_colourStates[m_colourState]); }

		void SetTexture(std::string texturePath) override;
		void SetTexture(std::shared_ptr<Texture> texture) override;
		void SetTexture(const std::string filePath, const glm::ivec2 itemLayoutCount);

		void SetIconID(const int id) { m_iconID = id; }
		void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override;

		void SetSize(const glm::fvec2 size) override;
		void SetSize(const float size);

		void SetSizeLock(const bool sizeIsLocked) { m_lockSize = sizeIsLocked; }
		bool IsSizeLocked() const { return m_lockSize; }

	private:
		std::shared_ptr<IconAtlasGenerator> m_generator = nullptr;
		int m_iconID = 0;
		bool m_lockSize = true; //states if the icon's size can be changed
	};

	class ButtonComponent : public UIElement
	{

	public:

		/**
		* @brief Function that triggers if the button was "clicked"
		*/
		virtual void OnClick() {};

		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		//void SetTexture(std::string texturePath);
		~ButtonComponent() override;
		std::shared_ptr<ImageComponent> GetTargetImage() { return m_targetImage; }
		void ResetTargetImage() {m_targetImage.reset(); }
		void SetTargetImage(std::shared_ptr<ImageComponent> image) { m_targetImage = image; }
		void SetLabelReference(std::shared_ptr<TextComponent> label) { m_label = label; }
		std::weak_ptr<TextComponent> GetLabelRefernce() const { return m_label; }

		void ChildUpdateUI() override { m_targetImage->ChildUpdateUI(); }

		//dispatcher to manage button events
		//may change to become a singleton/global manager
		std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> GetDispatcher() { return m_dispatcher;}; 

		//void ReconnectTargetImage() { m_targetImage = this->GetEntity()->GetComponent<ImageComponent>() };


	protected:

		std::shared_ptr<ImageComponent> m_targetImage = nullptr;
		std::shared_ptr<ButtonEvent> m_OnClickEvent = nullptr; //specific event to be invoked. Should probably be a list

		/**
		 * Dispatcher to allow button events to be triggered, raised and subscribed to.
		 */
		std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> m_dispatcher = nullptr;

		bool m_isClicked = false;
		bool m_isInteractable = false;
		bool m_isHoveredOver = false;

	private:
		

		void Update(float deltatime) override;
		void UIStart() override;
		void ChangeTargetImage(std::shared_ptr<ImageComponent> targetImage) { m_targetImage = targetImage; }
		std::shared_ptr<TextComponent> m_label = nullptr;
		
	};

	class CheckboxComponent : public ButtonComponent
	{

	public:
		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		//void SetTexture(std::string texturePath);
		~CheckboxComponent() override;
		void SetLabelReference(std::shared_ptr<IconComponent> label) { m_label = label; }
		std::weak_ptr<IconComponent> GetLabelRefernce() const { return m_label; }
		void ChildUpdateUI() override { m_targetImage->ChildUpdateUI(); }
		bool IsOn() const { return m_isOn; }

	private:
		
		bool m_isOn = false; //states if the toggle state is set to ON

		virtual void OnClick() override;

		void UIStart() override;

		void ChangeTargetImage(std::shared_ptr<ImageComponent> targetImage) { m_targetImage = targetImage; }

		std::shared_ptr<ImageComponent> m_targetImage = nullptr;
		std::shared_ptr<IconComponent> m_label = nullptr;
	};

	struct ImageTemplate
	{
		glm::fvec2 size = { 100.0f, 100.0f }; //image scale (width, height)
		BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
		BoxAlignmentHorizontal horzAlign = BoxAlignmentHorizontal::ALIGN_CENTER; //horizontal alignment
		glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	};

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

	struct IconTemplate
	{
		float scale = 10.0f; //icons keep their aspect ratio so a scale is applied to dictate their size
		BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
		BoxAlignmentHorizontal horzAlign = BoxAlignmentHorizontal::ALIGN_CENTER; //horizontal alignment
		glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	};

	//struct CheckboxTemplate
	//{
	//	int scale = 10.0f; //checkboxs keep a 1:1 aspect ratio so a scale is applied to dictate their size
	//	BoxAlignmentVertical vertAlign = BoxAlignmentVertical::ALIGN_MIDDLE; //vertical alignment
	//	BoxAlignmentHorizontal horzAlign = BoxAlignmentHorizontal::ALIGN_CENTER; //horizontal alignment
	//	glm::fvec2 flowOffset = VEC2_ZERO; //position data used to structure the element in a layout
	//	int atlasID = 0; //the ID of the icon label to load from the given atlas
	//};

	struct FlowData
	{
		FlowData() = default;

		glm::fvec2 offset = VEC2_ZERO; //pixel position to offset data
		glm::fvec2 startOffset = VEC2_ZERO;
		glm::fvec2 flowPosition = VEC2_ZERO;
		int childLevel = INFINITY; //current level of child to apply the offset to
	};

	class UILoader
	{
	public:
		using Json = nlohmann::json;
		DELETE_COPY_AND_MOVE(UILoader);
		static bool Init();

		static void LoadUI(std::shared_ptr<Scene> scene, const std::vector<std::string>& styleJSONs, const std::vector<std::string>& contentJSONs);
		static void Destroy();
	private:
		UILoader() = default;
		static UILoader* GetInstance();

		static BoxAlignmentVertical StringToVertAlign(const std::string text);
		static BoxAlignmentHorizontal StringToHorzAlign(const std::string text = "");
		static PEngine::TextGenerator::TextAlign StringToTextAlign(const std::string text = "");

		static std::shared_ptr<PEngine::ImageComponent> LoadImage(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());
		static std::shared_ptr<PEngine::IconComponent> LoadIcon(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());
		static std::shared_ptr<TextComponent> LoadText(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());
		static void LoadButton(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());
		static void LoadCheckbox(std::shared_ptr<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData());
		static void LoadElement(std::shared_ptr<Scene> scene, Hierarchy* parent, const int index, Json& jsonData, int level,
			FlowData& flowOffset);
		std::unordered_map<std::string, std::variant<ImageTemplate, TextTemplate, IconTemplate>> m_uiStyles = {};
	};
}
