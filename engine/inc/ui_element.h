#include <entity.h>
#include <glm/vec3.hpp>
#include <renderable_components.h>
#include <input.h>
#include <scene.h>
#include <text_rendering.h>
#include <logger.h>

namespace PEngine
{

	class UIElement : public Component
	{
	public:

	#define VEC3_ZERO glm::vec3(0,0,0)
	#define DEFAULT_TEXTURE "res://textures/t_rectangle_64x.png"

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

		/**
		* @brief Updates the element's pixel co-ordinates and set's it's new world position
		* @param the new co-ordinates
		*/
		void SetPixCoords(glm::vec3 position);
		glm::vec3 GetColourRGB(Colour colour);

	protected:

		//std::shared_ptr<PEngine::Transform> m_transform = nullptr;

		glm::vec3 m_position = VEC3_ZERO;

		//std::shared_ptr<PEngine::Entity> m_CanvasParent = nullptr; //holds the reference to the Canvas it's apart of
		Renderable m_renderable; //holds the UI's render information

		std::string m_text = "";

		void UIUpdate();

		virtual void Init() {};

		void SetMesh(std::shared_ptr<Mesh> mesh);

		void SetMaterial(std::shared_ptr<Material> material);

	private:

		//void Update() override;
		
	};

	class BoxAlignment : public UIElement
	{

	};

	/*class TextComponent : public UIElement
	{
	public:

		enum BoxAlignment
		{
			ALIGN_TOP,
			ALIGN_MIDDLE,
			ALIGN_BOTTOM
		};

		

	
	void SetTextAlignmentType(TextGenerator::TextAlign alignment = TextGenerator::TextAlign::ALIGN_LEFT);
	void SetBoxAlignmentType(BoxAlignment alignment = BoxAlignment::ALIGN_MIDDLE);

	void SetText(std::string text = "");
	void SetSpacing(glm::ivec2 spacing);

	void SetBold(bool boldApperance);
	void SetItalics(bool italicApperance);
	void SetColour(Colour colour);
	void SetFont(std::shared_ptr<Font> font);

	void Draw(GPUHandle commandBuffer, uint32_t frameIndex);
	void Start() override;

	private:

		std::shared_ptr<TextGenerator> m_generator = nullptr;

		std::string m_text = "";
		TextGenerator::TextAlign m_textAlignmentType = TextGenerator::ALIGN_LEFT;
		BoxAlignment m_boxAlignmentType = BoxAlignment::ALIGN_MIDDLE;

		glm::vec3 m_colour = { 255, 255, 255 };
		bool m_bold = false;
		bool m_italic = false;

		glm::vec2 m_offset = { 0, 0 }; //text's local position. Changed with the box alignment

		std::shared_ptr<UniformBuffer> m_objectUniforms; // Object-specific uniforms - e.g. the model-to-world matrix

		
		void SetupGenerator();

		
	};*/

	/*class Canvas : public UIElement
	{
	private:
		std::shared_ptr<Transform> m_transform = nullptr;

		void Init() override;
	};*/

	//class Image : public UIElement
	//{

	//public:

	//	/**
	//	* @brief Updates button texture
	//	* @param texturePath the filepath to the required texture
	//	*/
	//	void SetTexture(std::string texturePath);


	//private:
	//
	//	void Init() override;

	//	std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
	//	//add text component
	//	//add 2D box collission component

	//};

	//class Button : public UIElement
	//{

	//public:

	//	/**
	//	* @brief Event that triggers if the button was "clicked"
	//	*/
	//	//__event void On_Click(); 

	//	/**
	//	* @brief Updates button texture
	//	* @param texturePath the filepath to the required texture
	//	*/
	//	void SetTexture(std::string texturePath);


	//private:
	//	bool m_isClicked = false;
	//	bool m_isInteractable = false;
	//	bool m_isHoveredOver = false;

	//	void Init() override;
	//	//void Update() override;

	//	//it's a function to check if mouse is hovering. TEMP. May replace with just responding to a collision check from a 2D collider
	//	void CheckMouseHovering();
	//	
	//	std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
	//	//add text component
	//	//add 2D box collission component
	//	
	//};
}
