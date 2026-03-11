UI Json:



* 1 json per canvas (or maybe multiple) "canvas" element in a json file
* use panels \[] element in encapsulate components in a panel
* use indents to dictate child uis etc.





Button component:



Accepts:

* Sprite texture (for visual)

&nbsp;	- can have additional textures for pressed, disabled and highlighted states



* Needs to provide a delegate event other components can subscribe to

&nbsp;	- easiest thing would be to





Properties:

* is\_clicked (bool)
* is\_enabled (bool)
* button\_clicked (event)
* main\_texture (sprite)
* pix\_space\_coords (vec3)







Extra features:

* Colour tinting (so colours can be attributed to states)









&nbsp;	bool m\_isClicked = false;

&nbsp;	bool m\_isEnabled = false;

&nbsp;	glm::vec3 m\_pixSpaceCoords = VEC3\_ZERO;



&nbsp;	shared\_ptr<Material> b



public:



&nbsp;	bool ButtonClicked() { return m\_isClicked; }







bool:

Func<bool





Button is just an archetype. Means it's an entity needs 3 components:

* Collision (for onclick)
* Sprite (for image)
* Text (for text)







The Canvas is a UI object



NO:



Have each UI element be a special type of entity (because in unity they're all game objects)

\- The canvas is just a special type of entity collection

