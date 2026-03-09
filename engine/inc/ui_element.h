#include <entity.h>
#include <glm/vec3.hpp>
#include <graphics.h>
#include <input.h>
namespace PEngine
{

	class UIElementComponent : public Component
	{
	public:

	#define VEC3_ZERO glm::vec3(0,0,0)

	protected:

		glm::vec3 m_pixSpaceCoords = VEC3_ZERO;
		void UIUpdate();

	private:

		void Update() override;
		
	};


	class ButtonComponent : public UIElementComponent
	{

	public:

		__event void On_Click(); 
		bool SetTexture(std::shared_ptr<Material> texture) { m_baseTexture = texture; return true; }


	private:
		bool m_isClicked = false;
		bool m_isEnabled = false;
		bool m_isHoveredOver = false;

		std::shared_ptr<Material> m_baseTexture = nullptr;

		void Update() override;
		void CheckMouseHovering();

		
	};
}
