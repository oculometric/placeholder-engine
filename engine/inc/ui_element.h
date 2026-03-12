#include <entity.h>
#include <glm/vec3.hpp>
#include <renderable_components.h>
#include <input.h>
#include <scene.h>
#include <text_rendering.h>

namespace PEngine
{

	class UIElement : public Component
	{
	public:

	#define VEC3_ZERO glm::vec3(0,0,0)
	#define DEFAULT_TEXTURE "res://textures/t_rectangle_64x.png"

		/**
		* @brief Updates the element's pixel co-ordinates and set's it's new world position
		* @param the new co-ordinates
		*/
		void SetPixCoords(glm::vec3 position);

	protected:

		//std::shared_ptr<PEngine::Transform> m_transform = nullptr;

		glm::vec3 m_position = VEC3_ZERO;

		//std::shared_ptr<PEngine::Entity> m_CanvasParent = nullptr; //holds the reference to the Canvas it's apart of
		Renderable m_renderable; //holds the UI's render information

		std::string m_text = "";

		void UIUpdate();

		virtual void Init();

		void SetMesh(std::shared_ptr<Mesh> mesh);

		void SetMaterial(std::shared_ptr<Material> material);

	private:

		//void Update() override;
		
	};

	class TextComponent : public UIElement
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

		const glm::vec3 k_WHITE = glm::vec3(255, 255, 255);
		const glm::vec3 k_BLACK = glm::vec3(0, 0, 0);
		const glm::vec3 k_RED = glm::vec3(255, 0, 0);
		const glm::vec3 k_BLUE = glm::vec3(0, 0, 255);
		const glm::vec3 k_GREEN = glm::vec3(0, 255, 0);
		const glm::vec3 k_ORANGE = glm::vec3(255, 69, 0);
		const glm::vec3 k_YELLOW = glm::vec3(255, 255, 0);
		const glm::vec3 k_PURPLE = glm::vec3(139, 0, 139);
		const glm::vec3 k_PINK = glm::vec3(255, 0, 255);
		const glm::vec3 k_GREY = glm::vec3(128, 128, 128);

	private:

		std::shared_ptr<TextGenerator> m_generator = nullptr;

		std::string m_text = "";
		TextGenerator::TextAlign m_textAlignmentType = TextGenerator::ALIGN_LEFT;
		BoxAlignment m_boxAlignmentType = BoxAlignment::ALIGN_MIDDLE;

		glm::vec3 m_colour = 

		void Start() override;
		void SetupGenerator();
		
	};

	class Canvas : public UIElement
	{
	private:
		std::shared_ptr<Transform> m_transform = nullptr;

		void Init() override;
	};

	class Image : public UIElement
	{

	public:

		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		void SetTexture(std::string texturePath);


	private:
	
		void Init() override;

		std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
		//add text component
		//add 2D box collission component

	};

	class Button : public UIElement
	{

	public:

		/**
		* @brief Event that triggers if the button was "clicked"
		*/
		//__event void On_Click(); 

		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		void SetTexture(std::string texturePath);


	private:
		bool m_isClicked = false;
		bool m_isInteractable = false;
		bool m_isHoveredOver = false;

		void Init() override;
		//void Update() override;

		//it's a function to check if mouse is hovering. TEMP. May replace with just responding to a collision check from a 2D collider
		void CheckMouseHovering();
		
		std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
		//add text component
		//add 2D box collission component
		
	};
}
