#include <entity.h>
#include <glm/vec3.hpp>
#include <renderable_components.h>
#include <input.h>
#include <scene.h>

namespace PEngine
{

	class UIElement : public Entity
	{
	public:

	#define VEC3_ZERO glm::vec3(0,0,0)

		/**
		* @brief Updates the element's pixel co-ordinates and set's it's new world position
		* @param the new co-ordinates
		*/
		void SetPixCoords(glm::vec3 position);

	protected:

		glm::vec3 m_pixSpaceCoords = VEC3_ZERO; //top left
		std::shared_ptr<PEngine::Transform> m_transform = nullptr;
		void UIUpdate();

	private:

		void Update() override;
		
	};

	class Canvas : public UIElement
	{
	private:

		std::shared_ptr<Transform> m_transform = nullptr;
		std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr; //used for canvas background
	};

	class Button : public UIElement
	{

	public:

		/**
		* @brief Event that triggers if the button was "clicked"
		*/
		__event void On_Click(); 

		/**
		* @brief Updates button texture
		* @param texturePath the filepath to the required texture
		*/
		void SetTexture(std::string texturePath);


	private:
		bool m_isClicked = false;
		bool m_isInteractable = false;
		bool m_isHoveredOver = false;

		std::shared_ptr<Material> m_baseTexture = nullptr;

		void Update() override;

		//it's a function to check if mouse is hovering. TEMP. May replace with just responding to a collision check from a 2D collider
		void CheckMouseHovering();
		
		std::shared_ptr<SpriteRendererComponent> m_spriteRenderer = nullptr;
		//add text component
		//add 2D box collission component
		
	};
}
