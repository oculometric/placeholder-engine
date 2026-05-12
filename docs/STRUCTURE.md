# Program Structure

For now this is more a dump of features needed, cross referenced with the CRG to ensure targets are hit.
Suggestions, additions and tweaks are very appreciated :)
I'm not entirely sure if I have organised this section well so please speak up if you have ideas!
I have been looking into engine architecture and structuring and this is what has been suggested by the sources I covered - Kieran

### \- Project Folder Organization

* Game Demos
  * JetBall
  * 2DGame

* Docs
  * Project documentation & planning
	
* Engine
  * inc - header (.h) files
  * res - engine resources
  * src - .cpp files

* Lib
  * imported libraries

* Out

### \- Libraries

* GLFW
* GLM
* IMGUI
* JSON
* SPIRV REFLECT (Vulkan shader bytecode)
* VULKAN
* STB
* MINIAUDIO

### \- Platforms

* **Windows (Core)**
* Linux (Secondary) - Up to 69%
* Steam Deck (Tertiary) - Up to 84%
* VR (The Fourth One) - 85%+

### \- Core Utilities - CRG

* Input Handling
* Window Management
* Threading
* Math Library
* Data Storage \& Serialization
* Asset Loading
* Memory Management
* Debugging

### \- Game Loop

* Timer
* 

### \- Entity Component System

* Component
* Renderable_Component
* Entity
* UI_Element
* UI_Translator

### \- Engine Systems

* Graphics
* Physics
* UI
* Audio
* AI
  * Navigation
  * Behaviours
* Scene
* Logger
* Input
* Networking
* Timer
* 