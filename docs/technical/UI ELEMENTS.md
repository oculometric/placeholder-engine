
# namespace: [Penguin]; class(es): [UI]

# namespace: PEngine; structs: ImageTemplate, TextTemplate, IconTemplate, FlowData, ControllerInputData; enums: Colour, BoxAlignmentVertical, BoxAlignmentHorizontal, ColourState, ButtonEventTypes, PositionTypes, AlignmentTypes, ColourState, ButtonEventTypes, ControllerType, ButtonTypes; class(es): Dispatcher, ButtonEvent, BoxTransformComponent, CanvasComponent, UIElement, OutlineComponent, TextComponent, IconComponent, ButtonComponent, CheckboxComponent, UILoader, IconTranslator

## Overview

The UI toolkit provides various UI elements developers can use to build functional, dynamic UI.

## Types
All types should be in PEngine.

| Module | Types                      | meaning                                                                                                                                                           |
|-------|----------------------|-------------------------------------------------------------------------------------------------------------------------------------------------------------------|
| Utility| *enum* Colour                   | Default RGB colour options |
| Utility| *enum* BoxAlignmentVertical      | Types of vertical alignments  |
| Utility| *enum* BoxAlignmentHorizontal      | Types of horizontal alignments  |
| Utility| *enum* ColourState               | Types of states UI elements can be in (to signal colour transitions)  |
| Utility| *enum* ButtonEventTypes      | Default button event types  |
| Utility| *enum* PositionTypes      | Types of position offsets  |
| Utility| *enum* AlignmentTypes      | Types of position alignments  |
| Utility| *enum* ColourState               | Types of states UI elements can be in (to signal colour transitions)  |
| Utility| *enum* ButtonEventTypes      | Default button event types  |
| Utility| *enum* ControllerType                   | Types of platforms (and controllers) supported by the engine |
| Utility| *enum* ButtonTypes      | Types of button positions (face and/or D-pad) that can exist on a controller  |
| Utility| *struct* ImageTemplate      | Template for populating parameters on deserialised images  |
| Utility| *struct* TextTemplate      | Template for populating parameters on deserialised text  |
| Utility| *struct* IconTemplate      | Template for populating parameters on deserialised icon  |
| Utility| *struct* FlowData     | Contains parameters to auto-layout deserialised elements  |
| Utility| *struct* ControllerInputData     | Contains the atlas texture, dimensions, and mappings for the button types and Icon IDs needed for a controller
| Utility| *class* Dispatcher                   | Default event dispatcher for buttons|
| Utility| *class* ButtonEvent                   | Default event for buttons|
| Utility| *class* BoxTransformComponent       | Stores and manages a 2D rect box component and it's position data |
| Utility| *class* CanvasComponent                   | Manages a billboard used to encapsulate UI elements and provides a Cartesian coordinate-driven plane|
| Element| *class* UIElement                   | Virtual class to be inherited by UI components|
| Element| *class* OutlineComponent       | [DEPRECIATED] Adds outlines to UI elements |
| Element| *class* TextComponent       | Customises and manages text rendered to the screen |
| Element| *class* ImagesComponent                   | Customises and manages images rendered to the screen|
| Element| *class* OutlineComponent                   | [DEPRECIATED] Customises and manages images rendered to the screen|
| Element| *class* IconComponent                   | Customises and manages icons rendered to the screen|
| Element| *class* ButtonComponent                   | Customises and manages buttons rendered to the screen|
| Element| *class* CheckboxComponent       | Customises and manages checkboxes rendered to the screen |
| Utility| *class* UILoader                   | Deserialises style templates and UI element component data from JSON files |
| Utility| *class* IconTranslator                   | Translates UI icons and input control schemes depending on the current platform |

## Functions<br>

| public function definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| glm::ivec2 ConvertScreenToCart(const glm::ivec2 screenCoOrds)   | Converts coordinates from a Cartesian system to a translated screen coordinate system position
| void DisableCanvasInScene(const std::string& canvasEntityName)  | Finds a given canvas in a scene and disables it and all of its children
| void EnableCanvasInScene(const std::string& canvasEntityName)   | Finds a given canvas in a scene and enables it and all of its children

<br>

# BoxTransformComponent:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| glm::fvec2 GetDimensions() | Returns the box's 2D dimensions
| glm::fvec2 GetDimensionScale() | Returns the percentage scale of the box's dimensions when compared to the game window's screen dimensions
| glm::fvec2 GetPosition() | Returns the box's absolute position
| glm::fvec2 GetPositionPix() | Returns the box's pixel position offset
| glm::fvec2 GetPositionPerc() | Returns the box's percentage position offset 
| glm::fvec2 GetContentSize() | Returns the approximate size of the UI element being positioned by this box component 
| PositionTypes GetPositionType() | Returns the type of position offset currently being applied
| glm::fvec2 GetPosition() | Returns the box's absolute position
| BoxAlignmentVertical GetVerticalAligment() | Returns the box's current vertical alignment
| BoxAlignmentHorizontal GetHoriztonalAligment() | Returns the box's current horizontal alignment
| glm::vec2 GetScale() | Returns the box's scale
| void SetContentSize(const glm::fvec2 size) | Sets the approximate size of the UI element being positioned by this box component 
| void OffsetPosition(const glm::fvec2 position) | Translates the box's position. [UNRECOMMENDED. Use "Set Position" instead to change the position offset, as the Boxbox system was not designed to support absolute positioning]. Making direct changes to the absolute position may lead to undefined behaviour
| void SetDimensions(const glm::ivec2 dimensions) | Sets the box's 2D dimensions
| void SetPosition(const glm::fvec2 position) | Sets the box's position offset. The offset altered depends on the current position type set
| void SetAbsolutePosition(const glm::fvec2 position) | Sets the box's absolute position. [UNRECOMMENDED. Use "Set Position" instead to change the position offset, as the Boxbox system was not designed to support absolute positioning]. Making direct changes to the absolute position may lead to undefined behaviour
| void SetPositionType(const PositionTypes type) | Sets the type of position offset currently being applied
| void UpdatePosition() | Applies offset parameters to recalculate the box's position
| void SetPosition(const glm::fvec2 position) | Sets the box's position offset. The offset altered depends on the current position type set
| void SetAnchor(BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_DEFAULT_HORIZ, BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_DEFAULT_VERT) | Sets the component's new anchors (used to calculate positions via offsets)
| void SetAnchorHorz(BoxAlignmentHorizontal horizontalAlignment) | Sets the box's new horizontal anchor (used to calculate positions via offsets)
| void SetAnchorVert(BoxAlignmentVertical verticalAlignment) | Sets the box's new vertical anchor (used to calculate positions via offsets)
| void SetScale(const glm::vec2 scale) | Sets the box's scale
| void SnapToAnchor() | Snaps the box to the default screen anchors
| void SnapToAnchorHorz() | Snaps the box to the default horizontal screen anchors
| void SnapToAnchorVert() | Sets the box's new vertical anchor (used to calculate positions via offsets)
| void ResetPositions() | Nullifies pixel and position offsets (essentially snaps a box to its parent anchor)
| void Start() | Initialises box component
| ~BoxboxComponent() | Destroys box component

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| glm::fvec2 m_dimensions        | Box dimensions        | VEC2_ZERO             |
| glm::fvec2 m_position          | Box position | VEC2_ZERO |
| glm::fvec2 m_positionPixel     | Box pixel offset        | VEC2_ZERO             |
| std::tuple<BoxAlignmentHorizontal, BoxAlignmentVertical> m_anchor | box anchors | { ALIGN_CENTER, ALIGN_MIDDLE } |
| PositionTypes m_positionType        | Type of position offset applied        | PIXEL            |
| glm::fvec2 m_dimensionScale          | Holds the percentage difference between the current box dimensions and the game screen dimensions | VEC2_ZERO |
| glm::fvec2 m_contentSize | holds the size of the content stored in the box | VEC2_ZERO |
| PositionTypes m_positionType        | Type of position offset applied        | PIXEL            |
| Transform* m_transform          | Holds a reference to the entity's current 3D transform | nullptr |

<br>

# CanvasComponent:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void SetUIVisibility(const bool visible) | Toggles the visibility of all the UI elements attached to the canvas
| void UpdateChildUI(Hierarchy* parent) | Recursively runs through every UI element parented to the canvas and runs its update function
| void Start() | Initialises canvas component
| ~CanvasComponent() | Destroys canvas component

| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void RepositionUI(const Event\<RenderServerEvents>& event) | Offsets all UI elements to match the new dimensions of the rescaled canvas
| void CalculateRelativePosition(BoxTransformComponent* childBox) | Recalculates the offset position values to ensure the elements are offset the same amount in a resized canvas
| void SetChildVisibility(std::weak_ptr\<Entity> child, const bool visible) | Recursively toggles the visibility of all UI components parented to the canvas


<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| glm::ivec2 m_size        | Canvas dimensions        | VEC2_ZERO             |
| bool m_visible          | States if the canvas and its child UI elements are visible | true |

<br>

# UIElement:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| glm::vec3 GetColourRGB(Colour colour) | Return the RGB combination for the given colour
| glm::vec3 GetColourHSV(Colour colour) | Return the HSV combination for the given colour
| glm::vec3 GetColourHSV(glm::vec3 colour) | Return the HSV combination for the given RGB combination
| glm::fvec2 GetPosition() | Returns the UI element's box component position
| std::shared_ptr\<BoxTransformComponent> GetBoxComponent() | Runs a null check and returns a valid pointer to the UI Element's box component
| virtual void SetColourState(ColourState state) | Returns the element's current colour state
| void SetPosition(const glm::ivec2 position) | Updates the element's current box position offset and runs `ChildUpdateUI()` to update its position. The position offset changed depends on the element box's current position type
| void Start() | Initialises UI element component
| virtual void UIStart() | Virtual function for UI Element specific initialisation
| void UpdateUI() | Wrapper function to call a child element's update function via the default parent UI class
| virtual void ChildUpdateUI() | Virtual function for UI Element specific updates
| glm::fvec2 CalculateAlignedPosition(glm::fvec2 elementPosition, const glm::fvec2 elementDimensions) | Calculates the offset position for an aligned element
| virtual void ApplyStateColour() | Changes the colour of the ui element to the colour dictated by its current colour state
| void ChangeStateColour(ColourState state, Colour colour) | Changes the colour assigned to the specified state
| void ChangeStateColour(ColourState state, glm::vec3 colour) | Changes the colour assigned to the specified state
| ~UIElement() | Destroys UI element component

| protected class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| std::pair<ColourState, glm::vec3> ColourPair(ColourState state, Colour colour) | Converts a state enum and colour enum into a colour pair
| void CalculateRelativePosition(BoxTransformComponent* childBox) | Recalculates the offset position values to ensure the elements are offset the same amount in a resized canvas
| std::pair<ColourState, glm::vec3> ColourPair(ColourState state, glm::vec3 colour) | Converts a state enum and colour enum into a colour pair
| virtual void UpdateStateColour(ColourState state, Colour colour) | Runs `ChangeStateColour()` and `ApplyStateColour()` to change and apply a colour assigned to the specified state
| virtual void UpdateStateColour(ColourState state, glm::vec3) | Runs `ChangeStateColour()` and `ApplyStateColour()` to change and apply a colour assigned to the specified state

<br>

## Variables<br>
| protected variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| BoxAlignmentVertical verticalAlignment        | UI element's current vertical alignment        | ALIGN_MIDDLE             |
| BoxAlignmentHorizontal horizontalAlignment          | UI element's current horizontal alignment | ALIGN_CENTER |
| std::shared_ptr\<UniformBuffer> m_objectUniforms        | Object-specific uniforms - e.g. the model-to-world matrix        | nullptr             |
| std::shared_ptr\<BoxTransformComponent> m_boxComponent          | Holds a reference to the element's box component | nullptr |
| std::map<ColourState, glm::vec3> m_colourStates        | Holds all possible states and the colours they represent        | \{}            |
| ColourState m_colourState          | Holds the current colour state | DEFAULT |
| ColourState m_oldColourState         | Holds the old colour state | DEFAULT |

<br>


# OutlineComponent:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void SetTexture(const std::shared_ptr\<Texture> textureToOutline) | Sets the texture to be outlined
| void SetTexture(const std::string filepath) | Sets the texture to be outlined
| void SetThickness(const int thickness) | Sets the thickness of the generated outline
| void SetColour(const Colour COLOUR) | Sets the colour of the generated outline
| Start() | Initialises outline element component
| ~OutlineComponent() | Destroys UI element component

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| int m_thickness        | Outline thickness        | 0             |
| std::shared_ptr\<Texture> m_texture          | Texture to generate an outline for | nullptr |
| std::shared_ptr\<NineSliceGenerator> m_nsGenerator        | Reference to the nine-slice generator used to handle resizing       | nullptr             |
| std::shared_ptr\<ImageGenerator> m_imgGenerator          | Reference to the image generator used to handle resizing | nullptr |
| glm::vec3 m_colour        | Outline colour        | VEC3_ZERO|
| ColourState m_colourState          | Holds the current colour state | DEFAULT |
| ColourState m_oldColourState         | Holds the old colour state | DEFAULT |

<br>

# TextComponent:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| int GetLineSpacing() | Returns the amount of space between lines
| std::string GetText() | Return the current text being displayed
| bool IsTextWrapped() | Returns a bool stating if text wrap is active
| bool IsBold() | Returns a bool stating if text is rendering in bold
| bool IsItalic() | Returns a bool stating if text is rendering in italic
| glm::ivec3 GetColour() | Returns the current text colour
| glm::ivec2 GetCharacterSpacing() | Returns the kerning and line spacing values used by the text generator
| int GetTextSize() | Returns the size of text being rendered
| void SetTextAlignmentType(TextGenerator::TextAlign alignment = TextGenerator::ALIGN_LEFT) | Sets the text alignment type. For consistency, the horizontal alignment of the element's box alignment will be set to the same thing
| void SetText(const std::string& text) | Renders the given text to the screen using the parameters and positions specified in the element and its generator
| void SetAppearance(const bool italic, const bool bold, const Colour colour, const glm::ivec2 characterSpacing) | Sets the visual appearance of the text rendered via the element
| void SetAppearance(const bool italic, const bool bold, const glm::ivec3 colour, const glm::ivec2 characterSpacing) | Sets the visual appearance of the text rendered via the element. Overload accepts an RGB value for text colour
| void SetFont(const std::shared_ptr\<Font> font) | Sets the font used to render text
| void SetTextWrap(const bool wrapText) | Sets the status of text wrapping
| void SetTextSize(const int textSize = 1) | Sets the size of the rendered text (with respect to the entity's current scale)
| void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override | Triggers a render command to draw text. Should only be called as part of a `RenderServer::RecordRenderCommands` call stack.
| void UIStart() override | Initalises text component
| void SetFont(const std::shared_ptr\<Font> font) | Sets the font used to render text
| void ApplyStateColour() override | Changes the colour of the UI element to the colour dictated by its current colour state
| void ChildUpdateUI() override | Child-specific Update function that can be called from the parent UI Element class. Will call `SetText()`
| ~TextComponent() | Destroys Text component

| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void CalculateWordWrap() | Entry function to begin word wrap process. Converts m_text into a vector of words to pass into `CalculateWrapCost()`
| void CreateTextLines(std::vector<std::string>& outputVector) | Splits a paragraph into a vector of single text lines. Delimiter is `"\n"`
| void CalculateWrapCost(const float boxWidth, const std::vector<std::string>& splitWordArray) | Splits the current stored text into text wrap lines. Should only be called as part of `CalculateWordWrap()`
| void SetupGenerator() | Initalises text generator (renderer)

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<TextGenerator> m_generator        | Reference to the text generator used to render text        | nullptr             |
| std::shared_ptr\<Font> m_font          | Reference the font used to render the text | nullptr |
| std::string m_text        | The text being rendered        | ""             |
| TextGenerator::TextAlign m_textAlignmentType          | The type of horizontal alignment being applied | ALIGN_LEFT |
| std::vector<std::string> m_textLines        | Holds the individual text lines produced by `CalculateWrapCost()` to maintain text wrapping format        | \{}            |
| glm::vec3 m_colour          | Current text colour | {255, 255, 255} ***[white]*** |
| bool m_bold         | States if text should render in bold | false |
| bool m_italic        | States if text should render italicised | false |
| bool m_wrapText        | States if text should wrap at the edge of the parent's box | true |
| int m_lineSpacing         | The gap between lines in a paragraph | 0 |
| int m_kerning         | The gap between letters in a sentence | 0 |
| int m_textSize        | Current size of text rendered | 1 |
| float m_longestLineLength         | Holds the width of the longest line calculated in the wrap | 0 |

<br>

# ImageComponent:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| glm::ivec2 GetSize() | Returns the image's current size
| virtual void SetTexture(std::string texturePath) | Sets a new texture to render on the image
| virtual void SetTexture(std::shared_ptr\<Texture> texture) | Sets a new texture to render on the image. Overload accepts a shared pointer reference
| virtual void SetSize(const glm::fvec2 size) | Sets the size of the image
| virtual void SetImage() | Renders an image to the screen using the textures, positions and parameters specified in the element and its generator
| void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override | Triggers a render command to draw text. Should only be called as part of a  `RenderServer::RecordRenderCommands` call stack.
| void ChildUpdateUI() override | Child-specific Update function that can be called from the parent UI Element class
| void UpdateStateColour(ColourState state, Colour colour) | Offsets the colour represented by the given state and applies the new HSV filter
| void UpdateStateColour(ColourState state, glm::vec3) override | Changes the colour represented by the given state and applies the change. Overload accepts a HSV offset combination for colour.
| void ApplyStateColour() override | Changes the colour of the ui element to the colour dictated by its current colour state
| virtual void RunGenerator() | Direct call to run the generator. Calling this function can lead to unexpected behaviour, as the current element parameters are not guaranteed to be set
| void UIStart() override | Initalises component
| ~ImageComponent() | Destroys Text component

<br>

## Variables<br>
| protected variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<Texture> m_texture        | Reference to the texture being rendered       | nullptr             |
| glm::ivec2 m_size          | Size of image | {100, 100} |


| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<ImageGenerator> m_generator        | Reference to the image generator used to render images        | nullptr             |

<br>

# Icon Component : (ImageComponent):

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void SetImage() override | An override that renders an icon to the screen using the textures, positions and parameters specified in the element and its generator
| void RunGenerator() override | Direct call to run the generator. Override calls the icon-specific generator. Calling this function can lead to unexpected behaviour, as the current element parameters are not guaranteed to be set
| void SetTexture(std::string texturePath) override | Sets a new atlas to render icons from. It's recommended to supply atlas dimensions, as changing only the texture may lead to unexpected behaviour
| void SetTexture(std::shared_ptr\<Texture> texture) override | Sets a new atlas to render icons from. Overload accepts a reference to a shared texture pointer. It's recommended to supply atlas dimensions, as changing only the texture may lead to unexpected behaviour
| void SetTexture(const std::string filePath, const glm::ivec2 itemLayoutCount) | Sets a new atlas to render icons from
| void SetIconID(const int id) | Sets the ID of the icon to render (navigates icon IDs from top left -> bottom right)
| void Draw(GPUHandle commandBuffer, uint32_t frameIndex) override | Triggers a render command to draw text. Should only be called as part of a `RenderServer::RecordRenderCommands` call stack
| void SetSize(const glm::fvec2 size) override | Sets the size of the icon. Icons are capped at a 1:1 ratio, so the set size will be {width, width}
| void SetSize(const float size) | Sets the size of the icon. Icons are capped at a 1:1 ratio, so the set size will be {size, size}
| void SetSizeLock(const bool sizeIsLocked) | Sets ability for icon size to be altered
| bool IsSizeLocked() | Returns if ability to change size has been locked
| void UIStart() override | Initalises component
| ~IconComponent() | Destroys Icon component

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<IconAtlasGenerator> m_generator        | Reference to the icon generator used to render icons        | nullptr             |
| int m_iconID        | Icon's ID (index) in the atlas        | 0             |
| bool m_lockSize        | States if the icon's size can be changed        | true             |

<br>

# Button Component:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| virtual void OnClick() | Function that triggers if the button is "clicked"
| std::shared_ptr\<ImageComponent> GetTargetImage() | Returns a reference to the image component used to render a visual for the button
| std::weak_ptr\<TextComponent> GetLabelRefernce() | Returns a reference to the text component used to render a label for the button
| void SetTargetImage(std::shared_ptr\<ImageComponent> image) | Sets a reference to the image component used to render a visual for the button
| void SetLabelReference(std::shared_ptr\<TextComponent> label) | Sets a reference to the text component used to render a label for the button
| void ResetTargetImage() | Resets the shared pointer reference to the image component to render a visual for the button
| virtual void ResetLabelRefernece() | Resets the shared pointer reference to the text component to render a label for the button
| void SetIsInteractable(const bool interactable) | Alters the button's interactivity state and changes its colour state to match
| void SetColourState(const ColourState state) override | Changes the current colour state
| void ChildUpdateUI() override | Child-specific update function that can be called from the parent UI Element class
| void ApplyStateColour() override | Changes the colour of the ui element to the colour dictated by its current colour state
| std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> GetDispatcher() | Returns a reference to the default dispatcher used to manage button events
| ~ButtonComponent() | Destroys button component

| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void Update(float deltatime) override | Runs an update function constantly checking for an interaction with the button
| void UIStart() override | Initalises component

<br>

## Variables<br>
| protected variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<ImageComponent> m_targetImage        | Reference to the image component used to render a visual for the button        | nullptr             |
| std::shared_ptr\<ButtonEvent> m_OnClickEvent        | Reference to the default event triggered via a button press        | nullptr            |
| std::shared_ptr<PEngine::Dispatcher<PEngine::ButtonEventTypes>> m_dispatcher        | Dispatcher to allow button events to be triggered and subscribed to        | nullptr             |
| bool m_isClicked        | States if the button has been clicked        | false             |
| bool m_isInteractable        | States if the button can be interacted with (hovered and/or clicked)        | true             |
| bool m_isHoveredOver        | States if the button has been hovered over        | false             |

| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::shared_ptr\<TextComponent> m_label        | Reference to the text component used to render the button's label        | nullptr             |

<br>

# CheckboxComponent : (ButtonComponent):

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| void SetLabelReference(std::shared_ptr\<IconComponent> label) | Sets a reference to the current icon label in use
| bool IsOn() | States whether the checkbox is ticked or not
| std::weak_ptr\<IconComponent> GetLabelRefernce() | Gets a reference to the current icon label in use
| void ResetLabelRefernece() override | Resets the checkbox's reference to its icon label
| void SetState(const bool state) | Sets the current "On/Off" state and toggles the label icon accordingly
| ~CheckboxComponent() | Destroys checkbox component

| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| virtual void OnClick() override | The function called when the checkbox is clicked. Can be overridden for custom functionality
| void UIStart() override | Initialises checkbox element component

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| bool m_isOn        | States if the checkbox has been ticked        | true             |
| std::shared_ptr\<IconComponent> m_label          | Holds a reference to the icon label | nullptr |

<br>

# UI Loader:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| static bool Init() | Initalise component
| static void LoadUI(std::shared_ptr\<Scene> scene, const std::vector<std::string>& styleJSONs, const std::vector<std::string>& contentJSONs) | Deserialise UI styles and  UI elements as children of a new canvas
| static void Destroy() | Destroys singleton

| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| static BoxAlignmentVertical StringToVertAlign(const std::string text) | Returns a BoxAlignmentVertical enum based on the string equivalent given
| static BoxAlignmentHorizontal StringToHorzAlign(const std::string text = "") | Returns a BoxAlignmentHorizontal enum watching the string equivalent given
| static PEngine::TextGenerator::TextAlign StringToTextAlign(const std::string text = "") | Returns a TextAlign enum based on the string equivalent given
| static std::shared_ptr<PEngine::ImageComponent> LoadImage(std::shared_ptr\<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData()) | Instantiates a new Image Component and populates it with the parameters of a given style
| static std::shared_ptr<PEngine::IconComponent> LoadIcon(std::shared_ptr\<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData()) | Instantiates a new Icon Component and populates it with the parameters of a given style
| static std::shared_ptr\<TextComponent> LoadText(std::shared_ptr\<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData()) | Instantiates a new Text Component and populates it with the parameters of a given style
| static void LoadButton(std::shared_ptr\<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData()) | Instantiates a new Button Component and populates it with the parameters of a given style
| static void LoadCheckbox(std::shared_ptr\<Entity> entity, const int index, Json& jsonData, const FlowData& flowOffset = FlowData()) |Instantiates a new Checkbox Component and populates it with the parameters of a given style
| static void LoadElement(std::shared_ptr\<Scene> scene, Hierarchy* parent, const int index, Json& jsonData, int level, FlowData flowOffset) | Recursively loads a UI Element by calling the correct Load\[x]() function

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::unordered_map<std::string, std::variant<ImageTemplate, TextTemplate, IconTemplate>>        | Holds a list of deserialised style templates used to populate parameters for deserialised UI elements        | \{}            |

<br>

![UI Loader FLowchart](UI_Deserialisation.png)

To load UI elements from a JSON file, run `LoadUI(std::shared_ptr<Scene> scene, const std::vector<std::string>& styleJSONs, const std::vector<std::string>& contentJSONs)`
```
Scene* scene = new Scene()

//a list of style JSONS are passed in first, then a list of content JSON
UILoader::LoadUI(scene,{"res://json/UIStyles.json"}, { "res://json/UIContent.json"});
```
## JSON Style Keys<br>
The following keys can be used to outline styles for elements. For widths and heights, -1 sets a dimension to default to its parent's dimension. If the parent is a canvas, the dimension will default to the screen dimension.

```
"version": 1.0,
"styles": [
	{
		"tag": "name",
		"element": "image",
		"attributes": {
			"horz_align": "center",
			"vert_align": "middle",
			"image_width": -1,
			"image_height": -1
		},
        {...}
	}
]
```
### Text:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The string ID/name of the style        | `std::string`      | None  | ""| No
| `element`                             | The type of element the style is for. The type specified will dictate the template type that is loaded       | `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"` |   ""  |No
| `horz_align`                             | The elemet's horizontal alignment       | `std::string`           | `"top"`, `"center"`, `"bottom"` | `"center"` | Yes
| `vert_align`                             | The element's vertical alignment       | `std::string`           | `"image"`, `"left"`, `"middle"`, `"bottom"` | `"middle"` | Yes
| `box_width`                             | The width of the element's `BoxTransformComponent` | `int`           | None | `-1` | Yes
| `box_height`                             | The height of the element's `BoxTransformComponent` | `int`           | None | `-1` | Yes
| `line_spacing`                             | The gap between text lines | `int`           | None | `0` | Yes
| `kerning`                             | The gap between text characters | `int`           | None | `0` | Yes
| `font_size`                             | The size of the rendered text | `int`           | None | `1` | Yes
| `wrap_text`                             | States of text wrap should be enabled | `bool`    | `true`, `false` | `true` | Yes
| `italic`                             | States of text should be italised | `bool`    | `true`, `false` | `false` | Yes
| `bold`                             | States of text shoudl be bold | `bool`    | `true`, `false` | `false` | Yes

```
//Example JSON layout
"tag": "name",
"element": "text",
"attributes": {
		"horz_align": "center",
		"vert_align": "middle",
		"box_width": -1,
		"box_height": -1,
		"line_spacing": 0,
		"kerning": 0,
		"font_size": 100,
		"wrap_text": true,
		"italic": false,
		"bold": false
}
```
---
### Images:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The string ID/name of the style        | `std::string`      | None  | ""| No
| `element`                             | The type of element the style is for. The type specified will dictate the template type that is loaded       | `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"` |   ""  |No
| `horz_align`                             | The elemet's horizontal alignment       | `std::string`           | `"top"`, `"center"`, `"bottom"` | `"center"` | Yes
| `vert_align`                             | The element's vertical alignment       | `std::string`           | `"image"`, `"left"`, `"middle"`, `"bottom"` | `"middle"` | Yes
| `image_width`                             | The width of the image | `int`           | None | `-1` | Yes
| `image_height`                             | The height of the image | `int`           | None | `-1` | Yes
```
//Example JSON layout
"tag": "name",
"element": "image",
"attributes": {
		"horz_align": "center",
		"vert_align": "middle",
		"image_width": -1,
		"image_height": -1
}
```
---
### Icon:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The string ID/name of the style        | `std::string`      | None  | ""| No
| `element`                             | The type of element the style is for. The type specified will dictate the template type that is loaded       | `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"` |   ""  |No
| `horz_align`                             | The elemet's horizontal alignment       | `std::string`           | `"top"`, `"center"`, `"bottom"` | `"center"` | Yes
| `vert_align`                             | The element's vertical alignment       | `std::string`           | `"image"`, `"left"`, `"middle"`, `"bottom"` | `"middle"` | Yes
| `scale`                             | The size of the 1:1 square icon | `int`           | None | `1` | Yes
```
//Example JSON layout
"tag": "name",
"element": "icon",
"attributes": {
		"horz_align": "center",
		"vert_align": "middle",
		"scale": 1
}
```
---
### Checkbox:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The string ID/name of the style        | `std::string`      | None  | ""| No
| `element`                             | The type of element the style is for. The type specified will dictate the template type that is loaded       | `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"` |   ""  |No
| `horz_align`                             | The elemet's horizontal alignment       | `std::string`           | `"top"`, `"center"`, `"bottom"` | `"center"` | Yes
| `vert_align`                             | The element's vertical alignment       | `std::string`           | `"image"`, `"left"`, `"middle"`, `"bottom"` | `"middle"` | Yes
| `scale`                             | The size of the 1:1 square checkbox | `int`           | None | `1` | Yes
```
//Example JSON layout
"tag": "name",
"element": "checkbox",
"attributes": {
		"horz_align": "center",
		"vert_align": "middle",
		"scale": 1
}
```
---
<br>

## JSON Content Keys<br>
The following keys can be used to outline the content (UI elements) to be loaded. All elements must be children of a `"tree"` tag. As a tree represents a canvas, each content file can only have 1 tree, and will only attach the UI elements to 1 canvas.

```
 "version": 1.0,
 "tree": {
   "tag": "startScreen",
   "children": [
     {
        "type": "text",
        "tag": "entityName",
        "style": "styleName",
        "text": "content",

        "position_x": 0,
        "position_y": 0,
        "offset_type": "pixel",
        children: [
            {...}
        ]
     },
     {...}
   ]
 }
```
---
### Text:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The element entity name        | `std::string`      | None  | ""| No
| `type`                             | The type of element to be loaded. The type specified should match the element type of its assigned style| `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"`, `"group"` |   ""  |No
| `style`                             | The name of the style template to load and use to populate this element. The style template's type should match the type specified by the `"element"` tag| `std::string`           | None |   ""  |No
| `text`                             | The text content | `std::string`           | None | `""` | No
| `position_x`                             | The offset along the x-axis | `int`           | None | `0` | Yes
| `position_y`                             | The offset along the y-axis | `int`           | None | `0` | Yes
| `offset_type`                             | The gap between text characters | `std::string`           | `"pixel"`, `"percentage"` | `"pixel"` | Yes

```
//Example JSON layout
{
"type": "text",
"tag": "name",
"style": "styleName",
"text": "0",
"position_x": 0,
"position_y": 0,
"offset_type": "pixel"
}
```
---
### Image:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The element entity name        | `std::string`      | None  | ""| No
| `type`                             | The type of element to be loaded. The type specified should match the element type of its assigned style| `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"`, `"group"` |   ""  |No
| `style`                             | The name of the style template to load and use to populate this element. The style template's type should match the type specified by the `"element"` tag| `std::string`           | None |   ""  |No
| `position_x`                             | The offset along the x-axis | `int`           | None | `0` | Yes
| `position_y`                             | The offset along the y-axis | `int`           | None | `0` | Yes
| `offset_type`                             | The gap between text characters | `std::string`           | `"pixel"`, `"percentage"` | `"pixel"` | Yes
| `filepath`                             | Texture filepath | `std::string`           | None | `""` | No
| `is_button`                             | States if the image should be given a `ButtonComponent` to be turned into a button | `bool`           | `true`, `false` | `false` | Yes
| `has_label`                             | States if the button should be given a `TextComponent` label. Only applies if `is_button` is set to `true` | `bool`           | `true`, `false` | `false` | Yes
| `label`                             | The label child. Only applies if `is_button` is set to `true` | `std:;array`           | None | N/A | Yes

```
//Example JSON layout for image
{
  "type": "image",
  "tag": "entityName",
  "style": "styleName",
  "filePath": "res://texture.png",
  "position_x": 0,
  "position_y": 0,
  "offset_type": "pixel",
  "is_button": false,
  "has_label": false,
}

//Example JSON layout for Button
{
  "type": "image",
  "tag": "entityName",
  "style": "styleName",
  "filePath": "res://texture.png",
  "position_x": 0,
  "position_y": 0,
  "offset_type": "pixel",
  "is_button": true,
  "has_label": true,
  "label": {
    "type": "text",
    "tag": "entityName",
    "style": "styleName",
    "text": "content"
  }
}
```
---
### Icon:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The element entity name        | `std::string`      | None  | ""| No
| `type`                             | The type of element to be loaded. The type specified should match the element type of its assigned style| `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"`, `"group"` |   ""  |No
| `style`                             | The name of the style template to load and use to populate this element. The style template's type should match the type specified by the `"element"` tag| `std::string`           | None |   ""  |No
| `position_x`                             | The offset along the x-axis | `int`           | None | `0` | Yes
| `position_y`                             | The offset along the y-axis | `int`           | None | `0` | Yes
| `offset_type`                             | The gap between text characters | `std::string`           | `"pixel"`, `"percentage"` | `"pixel"` | Yes
| `filepath`                             | Texture filepath. If specified, atlas dimensions also must be included. | `std::string`           | None | `""` | Yes
| `atlas_rows`                             | The amount of icons on a row in the atlas | `int`           | None | `1` | Yes
| `atlas_column`                             | The amount of icons on a column in the atlas | `int`           | None | `1` | Yes
| `id`                             | The ID of the icon to load from the atlas | `int`           | None | `0` | Yes
| `id`                             | (Alternative) The ID of the icon to load from the atlas | `std::string`           | `"confirm"`, `"cancel"`, `"exit"`, `"left"`, `"right"`, `"up"`, `"down"`, `"north"`, `"south"`, `"east"`, `"west"` | `""` | Yes



```
//Example JSON layout for directly setting an icon
{
    "type": "icon",
    "tag": "fullscreenIcon",
    "style": "optionsIcon",
    "id" : "0",
    "filepath": "res://atlasTexture.png"
    "atlas_rows": 1,
    "atlas_columns": 1,
    "position_x": 0,
    "position_y": 0,
    "offset_type": "pixel"
}

//Example JSON for setting an IconTranslator icon
{
    "type": "icon",
    "tag": "fullscreenIcon",
    "style": "optionsIcon",
    "id" : "confirm",
    "position_x": 0,
    "position_y": 0,
    "offset_type": "pixel"
}
```
---

### Checkbox:
| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `tag`                             | The element entity name        | `std::string`      | None  | ""| No
| `type`                             | The type of element to be loaded. The type specified should match the element type of its assigned style| `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"`, `"group"` |   ""  |No
| `style`                             | The name of the style template to load and use to populate this element. The style template's type should match the type specified by the `"element"` tag| `std::string`           | None |   ""  |No
| `position_x`                             | The offset along the x-axis | `int`           | None | `0` | Yes
| `position_y`                             | The offset along the y-axis | `int`           | None | `0` | Yes
| `offset_type`                             | The gap between text characters | `std::string`           | `"pixel"`, `"percentage"` | `"pixel"` | Yes
| `filepath`                             | Texture filepath. If specified, atlas dimensions also must be included. | `std::string`           | None | `""` | Yes
| `label`                             | The label child. Only applies if `is_button` is set to `true` | `std:;array`           | None | N/A | No



```
//Example JSON layout for loading a checkbox
{
  "type": "checkbox",
  "tag": "entityName",
  "style": "styleName",
  "filePath": "res://texture.png",
  "position_x": 0,
  "position_y": 0,
  "offset_type": "pixel",
  "label": {
    "type": "icon",
    "tag": "entityName",
    "style": "checkboxIcon",
    "filePath": "res://atlasTextures.png",
    "id": 77,
    "atlas_rows": 11,
    "atlas_columns": 11,
    "position_x": 0,
    "position_y": 0,
    "offset_type": "pixel"
  }
}
```
---
### Group:
Groups are JSON only layout tags that systematically offset the position of an element based on a given amount. The tag was intended to make it quicker for developers to layout aligned elements (without having to calculate the offsets manual). The rules outlined for the group are populated into `FlowData` and used when calculating an element's position offset. Only the direct children of a group will be affected by that group's `FlowData`.

| Key   | What it's for                                | Value type | Value range  | Default Value | Optional?
|-----------------------------------------------|---------------------------------------------|-------|--------|------|----|
| `type`                             | The type of element to be loaded. The type specified should match the element type of its assigned style| `std::string`           | `"image"`, `"text"`, `"icon"`, `"checkbox"`, `"group"` |   ""  |No
| `position_x`                             | The amount to offset the group's starting position along the x-axis | `int`           | None | `0` | Yes
| `position_y`                             | The amount to offset the group's starting position along the y-axis | `int`           | None | `0` | Yes
| `vert_flow`                             | The vertical spacing between group elements | `int`           | None | `0` | Yes
| `horz_flow`                             | The horizontal spacing between group elements | `int`           | None | `0` | Yes



```
//Example JSON layout for detailing a group
{
    "type": "group",
    "vert_flow": 0,
    "horz_flow": 0,
    "offset_x": 0,
    "offset_y": 0,
    "children": [
    {...}
    ]
}
```
<br>

# Icon Translator:

## Functions<br>

| public class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| static void SetControllerType(const ControllerType type) | Sets the current controller the translator should attempt to run for
| static std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton> GetLabelFromButtonType(const ButtonTypes type) | Returns the PEngine input label (button input) assigned to the given button type
| static int GetIDFromButtonLabel(const std::variant<Input::GamepadButton, Input::KeyboardKey, Input::MouseButton> label) | Returns the ID of the icon representing/visualising the given label
| static std::string GetAtlas() | Returns the shared pointer reference to the current atlas texture being used
| static glm::ivec2 GetAtlasDimensions() | Returns the amount of rows and columns in the current texture atlas
| static void AddControllerData(const ControllerType type, const ControllerInputData& data) | Adds the given data to the list of supported controllers
| static ButtonTypes ConvertStringToButtonType(const std::string& string) | Returns a button type based on the given string
| static bool Init() | Initalises Singleton
| static void Destroy() | Destroys Singleton


| private class definitions   | what it does                               
|-----------------------------------------------|---------------------------------------------|
| static IconTranslator* GetInstance() | Returns the current singleton instance
| IconTranslator() | Constructor. Not in use. Use `Init()` instead
| ~~IconTranslator() | Destructor. Not in use. Use `Destroy()` instead

<br>

## Variables<br>
| private variable definitions   | what it does                                | Default Value |
|-----------------------------------------------|---------------------------------------------|---------------|
| std::unordered_map<std::string, std::variant<ImageTemplate, TextTemplate, IconTemplate>>        | Holds a list of deserialised style templates used to populate parameters for deserialised UI elements        | \{}            |
| ControllerType m_controllerType        | States the type of the current connected controlller (or keyboard)        | ControllerType::KEYBOARD            |

<br>
<br>

# Samples<br>
To set the currnent controller data to load, use `SetControllerType(const ControllerType type)`.
```
IconTranslator::SetControllerType(IconTranslator::ControllerType::KEYBOARD)
```
Setting up controller translation data:
```
IconTranslator::ControllerInputData controllerData = IconTranslator::ControllerInputData();

controllerData.atlas = "res://atlasTexture.png";
controllerData.atlasDimensions = { 1,1 };

//creating relationships between a `ButtonType` and the button label it represents
controllerData.iconAssignments[BUTTON_CONFIRM] = Input::KEY_A;
controllerData.iconAssignments[BUTTON_CANCEL] = Input::KEY_B;
controllerData.iconAssignments[BUTTON_LEFT] = Input::KEY_C;
controllerData.iconAssignments[BUTTON_RIGHT] = Input::KEY_D;
controllerData.iconAssignments[BUTTON_EXIT] = Input::KEY_E;

//creating relationships between a button label and the ID of the icon in it's atlas texture
controllerData.iconIds[Input::KEY_A] = 0;
controllerData.iconIds[Input::KEY_B] = 1;
controllerData.iconIds[Input::KEY_C] = 2;
controllerData.iconIds[Input::KEY_D] = 3;
controllerData.iconIds[Input::KEY_E] = 4;

//Adds the populated data to the translator to confirm support
//if the `ControllerType` already has controllerData assigned to it, it is replaced with the newly given data
IconTranslator::AddControllerData(IconTranslator::ControllerType::KEYBOARD, controllerData);
```
Accepted button label types are `Input::KeyboardKey`, `Input::MouseButton`, and `Input::GamepadButton`

`Input::IsControlPressed()` or `Input::IsControlHeld()` must be used if attempting to get the interactivity state of a `ButtonType`.
```
if (Input::IsControlPressed(IconTranslator::GetLabelFromButtonType(BUTTON_CONFIRM)))
{
    LOG_SUCCESS("The assigned confirm button has been clicked!");
}
```

To recieve the Icon ID of the a `ButtonType`
```
//Receive `ButtonType` -> Convert it to button label -> Convert it to an ID
IconTranslator::GetIDFromButtonLabel(IconTranslator::GetLabelFromButtonType(type))
```
# Macros

| Macro name  |     definition               | what it does                            |             
|--------------------|------------------------------|-----------------------------------------|
| VEC3_ZERO | glm::vec3(0,0,0)   | Shortcut to create a zero-d vector 3|
| VEC2_ZERO | glm::vec2(0,0)   | Shortcut to create a zero-d vector 2 |
| DEFAULT_TEXTURE | "res://textures/MissingTexture.png"   | Filepath to the texture that should be used as a fallback to show a faulty texture |

# Revisions/Updates
#.0.0 New UI Element | 0.#.0 UI Element Major Refactor, Improvement or Feature Addition | 0.0.# UI Element Minor Refactor or Bug Fix

| Revision								  | Description & Rationale				              |
|-----------------------------------------|---------------------------------------------------|
| [09.03.2026] **Version 0.1.0**      | Built a skeleton for a basic UI component. Said component will act as a virtual parent to manage shared behaviours between UI elements. Due to requiring alternate operations (as they are in a different realm of space and thus use different things, such as a Cartesian coordinate system), the `UIElement` class will serve as a customised version of the base component class, a practice seen in commercial engines such as Unity [^1] and Godot [^7]. <br>An experimental button class was also created, allowing a visual texture to be set and an update function constantly checking for a click event. An event hook was used as the method to trigger `OnClick()` events [^10]. However, this will need to be replaced as event hooks are not supported by Linux due to being a Windows OS feature [^11].<br>
| [09.03.2026] **Version 0.2.0**      | `UIElement` was changed to inherit from `Entity`. As demonstrated by Unity [^1], it was decided that UI elements will be archetypes; entity children of `UI Element` that pre-populate with a set of needed components to create a basic, functioning UI Element. This will reduce setup requirements and the possibility of unexpected behaviours that arise from faulty setups. <br> Said elements also now store a reference to their transform components, along with being given the ability to set their absolute position in UI space (via their transform). <br> `Canvas` was also added as another child of `UIElement`, and given a sprite renderer component to draw desired canvas backgrounds. `Button` was changed to inherit from `UIElement` and given a function to check for mouse hovering interactivity. While interactivity has not been coded, a `CheckMouseHovering()` function has been created to change/trigger button states accordingly.
| [09.03.2026] **Version 0.3.0**      | `Canvas` and `Button` elements have been given an `Init()` function that allows them to populate their references to their `Transform` and `SpriteRenderer` components. Inspired by the Unity GUI components of the same name, both elements were given the ability to render images to allow developers a way to visualise the element's area of effect (either intentionally or for debugging purposes) [^1]. <br><br> An `Image` entity class - inheriting from `UIElement` - was created to facilitate managing and rendering images to the screen. Along with providing the `DEFAULT_TEXTURE` macro, a new temporary texture was provided. Functionality to set a texture for the image's `SpriteRenderer` to render was also introduced.
| [12.03.2026] **Version 0.4.0**      | After further review of Unity's GUI methods [^1] and a discussion with other PEngine developers, `UIElement` was changed to inherit from `Component` to fall in line with PEngine's intended architecture. The stored reference to `SpriteRenderer` was removed as not all UI elements would need a sprite renderer, making it redundant to include in a base class. In future, references to a `SpriteRenderer` will be added when needed. The reference was instead replaced with a reference to `Renderable`, which contains the render data the element needs to allow its generator to draw the element to the screen. Generators have been provided by Cassette to render basic UI elements - such as Sprites and Text - to the screen, allowing for proper UI testing.<br><br>`TextComponent` was created to manage and customise text rendered to a screen. Text elements can currently customise their kerning and line spacing, an industry standard behaviour seen in various software such as commercial engines [^1] and the Adobe Suite [^13]. Text elements can finalise their changes and generate a `Mesh` to render to the screen by calling `SetText()`. This prompts their `TextGenerator` to reset and regenerate the current `Mesh` being rendered. `TextGenerator` will be initalised when `Start()` is called on component initialisation.<br><br>`TextComponent` can change the colour of the rendered text by changing the RGB value supplied to the `TextGenerator` during the `SetText()` call.  Constants were provided with standard RGB colour combinations (white, black, red, blue, green, orange, yellow, purple, pink and grey) seen in commercial engines and software such as Unity [^1], Godot [^7] and the Adobe Suite [^13]
| [12.03.2026] **Version 0.5.0**      | `TextComponent` was refactored based on the demo `TextComponent` used by Casette to showcase the `TextGenerator`. Colour constants were replaced with a `Colour` enum. `GetColourRGB(Colour colour)` was also introduced to return an RGB value for the given `Colour` enum. A case can be made that the new implementation produces more maintenance overhead since it needs to maintain a converter function. However, this was justified due to the improvements in readability. Enums can strengthen the perceived relationship between colour values, helping to explicitly state the limited set of possible, pre-defined default values. Furthermore, it provides semantic type checking to further help debugging methods, especially if the enum is declared as an `Enum Class`. Constants - being unchangeable values - can be interacted with almost freely, while enums can be limited to interacting with members of their own type; reducing the potential for logic errors. [^14]
| [12.03.2026] **Version 1.0.0**      | Inspired by Unity's `RectTransform` [^1] and Godot's [^7] `Control` nodes, `BoxTransformComponent` was created to manage UI element transforms in UI space. The templated component is set to function as a layout component facilitating UI element alignment, anchoring and positioning. `BoxTransformComponent` has now become a mandatory component added to every UI element, as this allows them to be positioned in UI space. As a result, `UIElement`'s reference to `Transform` was replaced with a reference to its entity's current `BoxTransformComponent` instance. `SetBoxAlignment(BoxAlignmentVertical verticalAlignment = BoxAlignmentVertical::ALIGN_MIDDLE, BoxAlignmentHorizontal horizontalAlignment = BoxAlignmentHorizontal::ALIGN_CENTER)` was also introduced to set the element's current alignment properties. <br><br>`TextComponent` was given a special function `SetTextAlignmentType(TextGenerator::TextAlign alignment = TextGenerator::ALIGN_LEFT)` to set the element's horizontal alignment function. This ensures that aligned text anchors itself to the specified side of the box, matching behaviours seen in text rendering amongst industry software such as Unity [^1] and the Adobe Suite [^13]. Failure to do so would lead to confusing behaviours such as text rendering from right-to-left while being centre aligned, giving the appearance that it's poorly offset.<br><br>`Textcomponent` can also now set its bold and italic status via `SetAppearance(const bool italic, const bool bold, const Colour colour, const glm::ivec2 characterSpacing)` and its overload. The implementation of `Draw()` means that a functional text element can now be rendered to the screen. 
| [12.03.2026] **Version 1.0.1**      | Word wrapping was templated [^15], an industry standard feature that attempts to confine text to an area, enforcing line breaks to maintain the bounds' shape. To dictate the bounds set by `CalculateWordWrap()`, `BoxTransformComponent` can now return its dimensions via `GetDimensions()`.
| [12.03.2026] **Version 1.0.2**      | `TextComponent` was refactored to correspond with the updates made to the various generators and draw functions in the `ui_rendering.h` classes.
| [16.03.2026] **Version 1.1.0**      | The in-progress memoisation algorithm for word-wrap was scrapped due to time concerns. Instead, a naive-but-functioning greedy algorithm approach was used. A template for `OutlineComponent` was created to facilitate the creation of outlines for the target `Mesh` assigned to it. The functionality of the component was inspired by the Unity component of the same name [^1]. However, talks with Cassette revealed that the feature cannot be done with the current setup of the rendering backend. A backup algorithm has been conceptualised to control the scale of an enlarged
| [16.03.2026] **Version 1.2.0**      | `TextComponent` can now be horizontally aligned - albeit slightly imprecisely - to a `BoxTransformComponent`. 
| [16.03.2026] **Version 1.3.0**      | Text can now be horizontally and vertically aligned to a `BoxTransformComponent`. `BoxHorizontalAlignment::ALIGN_DEFAULT` and `BoxVerticalAlignment::ALIGN_DEFAULT` enums were introduce to allow developers to call and specify alignment/anchor functions to use the current alignment settings without having to remember them.
| [16.03.2026] **Version 1.4.0**      | `CalculateWordWrap()` now no longer ignores new lines to maintain paragraph layouts. A delimiter check enables hard wrapping[^16] by splitting the text body into a vector of paragraphs. `CalculateWrapCost()` runs for each paragraph, ensuring the external layout is still maintained. <br><br>Vertical alignment no longer causes bottom alignment to go outside of the box (all text is now attempted to be contained inside the box). However, it is still non-functional for word-wrapped text.
| [16.03.2026] **Version 1.4.1**      | Non-wrapped text does not cut off the screen when placed vertically aligned to the bottom of the screen. However, the bounds used by `CalculateWordWrap()` are currently doubled to the rendering process used for VR support. As a result, `CalculateWordWrap()` halves the size of the bounds used. This allows it to fall in line with the scale the rest of the toolkit is using, providing more consistent results.
| [19.03.2026] **Version 2.0.0**      | `ImageComponent` was created to manage and customise images rendered to the scene. Image elements set their textures via a filepath or an overload accepting a shared pointer reference. Basic standard features [^1],[^7],[^13], such as being able to set the element's absolute position and the image's size, have also been implemented. Image elements can finalise their changes and generate a `Mesh` to render to the screen by calling `SetImage()`. This prompts their `ImageGenerator` to reset and regenerate the current `Mesh` being rendered. `ImageGenerator` will be initialised when `Start()` is called on component initialisation. `Draw()` has also been overridden to include a custom call to render the contents stored in the `ImageGenerator`. `UIElement` has also been given the ability to store a `UniformBuffer`. This stores object-specific transforms to adhere to the new `ui_renderering` refactor. <br><br>Generators are responsible for rendering UI elements to the screen, and so are vital aspects of the component. As a result, generator setups in all UI elements now return a `LOG_ERROR` if they fail to initialise. Failure to initialise the generator will force the element to call auto-disable itself via `Disable()`. <br><br>Default macros `VEC3_ZERO` and `VEC2_ZERO` were introduced as shortcuts for initialising a zero-ed `glm::vec2` or `glm::vec3` variable. `UIStart()` was added as a virtual child class that is called by `UIElement` after it finishes its `Start()` call. This allows all UI elements to be constructed with base features - such as instantiating and populating a reference to their partner `BoxTransformComponent` - before each element runs its specific setup routine. `UIUpdate()` was supplied for the same reason. This behaviour mimics the `base` keyword found in C#, which allows developers to call the parent version of a polymorphised method [^17].
| [19.03.2026] **Version 2.1.0**      | Fitting with `TextComponent`, `ImageComponet` can now be aligned and snapped to horizontal and vertical canvas anchors.
| [19.03.2026] **Version 2.1.1**      | To provide more flexibility with the `BoxTransformComponent` layout system, `SetAnchor()` was introduced to allow elements to change their anchor without immediately snapping to it. This is in preparation for screen-resizing events, which will aim to reposition or offset UI elements based on their anchors [^1],[^7].
| [23.03.2026] **Version 2.1.2**      | Refactored toolkit and added destructors to all UI element classes to match standard practices [^18] and PEngine codebase requirements.
| [23.03.2026] **Version 2.1.3**      | As UI space uses a Cartesian coordinate system, elements are aligned via the edges of the grid instead of the space within the pixels [^19]. As a result, rather than trying to match the aligned corner, `SnapToAnchor()` will align an element matching the corner with its centre. This causes at least half of the element's content to lie out of bounds. Standard behaviour expects an aligned corner to match the edges of its bounding box [^1]. As a result, `CalculateAlignedPosition()` was introduced to offset an element's position - and align its corners/centre - based on the size of the content given.
| [23.03.2026] **Version 3.0.0**      | `Button` - deriving from `Entity` - was refactored and re-templated into `ButtomComponent` - deriving from `UIElement` - to adhere to the new standards and design of the UI toolkit. Inspired by Unity's button component, `ButtonComponent` was stripped down to only include functions that would handle its interactive capability [^1]. This allows the component to be more flexible, as now an element can potentially be turned into a button so long as it has the `ButtonComponent` attached. <br><br>Furthermore, this better adheres to ECS design principles. PEngine does not make use of traditional ECS components; instead using a Unity-style system where components include functionality as well as data. However, design standards attempt to keep the core spirit of an ECS, maintaining that components be isolated, single-featured modules. This is for various reasons, including increased flexibility, a more robust toolkit, and easier maintenance due to fewer dependencies. In regard to `ButtonComponent`, this means ensuring that it only handles a button's interactivity, offloading the responsibility of its visuals and positioning to another element. <br><br>Combining `ButtonComponent` with image rendering capabilities can lead to duplicated and conflicting code. It will also reduce its robustness, as it means that button components cannot be added to other elements without having to deal with edge cases arising from conflicting code.<br><br>Button elements are now intended to be Image elements with an extra component that handles `OnClick()` events [^1]. As a result, the reference to `SpriteRenderer` in `ButtonComponent` was replaced with a reference to a target image [^1]. This is the `ImageComponent` used to render the button's visuals. Providing a target image is mandatory as - for better UX - the area of effect used to accept a button click is determined by the target image's size. This helps to provide consistent visual feedback to players and developers. Should developers want a transparent button, a transparent texture should be supplied.<br><br>With reference to other commercial engines [^1], [^7], additional states such as `m_isClicked`, `m_isInteractable` and `m_isHoveredOver` were introduced to provide more information on the state of the button's interactivity. This is in preparation for UX additions such as colour state transitions and disabling interactivity. `Update()` was changed to use a simple 2D point-to-box collision check to determine if the button was being hovered over, updating the button's state accordingly. The position of the box used in the collision check is also determined by the target image's position. The current structure of PEngine's ECS means an entity can only contain 1 instance of a component. A UI element is simply an entity with components taken from the UI toolkit. The type of UI element the entity becomes depends on the component attached to it. This means hybrid and custom UI elements can be created at the developer's request - as is the nature of an ECS. Therefore, it's intended for all toolkit components added to a UI element to share the same `BoxTransformationComponent`. This allows them to access the same transform data, providing consistent, harmonious results that cement the appearance and functionality of a UI element. Should a component need to use a unique `BoxTransformComponent`, its recommended to add it to a new UI element entity.
| [23.03.2026] **Version 3.0.1**      | As `Input::GetMousePosition()` returns the mouse's position in screen co-ordinates, `ConvertScreenToCart()' was created to convert this position into cartesian co-ordinates so that they can be used in the point-to-box collision check. Should the check return true, `m_isHoveredOver' is set to true. For a button to be clicked (and `m_isClicked' to be true), a button must be `m_isHoveredOver` and `Input::IsMousePressed()' must return true for a left mouse button click (as it implies the player is attempting to click on the button).<br>Instead of directly trying to raise an event, `__raise OnClick()` has instead been encased in `TriggerClickEvent()`, a practice seen in engines such as Godot[^7]. This allows a button's `OnClick()` event - and the state changes that follow it - to be called externally if needed.
| [23.03.2026] **Version 3.1.0**      | Part of creating a cohesive UI element with a button component means allowing the component to change the target's properties to reflect the button's current state. However, to prevent dependencies from forming (due to the need to access different attributes), `ColourState` enums were introduced to represent an element's current interactive state. This would prevent buttons from needing access to a target image's internal properties. Instead, `Update()` is now intended to change the `ColourState` of its target image depending on the state of the button. How the target image decides to respond to the new state will depend on the parameters it assigns to the current state. This helps to maintain the level seperation between target image rendering and button interactivity management. Inspired by Unity's `ColourTint` target image transition, and to reduce scope to ensure a quality outcome, `ColourState` is intended to only change the target image's colour. After reviewing the default states supplied by Unity [^1] and [^2], it was determined that the standard, expected states to support were `DEFAULT`, `ACTIVE`, `HOVERED`, and `DEACTIVATED`, which cover the majority of a button's uses.<br><br>State relationships are stored in a `std::map<ColourState, glm::vec3>` where the key is a `ColourState`, and the value is a `glm::vec3` colour value. Various utility functions to set, add, and update states were also created. No function to remove a state has been supplied because it is mandatory to have all 4 states. This is because `ButtonComponent::Update()` references these states, meaning unexpected behaviour can arise if developers remove them. This thought process is also demonstrated by Unity. Similarly to the current implementation, developers are asked to set/leave a colour state value to be the same colour as the `DEFAULT` state if they do not want a transition to occur for that state.
| [23.03.2026] **Version 3.1.1**      | `UIElement::UIStart()` now preloads all `ColourState` enums. `ApplyStateColour()` was introduced to apply the current colour state settings to the correct generator. `TextGenerator` sets a direct RGB colour set to a scale of 0-1 (with (1,1,1) being `WHITE` and (0,0,0) being `BLACK`). However, `ImageGenerator` sets an HSV filter. Developers should keep this in mind when setting the `glm::fvec3` value assigned to the colour state. 
| [25.03.2026] **Version 3.2.0**      | `ConvertScreenToCart(const glm::ivec2 screenCoOrds)` was refactored to provide a more accurate conversion for consistent, working button hovering recognition. Amongst calculation alterations, this included halving the size of the area of effect. Seen in similar situations, such as the `CalculateWordWrap()` calculations, the area of effect needs to be halved due to the rendering process being influenced by VR porting code (and thus artifically doubling the viewport size).
| [25.03.2026] **Version 3.2.1**      | The point-to-box collision check has been refactored to respect image resizing. The area of effect now scales with the size of the target image.
| [26.03.2026] **Version 3.2.2**      | Calls to `SetAnchor()` will no longer reset the position of the axis not being snapped to. E.g. an `ImageComponent` at (100, 100) snapped to `(CENTER, BOTTOM)` will now have a position of `{100, [-RenderServerWidth / 2]}` instead of `{0, [-RenderServerWidth / 2]}`
| [26.03.2026] **Version 3.2.3**      | A new `RenderServerEvent` enum type was created for render server-based events being dispatched and instantiated. Such events will hand canvas responses to things such as the game window resizing, and other events that require the canvas and its UI elements to be responsive to the game's rendering state. In preparation for constructing the `RespositionUI()` callback, an ex-developer on Le Mans Ultimate suggested a rehaul of the current positioning system. The current system worked on absolute positioning, which did not scale well with children or canvas resizing. This is because there was no explained relationship between their position and their anchors. As a result, an offset positioning system was suggested. This would have the UI element's position be calculated as an offset from its anchor. This is dramtically simplifies element positioning and repositioning by using a column system. UI elements would be split into 3 panels - left, middle, and right - and their position would be dictated as an offset from the centre, left or right of the respective column. This simplifies repositioning logic as it means that the elements in the centre column will not be moved, while elements in the left column will all be translated a set distance to the left as the column snaps to the left side of the screen. And vice versa for the right column. As a result, the aspect ratios of UI elements are kept the same as their column's aspect ratio does not change. Instead, the panels are equally spaced out, maintaining the canvas's layout at any aspect ratio[^21]. This change will increase the robustness of the UI toolkit while allowing it to support endless aspect ratios - across different screens and handhelds - with developers needing to make little to no changes to the UI[^22].
| [26.03.2026] **Version 3.3.0**      | `ImageComponent` now successfully respond to aspect ratio changes, following the principles of the suggested offset and column positioning system. There are some known inconsistencies with `TextComponent` repositioning due to the custom alignment needing to be done to calculate the element's position. Because the exact width of the `TextComponent` content cannot be determined, its estimates can produce undefined or imprecise behaviour such as clipping slightly offscreen.
| [26.03.2026] **Version 3.3.1**      | `CalculateWordWrap()` was refactored to ensure the final line of a word-wrapped paragraph was being rendered. Previous iterations had the function exit before the final line was added because there were no more full-text lines to be created. An additional check has been included to watch for leftover text lines that still need to be added.
| [13.04.2026] **Version 3.4.0**      | After another talk with a developer from Le Mans Ultimate, it was decided to introduce the option of "percentage-based offsets", which allows for a UI element's offset to be a defined percentage of the canvas's width or length. This feature is inspired by the CSS type of the same name [^23], which is used to create fluid layouts that expand or contract to make full use of the space given. An uncommon but requested feature in commercial game engines [^25].<br><br>While this can be used to maintain the perception of layouts, allowing them to scale with resolutions and respond better to different aspect ratios [^24]. However, its unpredictable positioning means it can create unexpected layouts that can lead to undefined behaviours, especially when combined with other dynamic properties such as element scale resizing. This can include things such as child elements spilling out of parent containers if the child has pixel dimensions (due to the possibility of the parent's changing percentage dimensions causing it to become smaller than the child). In the same vein, percentage offsets can break layouts by adding too much space between elements at larger aspect ratios [^21]. <br><br> Regardless, percentage offsets are a useful feature to have, especially when templating element positions (where precise positions are not the top priority), or attempting to evenly space out elements. However, it is recommended to combine the use of pixel and percentage positioning [^24]. 
| [13.04.2026] **Version 3.4.1**      | `PositionType` enums have been introduced to state the type of offset being applied to form a UI element's position. Functions that used to manage absolute positioning - such as `SetPosition()` - have been deprecated or refactored to work with the new positioning system. It is no longer recommended to attempt to set an element's absolute position. Because position calculations now work on an offset-based system, using absolute positions may break calculations and lead to undefined behaviour.
| [13.04.2026] **Version 3.4.2**      | `ResetPosition()` was introduced to reset position offsets back to `{0,0}`, essentially snapping an element back to its parent anchor. `m_position_pixel` and `m_position_percent` were introduced to isolate offset values. `PositionType` is used to dictate which offset value gets used to calculate the element's position when `UpdatePosition` is called. `PositionType` also dictates which offset value gets altered when `SetPosition(glm::fvec)` is called.
| [14.04.2026] **Version 3.4.3**      | Replaced non-text wrap line spacing calculations so that line spacing is now consistently applied across both layout types
| [14.04.2026] **Version 3.4.4**      | Fixed inconsistencies and miscalculations with text alignment when using the new offset systems
| [16.04.2026] **Version 3.4.5**      | As PEngine does not have an editor, it was decided that UI elements would be specified via JSON files. This will follow the current trend of loading data into the engine (since scene objects are also deserialised). Additionally, it enables quicker UI iteration, as attributes and data can be tweaked via the file (rather than modifying values in the engine and recompiling) [^26]. Some arguments against JSON deserialisation include its slow parsing times, especially on large files. However, this can normally be justified by the fact that these files will only be parsed once during engine/application setup [^27].<br><br>Nlohmann's JSON for Modern C++ library was elected to be used as the JSON parser for PEngine. `UILoader` was created to manage deserialising UI elements from JSON files. 
| [18.04.2026] **Version 4.0.0**      | Following an HTML/CSS approach, JSON deserialisation will be split into 2 parts: style loading and content loading. This was inspired by Unity's prefab system, which makes instantiating large copies of duplicate elements trivial due to storing a template that pre-populates the data of an empty object [^29]. In the same vein, CSS-like UI styles can be defined to hold common data such as alignment, dimensions and text attributes. HTML and CSS attributes were referenced when deciding what attributes could be pre-populated in styles. Any attributes that are likely to change per element (e.g., position) or affect/specify the data being loaded (such as filepaths) are specified in UI content files [^30]. This was in an attempt to streamline UI styles, as the purpose of templates is negated if a new style constantly needs to be made to adhere to the needs of each element. <br><br> `ImageTemplate` and `TextTemplate` were introduced to hold the alignment, box dimension, colour and attribute styles for their respective elements. `std::unordered_map<std::string, std::variant<ImageTemplate, TextTemplate>> m_uiStyles` is used to store the deserialised styles. `std::variant<>` was used to help streamline the loading efforts by allowing both templates to be stored in the same map. This meant additional checks, flags and variables did not need to be made in order to dictate a map of templates that should be accessed during loading [^31]. An ex-developer for Le Mans Ultimate explained that they structured their JSON file as a tree graph. Each content file represented a canvas, with the tree's children (of various levels) each being a parented UI element. This layout was adopted for the UI deserialisation due to its easy management. UI for different canvases can be worked on simultaneously via different content files, all while being voluntarily synchronised by referencing the same UI style sheet, helping UI to remain consistent across canvases. The style used for the loaded element can be identified using the `tag` keyword. However, the `element` keyword must match the `element` type under which the UI style was registered. This is because the `element` set to the style determines what template type is going to be retrieved from the map. As a result, failure to match these types can lead to a `std::bad_variant_access` (e.g. attempting to retrieve a `TextTemplate` to cast into an `ImageTemplate` and populate an `ImageComponent`).
| [18.04.2026] **Version 4.0.1**      | `LoadImage()` was templated in preparation for deserialising and populating `ImageComponent`s. This includes adding `LOG_WARNING()` calls to deserialisation attempts. Developers will be warned of bad deserialisation attempts if the value being deserialised is not valid/in the expected format (e.g. element children are not in an array, or if a value type is incorrect, such as a string with the `box_width_x` tag).
| [18.04.2026] **Version 4.1.0**      | `ImageComponents` can now be deserialised and populated via an `ImageTemplate` using `LoadImage()`. Content files can specify the image's `filePath`, `style`, `tag` (entity name), position and `offset_type`. Whereas `ImageTemplates` can specify the image's alignment and dimensions. Should developers want to have the image's dimensions scale to match the canvas/parent `BoxTransformCompoent`'s size, they can use the `-1` value.
| [18.04.2026] **Version 4.1.1**      | `LoadUI()` was refactored to have its content loading be separated into a `LoadElement()` function. This allows the function to be recursively called, passing in a reference to the parent's hierarchy component to ensure all levels of children are being loaded and properly parented.
| [18.04.2026] **Version 4.1.2**      | Trees with multiple children (instead of only 1 child with multiple grandchildren) can now also be recursively deserialised.
| [20.04.2026] **Version 4.2.0**      | `TextComponents` can now be deserialised and populated via an `TextTemplate` using `LoadText()`. Content files can specify the text's content, `style`, `tag` (entity name), position and `offset_type`. Whereas `TextTemplates` can specify the text's alignment, dimensions, and attributes (such as boldness and colour). After studying Unity's `TextMeshPro` implementation, it was decided that the bounding box for `TextComponent`s will use its parent's dimensions. This allows for word-wrapping and alignment to act more consistently, especially when text is left/right aligned.
| [20.04.2026] **Version 4.3.0**      | `ButtonComponents` can now be deserialised and populated. As mentioned previously, button elements were designed to be an image element with an additional `ButtonComponent` to handle interactivity. This means its deserialisation process involves loading an `ImageComponent` and then adding a button component to its entity. To ensure that there are no conflicts between the components, the `BoxTransformComponent` that is automatically added when a `ButtonComponent` is initialised (on account of it being automatically done by `UIElement`) is removed and replaced with the `BoxTransformComponent` initialised by the `ImageComponent`. This practice also extends to UI styles and content JSONs. `LoadElement()` has been given an extra check when loading images to check if the `is_button` keyword is set to `true`. This allows for the loader to deviate and call `LoadButton()` or `LoadImage()` when needed. The same is true for button labels, which Unity represents as just `TextComponent` children[^1]. `LoadButton()` now also runs a `has_label` keyword check that adds a child entity and passes it to `LoadText()` to turn it into a Text element.
| [20.04.2026] **Version 4.3.1**      | After a review of the current UI toolkit's operations, it was determined that many of the bugs and inconsistencies with the layout/alignment system were due to `BoxTransformComponent`s being a different size than the content stored inside it. Part of this was due to a misunderstanding of how Unity's `RectTransform` works. `BoxTransformComponent` was acting like a Unity `Panel`, as a `RectTransform` wrapper to layout elements. <br><br>This is a problem because panels need to be elements in order to take in the data of all of its children so that it can properly align them. However, the current `BoxTransformComponent` lacked the knowledge of the element's parents, content or children to be able to properly position itself. Additionally, being an amalgamation of Unity's `RectTransform` and `Panel` components means that it had features and calculations that were constantly competing with and overriding each other. This was apparent in `UpdatePosition()` was conflicted on whether to align the current UI element to its `BoxTransformComponent` or its visual element. <br><br>This is a problem as, depending on what the developer expects, both look like visual bugs. As a result, a review of Unity's `RectTransform` component revealed that the transform auto-sizes to fit the dimensions of its content. This helps to enforce the component's purpose as a wrapper that provides and manages positioning data. In the same vein, `BoxTransformComponents` now attempts to automatically match the size of its content. This is done by including additional calls to set the `BoxTransformComponents` `m_dimensions` when an element calls `SetSize()`.
| [22.04.2026] **Version 4.3.2**      | Part of the toolkit review revealed that `CanvasComponent` was also being treated like a panel and developed with the ability to change its size. While this did not lead to any major bugs, it provided room for unexpected behaviour as it was created with the unconscious assumption that it would always be the same size as the application screen. As identified by Unity [^1], this is the correct behaviour for canvas elements, as it maintains the integrity of UI space and provides a solid, stable ground for other UI elements. As a result, functions such as `UpdatePosition()` were refactored under the new rule that `CanvasComponent`s will also be the size of the screen. This includes things such as having UI elements whose parents are the canvas snap to screen anchors instead of trying to calculate an offset position. This is because a `CanvasComponent` - being the root parent - has the same anchors as the screen, meaning there is no need for complicated calculations, simplifying the process.
| [23.04.2026] **Version 4.3.3**      | Continued refactoring alignment algorithms. The alignment of `ImageComponents` is now more consistent and predictable due to having different logic for elements that are 1st-generation children of canvases, and children of other UI elements.
| [23.04.2026] **Version 4.3.4**      | As a UX feature, offset rules were filled for bottom or right alignment in order to prevent content from going offscreen. This means that if `5` was specified, a right-bottom aligned object would move {-5, -5,} units instead of going offscreen by moving {5, 5} units. While well-intentioned, this goes against industry standard behaviours and can confuse new developers if it suddenly happens without their knowledge. As a result, the feature was removed, and the standard offset behaviour was applied.
| [25.04.2026] **Version 4.4.0**      | `TextComponent` can now specify text size, a standard basic feature seen in any text processor [^1], [^2], [^13]. To prevent text size from being arbitrary, the size given is a percentage of the text's original size (which is quite big). `TextGenerator` was altered to accept a font size, which is converted to a `glm::fvec2` and scales the size of the mesh being rendered.
| [25.04.2026] **Version 4.5.0**      | `CanvasComponent` can now toggle the visibility of all its UI elements via `SetUIVisibility(const bool visible)`. This is an important, standard feature [^1], [^7] as it means that various canvases can be shown in a game without having to place them all on different scenes. Not having to switch scenes to toggle their visibility is more performant and easier to manage as it reduces the complexity of the game project's layout. Furthermore, it makes it easier to tie a canvas's visibility to things like events, as other objects in a scene are not being reset or altered due to having to change scenes.
| [28.04.2026] **Version 4.5.1**      | `ResetTargetImage()` was added to `ButtonComponent` to ensure the target image can be properly overwritten. It seems that attempts failed to do so because the shared pointer being passed as an argument was treating it as gaining a new owner, meaning the reference wasn't being properly set, and the texture was deleted. This is not a good way to use smart pointers, as it relies on the assumption that nothing else has ownership of the `ImageComponent` attempting to be deleted. <br><br>While this may be true in theory (when reviewing the toolkit's design), the fact that until now, most references were being passed as shared pointers means there is a possibility that this assumption may be incorrect. Unbeknownst to the developer, the reference to the original target image would be overriden, but - if the target image is being referenced by something else - it won't be deleted. This results in a memory leak if the developers aren't able to identify what else owns the object, or where the acting owner now lies [^32].
| [28.04.2026] **Version 5.0.0**      | `IconComponent` was created as a child of `ImageComponent`. While icons could be rendered as image elements, Cassette created an `IconAtlasGenerator` to render icons using an atlas texture. Due to the normally small size of icons, it's more efficient to render them as sections of an atlas, a formatted texture with a grid of icons combined into 1 texture. As a result, Icon elements should be reserved for miniature visual elements such as menu hints and status symbols. Being a child of `ImageComponent`, it has most of the same functionality as an Image element. The only difference is the call to its own generator, as well as extra texture information needing to be specified. Icon element deserialisation was also added.
| [30.04.2026] **Version 6.0.0**      | While not a core feature, checkboxes are also an important UI element due to their ability to communicate the binary state of an option. In reality - and as demonstrated by Unity's [^1] and Godot's [^7] documentation - checkboxes are square buttons that can toggle their image label. This makes them simple to build and quick to test with the limited amount of time left in the project's time budget. As a result, `CheckboxComponent` was made a child of `ButtonComponent`, with `ButtonComponent` being refactored to protect and privatise some content accordingly. However, as an image label is standard with checkboxes, the label reference was changed to an `IconComponent`. An icon element was chosen to be a label over an image due to the checkbox's likely small size when used in-game. 
| [30.04.2026] **Version 6.1.0**      | When asking for guidance on creating a `PanelComponent` an ex-developer on Le Mans Ultimate advised against creating such a component. He highlighted issues with layout systems where their complexity and development time did not seem like a good tradeoff when compared to their use case. He identified that - especially with the near-depleted time budget I had left on finalising the toolkit - JSON groupings may be a better fit. <br><br> `Groups` would function similarly to panels in that they would handle the positioning of their child elements by algorithmically applying an offset. However, it's limited in its functionality in that, being a JSON-only feature, it cannot reliably position or align elements, only offset them. However, for my intended use case - automatically positioning a group of elements with equal spacing - the concept of a group worked fine. This was in the interest of UX, as developing the demo revealed how slow and prone to error the manual process of laying out elements was. Using groups, developers only need to specify the offset and `LoadElement()` - which has been refactored - will now automatically apply the same offset to all of the `group`s children, allowing them all to be equally spaced out. <br><br>`FlowData` was created to hold the group offset data and new element start positions.
| [30.04.2026] **Version 6.2.0**      | `IconComponent` can now be deserialised from JSON files using `LoadIcon()`. While they work similarly to `ImageComponents`, they require enough unique information (such as atlas textures and atlas dimensions) to require a different template. As a result, the `m_uiStyles` map has been expanded to accept `IconTemplate`s.
| [30.04.2026] **Version 6.3.0**      | `CheckboxComponent` can now be deserialised from JSON files using `LoadCheckbox()`. Similar to `LoadButton()`, this call is comprised of running `LoadImage()` and then - mandatorily - running `LoadIcon()` to instantiate a label. `CheckboxComponent` was also given a `bool m_isOn` variable that records the current state of the checkbox. 
| [07.05.2026] **Version 6.3.1**      | The condition for `LOG_WARNING()` messages generated by `UILoader()` was altered to reduce message spam. The logger was currently being spammed with warnings due to optional tags being registered as invalid (because they were missing). As a result, `.contains()` is now run to check if the desired tag actually exists. If so, `LOG_WARNING()` is only logged if the existing tag does not have the correct value type.
| [07.05.2026] **Version 6.3.2**      | Refactored `CalculateWrapCost()` to fix a visual bug where the first 2 words of a paragraph were missing the space between them. This was due to an if check in the function that attempted to remove the space from the first analysed word to prevent said space from affecting the width count (by making the word seem bigger than it is). Additionally, `CalculateWrapCost()` now trunacates textlines using  `" " + splitWordArray[currentWord]` instead of `splitWordArray[currentWord] + " "`.
| [08.05.2026] **Version 6.4.0**      | During demonstrations, concerns were raised that keyboard control icons were showing while on the Steam Deck. Because there was no way to specify what atlas of icons to load and use for menu hints, an `IconTranslator` class was created. The concept was inspired by Gordon's `ControllerImage` library [^33]. He would map controls to generic button types (such as face buttons and d-pad). This way, he could have a list of translations for different controllers, meaning the library would know what icon to load based on the controller connected and the button type being called. <br><br>In the same vein, `IconTranslator` contains maps that connect a `ButtonType` to a button label (a gamepad, mouse click, or keyboard key). `ButtonType` is an abstract name for the button commands normally needed to navigate a menu (e.g. confirm, back, left, right). Controller information can be set via `ControllerInputData`, which contains atlas information for the appropriate menu hint icons. Additionally, `ControllerInputData` also includes a map of `ButtonType` and the button labels that should trigger them, as well as a map of said button labels and their icon IDs on the given atlas. This way, the entire menu input and hint display system is mapped to a specific controller type, designated by `ControllerType`. Should a developer want to load a different set of controls, `SetControllerType(const ControllerType type)` can be called to change the `ControllerInputData` currently being referenced.<br><br>Furthermore, this streamlines development by allowing input requests to reference `ButtonType` instead of a specific label. Instead of having to declare every accepted label as a catch-all for every potential controller type, calling `GetLabelFromButtonType` will automatically return the label for the `ButtonType` of the current controller. For example, attempting to check `Input::IsControlPressed(ButtonType::CONFIRM)` can be the equivalent of `Input::IsGamepadPressed(GAMEPAD_A)` for if `ControlType` is set to `STEAMDECK`, and `Input::IsKeyPressed(KEY_E)` if `ControlType` is set to `KEYBOARD`. <br><br> This also helps development by centralising the translations. An alternative to the `IconTranslator` class would be to `#IFDEF` alternative control schemes if and when needed. However, this becomes hard to maintain as these changes are scattered across the codebase.|

70%+ asks for diagrams for less obvious code portions. (Use diagram for icon translator flowchart?, Set Text function and Update Position Function?)

```mermaid
graph TD;
    A-->B;
    A-->C;
    B-->D;
    C-->D;
```


## Reflective Writings

The initial conception of UI elements as archetypes was based on a misconception of how Unity's GUI instantiation works. While Unity does indeed include UI Element archetypes, the actual GUI is comprised of components. These are auto-added as dependencies to an entity, and the entity is renamed accordingly [^1]. 

As a result, `UIElement` was changed to an entity architype to a virtual component. This provides more flexibility within elements as elements can be customised by adding various UI components, rather than being hard-locked into an archetype that is tightly bound to it's component's functionality. The approach was drifting towards a standard OOP-inspired design where the element represented an inflexible, complex, multi-featured template rather than a single, isolated feature. As a result, having `UIElement` as an entity ran the risk of issues such as diamond hierarchies, as altering an element's functionality would require creating a new, unique class [^12]. This went against the principles of both ECS and PEngine's design philosophy, and was changed after discussions with other PEngine developers.

To stabilise and secure UI elements, they were instantiated and encapsulated in their own space. This was achieved by using a Canvas, an industry standard approach [^1], [^7] to managing and encapsulating UI elements. Canvases are static rects that represent an abstract space - UI space - meaning they are not affected by the current camera's position, rotation or scale [^1]. This ensures UI elements do not unintentionally change their attributes in-game as a response to the active camera, providing a consistent way to display game UI such as HUDs and options [^8]. Furthermore, using a 2D UI space allows elements to be more compatible with various 2D operations, such as mouse click registration (which is initially obtained in screen space). Inspired by the GUI standards of Unity, all elements are required to be children of a Canvas. This forces them into UI space, a representation of their child offsets within the Canvas's local space. If a UI element component is added to an entity that is not a child of a canvas, a new entity with a canvas component will be spawned in the root of the scene graph and made the parent of the new UI element entity [^1].

UI elements render using a Cartesian coordinate system as opposed to a screen coordinate system. It's not uncommon to encounter commercial UI toolkits that use screen coordinates, which anchor elements via their top-left corner. However, Cartesian co-ordinates differ by defining `{0,0}` as the centre of the given area. A Cartesian coordinate system was chosen as, by defining a UI element's centre as the centre of the Canvas, this system allows the position of UI elements to be predictable. Cartesian co-ordinates provide a grid-based co-ordinate system that ensures pixel sizes are the same length regardless of screen size or aspect ratio. This ensures UI elements aren't disproportionally scaled when ported to a different resolution. Cartesian coordinate systems also provide a sometimes faster and more accessible way to calculate UI positioning (as opposed to matrices or calculating an offset based on the screen and element's size) [^9].

Canvases also provide a convenient way to manage large groups of UI elements. In addition to the ease of use provided by the new UI space, the transformation of UI elements and changes to their visibility or interactivity can be applied en masse due to being children of a Canvas. This prevents developers from having to store and operate on multitudes of UI element references. Future improvements would see Canvases have the ability to be rendered in `Camera Space` - a fixed distance away from the camera in world space, and `World Space` - a billboard positioned in world space that interacts and moves as a 3D entity. Said improvements are common features of commercial canvases due to the increase in ways they allow game UI to be shown and interacted with[^1], [^2]. Adding alterative renderings will provide a more robust system that can be used for more dynamic UI, such as VR HUDs, parented in-game name tags (as seen in multiplayer games), and enemy status icons (as seen in games such as Breath Of The Wild). 

That being said, the toolkit could benefit from a stronger enforcement of the Cartesian coordinate system. For example, `TextComponent` positioning is inconsistent due to the struggles of not being able to have an exact count of its size and because it works on screen coordinates (requiring conversions, which made calculations unstable). This is due to the constant mixture of screen and Cartesian coordinates. Positions are calculated in Cartesian coordinates, but then the element is aligned via screen coordinates. The culprit is `CalculateAlignedPosition()` which inadvertently converts the cartesian co-ordinate to a screen co-ordinate in an attempt to get the element to align correctly (so it's corner's were touching instead of it's center).

Further improvements to the toolkit would refactor the current word-wrap approach. Currently, word wrapping is done using a naive, greedy algorithm that continues to add words to a text line, only breaking when the width of the entire text line exceeds the width of the bounding box. While this implementation works, it's inefficient due to relying on the first solution found, often leading to large gaps of negative space that could be better filled. However, during production, many attempts were made to upgrade the implementation to a dynamic programming approach. 

However, it became clear that these attempts were being driven by sunk cost fallacy instead of a genuine need for a more accurate approach. After discussions with the project lead and other PEngine developers, it was decided that the current greedy approach was lightweight and functional enough to serve as a proof of concept. This was important because the novelty of the engine meant it was not worth exhausting the allocated time budget for a feature improvement. Especially when there were still major parts of the UI toolkit yet to be started. However, proper word-wrapping is vital in text-heavy games such as RPGs. Therefore, should the engine ever progress to commercial production, it's a feature that needs to be revisited and further researched; looking into alternative, more effective approaches such as memoisation and tabulation.

To expand the versatility of the UI toolkit, Unity-styled [^1] element effects would be a strong next step. While effects such as shadows and outlines can be manually done via duplicating and altering the transforms of elements, this can be tedious to do, hard to manipulate precisely, and inefficient to do on a large scale. Standard effects include inner/outer glow, shadows, outlines, masking and bevels. During production, an `OutlineComponent` was attempted due to having the strongest use case. `OutlineComponent`s can be used for basic in-engine styling and for debugging purposes - i.e., to show the edges of a `CanvasComponent` or `BoxTransformComponent`'s area of effect. Conversations with Cassette indicated that a shader-based solution may not be possible with the current setup of the render server. <br><br>As a result, a second approach was attempted using duplicate components. The component's mesh would be duplicated and enlarged to function as the outline's border; this scale of the duplicate corresponds to the thickness of the border. While a functional approach in theory, it is not an efficient solution due to the increased amount of resources used for the duplicate elements. To mimic the look of a true outline, the duplicate mesh was intended to be filled with a single colour, being turned into a silhouette. However, further discussions with Cassette revealed that this would also not be possible. As a result, `OutlineComponent` was deprecated. While it would have benefited the toolkit greatly, it was not a core feature. Additionally, it could easily be supplemented by creating the outline yourself in an external software, which would be a requirement if you wanted stylised borders. Regardless, `OutlineComponent` is still a useful feature to have due to how quickly it can be used to make outlines to indicate things such as active UI elements. As a result, future iterations of the toolkit should look into re-implementing the component along with the rest of the suggested toolkit effects. 

An immediate suggestion would be masking, an effect that allows an element to render only what's inside a specific bounding area. Masks have a variety of uses, including allowing developers to easily crop images in the engine, reducing the need to upload multiple different crops of the same images. The actual implementation would be relatively trivial, getting Cass to expose scissor features in the graphics API. Additionally, SVG support would be a strong UX improvement as it allows HD texture resizing. This means developers will not need to supply copies of textures at multiple resolutions, nor need to hardcode a check for when to load them.

Moreover, a strong next step would be to include focus element navigation. This is also a common feature in industry-standard toolkits [^1], [^2], as it allows menus to be navigated easily with a controller. Currently, because this is not possible using the current toolkit, the Jetball demo is forced to use unique buttons for every interactive element in the canvas. While it may work for the small scale, it is not a feasible solution to large-scale projects due to the prospect of running out of buttons to assign.

Additionally, it makes for poor UX as players would have to scan for the specific button to press to interact with an element, rather than being able to specify what element they want to interact with. Furthermore, it reduces the integrity of button mappings, as buttons originally assigned to be things like back or exit buttons may be forced to become confirm buttons due to the limited amount of mappings available. Engines such as Unity solve this by creating a tree of UI elements, allowing focus events to navigate the tree and determine the current active element. As PEngine's JSON UI loading enforces a tree-like structure, this feature would not require a large refactor to add. An `ElementNavigator` would handle managing a canvas's UI elements as a linked list, adding, updating and maintaining their references to the next element of the list. This would make it easier to navigate the UI via a controller, as navigation would now constitute using `ButtonType::LEFT`, `ButtonType::RIGHT`, `ButtonType::UP`, and `ButtonType::DOWN` to traverse the linked list.

In a similar vein, `ButtonComponent` and `CheckboxComponent` should be refactored to accept a button label (either directly set or converted from a `ButtonType`) as its trigger. This improves UX by meaning developers do not have to set up their own if checks. This extends to multi-label support in `ControllerInputData`. Currently, `ButtonType` has a 1:1 relationship with button labels. This means that if a developer wants to have a combination input, they either need to code their own checks. This defeats the purpose of the `IconTranslator` as it reintroduces the problem of developers having to manually enable and disable segmented bits of controller input checks. In further regard to `ButtonComponent` an argument can be made that buttons should be able to function without a target image. Currently, all the target image does in terms of interactivity is provide the bounds for the button's area of effect. Future improvements should look to add a specific `m_size` variable to the button, and have it snap to the size of a valid target element. This means other elements, such as `TextComponent` can now be made interactable via feeding their `m_contentSize` into `m_size`, helping to further decouple `ButtonComponent` from the other components in the element entity. Additionally, it also makes it easier to have transparent buttons (by not adding any target element), which has been a complaint and request for engines such as Unity [^20]

This leads back to the problem of relying on Unity as the main inspiration for the toolkit. Basing an implementation based on pre-existing software means you inherit many of their bad design decisions along with their good decisions. Furthermore, you lack insight into the rationale behind their decisions due to the lack of in-depth/private attribute and method documentation. This can lead to implementations being incomplete as they may be missing core features to boost performance, simplify implementations, or add functionality. The same can be said about not letting users remove unused colour states. While its not a major issue, its main justification is "because Unity did it," which is bad because it leads to potential issues as described.

Referring back to colour states, inspired by Unity's transition options[^1], the concept of colour states can be extended to include changing the image texture. This would be a simple implementation, as instead of a map of colours, a map of texture filepaths will be referenced.

There are also minor toolkit improvements that need to be considered should the toolkit continue development. Icon resizing and colour augmentation would be another strong and much-needed quality of life improvement. While also being an expected basic feature, it would provide more versatility to the component. The most interesting part about building a UI toolkit was realising how most advanced UI features are just various parented images and text. For example, a button is an interactive image with an optional text child. Having these 2 core elements working makes it easy to add additional, common UI elements in the future. This includes sliders, an image with an interactable child image whose offset is turned into a percentage. And dropdowns, and an interactable image that toggles the visibility of its interactable image children. There are also unfixed bugs such as inconsistent or broken content repositioning when the screen resize event is called.

Additionally, while not specifically a UI issue, a good improvement would be to have all generators accept an RGB value for colour tint. While allowing images to alter their textures via HSV filters is useful from an options perspective, it is less predictable than a standard colour tint. This reduces the feature's UX from a developer's perspective as it becomes tedious to have to manage and test the filters for every image. This issue becomes especially apparent if developers are using a range of different textures, all with complicated graphics. Furthermore, `TextComponent` colour states should also accept an int range of `0`-`255` instead of a float range of `0.0f` - `1.0f`, as this is a standard approach when denoting RGB colours. Instead of requiring users to convert their values, conversions (`value / 255`) should happen when the new state value is being set.

Now that I better understand smart pointers and ownership, various functions need refactoring to change things such as return arguments being weak pointers. This ensures that objects are not accidently being given ownership of pointers, preventing them from being deleted. This extends to a general performance overhaul, as it has been reported that the current menus in Jetball can cause a minor drop in performance when on screen. Moreover, `UIStart()` should include an error disable check to allow components to auto-disable themselves if something goes wrong during initialisation. This can help to prevent instances of unexpected behaviour while signalling to developers that something major has gone wrong. To prevent errored elements from getting re-enabled during a call to EnableAllCanvasChildren, there should be a check to ensure the element didn't auto-disable itself due to an error. If it did, the element should remain disabled.

Additionally, a developer at Codemasters recommended not using `try-catch` statements. The developer reasoned that `try-catch` statements are inefficient in C++ and can cause performance drops if not used sparingly. This is a problem as the statement will be called for every element attempting to be deserialised (and so will likely suffer in larger projects). The original decision to wrap the `UILoader` function in a try-catch loop was inspired by the standard practice encouraged at my current place of employment: Housing Plus Group[^34]. They would wrap every function in a `try-catch` loop, outputting any caught errors to a database. Unity functions in a similar way, where non-engine-breaking bugs would be output to the console while the game was running. However, Housing Plus Group were building web applications, meaning the `try-catch` wrap was required to ensure the applications stayed live and did not break under minor or non-critical errors. They were also using Visual Basic, which played nicer with `try-catch` performance. This is the same with Unity's log outputs while the game was running. The Codemasters developer also argued that game developers would want the engine to throw an error due to an invalid deserialization attempt. The worst-case scenario is for this error to be hidden and compounded into a critical error during the released game. Additionally, they are not using an editor, meaning there is no need for a `try-catch` wrap as the game isn't being developed in a live setting.

Furthermore, a review of nlonman's JSON parse revealed that the toolkit's slow load times were due to a misunderstanding of how the parser works. Currently, it is assumed that the JSON chunk returned from loading a JSON child's `jsonData` includes only the child's content, and not the parents or siblings. However, this is not the case, as it was revealed that `jsonData` held the entire JSON file. This meant that every time a tag was checked, or accessed in functions such as `LoadImage()`, the parser would search through the entire JSON file to find the data. This is an exponentially slow process and will grow worse with larger JSON files.

---
# Final Thoughts
Overall, this was a fun but challenging project that forced me to confront my understanding of UI toolkits. It was surprising to realise just how much of a toolkit was built from the same basic foundations [^35]. This made it a lot easier to develop as time goes on, as complex elements now became nothing but fancy image and text element combinations [^35]. The main problem the toolkit had was its rigidity. It wanted to do everything, but not let the developer do anything. The common coding practice of creating highly flexible, generic modules was redundant here. The generic first drafts of many features caused them to be easy to break or produce inconsistent results (e.g. wonky positioning). This is because there was no strong mandate on how they should be used. However, standard developer behaviour meant that most UI toolkits would be used in the same way. This meant many of the edge cases I was trying to compensate for (such as resizing a game window mid-game) would not likely be met. Additionally, the lack of direction meant that many of the edge cases I was worried about were being encouraged by my toolkit design. For example, being worried about positions breaking, but allowing developers to be able to directly set the absolute position in an offset-based system.

I had to have more faith in my users, as their professional experience meant that they would not fall into the surface-level roadblocks. Additionally, any issues encountered meant they were likely doing something the toolkit never intended to support. Talks with an ex-developer for Le Mans Ultimate confirmed this, as he mentioned that the UI team would sometimes place hard limits on what developers could and could not do. Once I knew the true scope of the toolkit, things became easier to produce as I could better understand the element's intended use case.

It also allowed me to explore other avenues, such as fluid design concepts (such as using offsets instead of absolute positions), which gave me the flexibility I wanted while still having strong limits on what the system could not do. As mentioned throughout the documentation, there are many things I could improve upon. The main issues are performance and supporting some industry-standard elements such as sliders and dropdowns. While I feel that many aspects of this toolkit match industry expectations, these issues prevent the toolkit from being truly professionally viable. As a result, they'll need to be fixed before any future development can be done. Regardless, I am happy and proud of the system I produced.

## Relevant Sources
List of sources/materials used

[^1]: [https://docs.unity3d.com/Packages/com.unity.ugui@1.0/manual/index.html]
[^2]: [https://github.com/icculus/ControllerImage]
[^3]: [https://www.geeksforgeeks.org/cpp/map-vs-unordered_map-c/]
[^4]: [https://en.cppreference.com/w/cpp/memory/shared_ptr.html]
[^5]: [https://en.cppreference.com/w/cpp/memory/weak_ptr.html]
[^6]: [https://community.lemansultimate.com/index.php?threads/hud-scale-not-working.8118/page-2]
[^7]: [https://docs.godotengine.org/en/stable/tutorials/ui/index.html]
[^8]: [https://docs.ctjs.rocks/tips-n-tricks/game-and-ui-coordinates.html#translating-coordinates-from-one-space-to-another]
[^9]: [https://www.youtube.com/watch?v=pHc5jkjjpH8] mccormix - A Better 2d Game Coordinate System
[^10]: [https://learn.microsoft.com/en-us/cpp/cpp/event-handling-in-native-cpp?view=msvc-170]
[^11]: [https://stackoverflow.com/questions/4291938/c-event-hooks]
[^12]: [https://discussions.unity.com/t/what-are-the-advantages-of-ecs-separating-behavior-and-components-over-classic-unity-oop/901958/6]
[^13]: Adobe Creative Cloud (2026). [Software]
[^14]: [https://stackoverflow.com/questions/613837/enums-and-constants-which-to-use-when]
[^15]: [https://www.geeksforgeeks.org/dsa/word-wrap-problem-dp-19/]
[^16]: [https://en.wikipedia.org/wiki/Wrapping_(text)]
[^17]: [https://learn.microsoft.com/en-us/dotnet/csharp/language-reference/keywords/base]
[^18]: [https://learn.microsoft.com/en-us/cpp/cpp/destructors-cpp?view=msvc-170]
[^19]: [https://www.youtube.com/watch?v=VWzjIg9OXuM&time_continue=1&source_ve_path=NzY3NTg&embeds_referring_euri=https%3A%2F%2Fnerdyteachers.com%2F] Nerdy Teachers - Screen Coordinates
[^20]: [https://discussions.unity.com/t/unity-button-without-an-image/124905/3]
[^21]: [https://community.lemansultimate.com/index.php?threads/hud-scale-not-working.8118/page-2]
[^22]: [https://devforum.roblox.com/t/ui-positioning-for-dummies-using-anchor-points-effectively-common-mistakes-basic-layouts-more/2312197]
[^23]: [https://developer.mozilla.org/en-US/docs/Web/CSS/Reference/Values/percentage]
[^24]: [https://stackoverflow.com/questions/3630551/web-layouts-pixels-vs-percentages]
[^25]: [https://discussions.unity.com/t/any-chance-to-have-a-percentage-mode-as-opposed-to-pixels/549791/3]
[^26]: [https://www.reddit.com/r/gamedev/comments/11yk8h7/would_you_recommend_jsoncsvother_for_data_storage/]
[^27]: [https://www.reddit.com/r/godot/comments/1ceje19/whats_the_deal_with_json_stuff/]
[^28]: [https://github.com/nlohmann/json]
[^29]: [https://docs.unity3d.com/6000.4/Documentation/Manual/Prefabs.html]
[^30]: [https://testbook.com/key-differences/difference-between-html-and-css]
[^31]: [https://madhawapolkotuwa.medium.com/exploring-std-any-and-std-variant-in-modern-c-9bf1a8f812a1]
[^32]: [https://www.geeksforgeeks.org/cpp/auto_ptr-unique_ptr-shared_ptr-weak_ptr-in-cpp/]
[^33]: [https://www.youtube.com/watch?v=ba0CW0nCHQo]
[^34]: Housing Plus Group
[^35]: [https://www.youtube.com/watch?v=VSYExV7Uz-k] - 
GDC Festival of Gaming - Building a Unified Cross-Project UI Framework

>Class and document done by: Kal Ansah, a018073n@student.staffs.ac.uk | First created: 9/05/2026 Last updated: 12/05/2026.