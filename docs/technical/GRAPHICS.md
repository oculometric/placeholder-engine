<style>
    t { color: #fab52f }
    k { font-weight: inherit; color: #fb4a37 }
    f { color: #91b32a }
</style>

# <k>namespace</k>: <t>PEngine</t>; <k>structs</k>: <t>Renderable</t>, <t>SceneUniforms</t>, <t>ObjectUniforms</t>, <t>Vertex</t>; <k>enums</k>: <t>TextureType</t>; <k>classes</k>: <t>Swapchain</t>, <t>RenderPass</t>, <t>RenderServer</t>, <t>Mesh</t>, <t>Texture</t>, <t>Shader</t>, <t>Material</t>, <t>UniformBuffer</t>, <t>MeshRendererComponent</t>, <t>SpriteRendererComponent</t>, <t>CameraComponent</t>, <t>SimpleTextComponent</t>, <t>Font</t>, <t>TextGenerator</t>, <t>NineSliceGenerator</t>, <t>IconAtlasGenerator</t>, <t>ImageGenerator</t>, <t>XRServer</t>

>Section Owner: Cassette Costen, [c025180n@student.staffs.ac.uk](mailto:c025180n@student.staffs.ac.uk) | First Created: 23/04/26 Last Updated: 11/05/26.

## Overview

The graphics module provides various functionality to render, and also generate, graphical elements within the engine.

The core graphics submodule provides the `RenderServer`, along with the necessary graphics resources (`Swapchain`, `RenderPass`, `Mesh`, `Texture`, `Shader`, `Material`, `UniformBuffer`) to be able to render geometries to the screen.

The graphics component submodule provides scene component classes which allow entities within a scene to submit rendering commands. This is provided through `MeshRendererComponent`, `SpriteRendererComponent`, `CameraComponent`, and `SimpleTextComponent`, although custom components can be written which implement more advanced rendering behaviour.

The UI graphics submodule provides utilities for generating meshes and materials for rendering UI elements. This is provided by `Font`, `TextGenerator`, `NineSliceGenerator`, `IconAtlasGenerator`, and `ImageGenerator`.

Finally, the XR graphics submodule provides the `XRServer` for rendering to VR displays.

All classes are non-copyable and non-movable, as they should only ever be handled as pointers (ideally as smart pointers).

## Types

|Submodule|Types|Meaning|
|-|-|-|
|Core|<k>typedef</k> <t>GPUHandle</t>|Generic pointer type used to obscure API-specific/implementation-specific types|
|Core|<k>class</k> <t>Swapchain</t>|Encapsulates management of the window swapchain and its images which are presented to the screen|
|Core|<k>class</k> <t>RenderPass</t>|Encapsulates a GPU render pass, including the framebuffers it will render into. May be initialised as an independent render pass (i.e. for use as an offscreen render pass for post-processing), or in correspondence with a swapchain|
|Core|<k>class</k> <t>RenderServer</t>|Handles initialisation and management of the rendering environment itself|
|Core|<k>struct</k> <t>RenderServer::QueueFamilies</t>|Contains the indices of identified GPU queue families, for module-internal use|
|Core|<k>class</k> <t>Mesh</t>|Encapsulates a GPU mesh resource|
|Core|<k>struct</k> <t>Mesh::Vertex</t>|Describes a mesh vertex. Matches shader definition for vertex inputs|
|Core|<k>enum</k> <t>TextureType</t>|Enumerates supported abstract texture types|
|Core|<k>class</k> <t>Texture</t>|Encapsulates a GPU image texture resource|
|Core|<k>class</k> <t>Shader</t>|Encapsulates GPU shader module resources|
|Core|<k>class</k> <t>Material</t>|Conceptualises a surface material for rendering meshes, linking the shader modules with the rendering pipeline, uniform values, and texture bindings|
|Core|<k>class</k> <t>UniformBuffer</t>|Encapsulates uniform buffers (and texture bindings) for GPU rendering, abstracting access to bindings and buffers|
|Core|<k>struct</k> <t>Renderable</t>|Encapsulates a renderable element, consisting of a model and a surface material|
|Core|<k>struct</k> <t>SceneUniforms</t>|Mirrors the per-scene (or per-camera) uniform buffer, held in shader descriptor set 0, mostly for internal use|
|Core|<k>struct</k> <t>ObjectUniforms</t>|Mirrors the per-object (or per-instance) uniform buffer, held in shader descriptor set 1, mostly for internal use|
|Component|<k>class</k> <t>MeshRendererComponent</t>|Component class which provides mesh rendering functionality|
|Component|<k>class</k> <t>SpriteRendererComponent</t>|Component class which provides sprite rendering functionality|
|Component|<k>class</k> <t>CameraComponent</t>|Component class which handles placing a camera into the virtual environment|
|Component|<k>class</k> <t>SimpleTextComponent</t>|Component class providing basic world-space text rendering|
|UI|<k>class</k> <t>Font</t>|Conceptualises a font object, consisting of one or more texture atlases for rendering, and a managed material|
|UI|<k>class</k> <t>TextGenerator</t>|Handles creating drawable text geometry based on a font, text, and some per-text customisation parameters|
|UI|<k>enum</k> <t>TextGenerator::TextAlign</t>|Describes possible horizontal text alignment|
|UI|<k>class</k> <t>NineSliceGenerator</t>|Handles creating drawable nine-sliced box geometry for UI rendering|
|UI|<k>enum</k> <t>NineSliceGenerator::BorderFlags</t>|Defines which borders of a box should be visible, as bitflags|
|UI|<k>class</k> <t>IconAtlasGenerator</t>|Handles creating drawable icon geometry for UI rendering based on an atlas of simple images|
|UI|<k>class</k> <t>ImageGenerator</t>|Handles creating drawable geometry based on an image for UI rendering|
|XR|<k>class</k> <t>XRServer</t>|Encapsulates rendering environment management for VR/XR rendering|

## Functions

#### Public

##### Submodule: Graphics Core

|<k>class</k> <t>Swapchain</t> |Job|
|-|-|
|<k>static</k> <t>uint32_t</t> <f>GetSwapchainImageFormat</f>()|Finds and returns the preferred swapchain image format for this platform|
|<k>static</k> <t>uint32_t</t> <f>GetDepthImageFormat</f>()|Finds and returns the preferred depth texture format for this platform|
|<k>[initialiser]</k> <f>Swapchain</f>(glm::<t>u32vec2</t> extent, <t>uint32_t</t> imageCount, <t>uint32_t</t> format, <t>uint32_t</t> colourSpace)||
|<k>[initialiser]</k> <f>Swapchain</f>(glm::<t>u32vec2</t> extent)||
|<k>void</k> <f>Resize</f>(glm::<t>u32vec2</t> extent)|Re-initialises the swapchain (and subresources) at a different extent|
|<k>void</k> <f>EnableVsync</f>(<t>bool</t> enabled)|Re-initialises the swapchain (and subresources) with V-sync enabled/disabled|
|<t>bool</t> <f>GetVsync</f>()|Checks if V-sync is enabled for this swapchain|
|<t>uint32_t</t> <f>GetImageCount</f>() <k>const</k>|Queries the number of images available in the swapchain. Set after the swapchain is initialised, depends on platform and driver|
|<t>GPUHandle</t> <f>GetImageView</f>(<t>uint32_t</t> image) <k>const</k>|Fetches the image view handle which corresponds to a given image in the swapchain|
|<t>GPUHandle</t> <f>GetSwapchain</f>() <k>const</k>|Fetches the actual GPU handle of the swapchain resource|
|std::<t>pair</t>\<<t>uint32_t</t>, <t>uint32_t</t>\> <f>AcquireImageIndices</f>(<t>uint32_t</t> viewIndex)|Acquires a pair of image indices for the two XR swapchains|
|<t>GPUHandle</t> <f>GetSwapchain</f>(<t>uint32_t</t> index)|Fetches the actual GPU handle of the XR swapchain resource|
|<t>GPUHandle</t> <f>GetImage</f>(<t>uint32_t</t> index, <t>bool</t> depthSwapchain, <t>uint32_t</t> view) <k>const</k>|Fetches an image which backs the XR swapchains|
|<t>GPUHandle</t> <f>GetImageView</f>(<t>uint32_t</t> index, <t>bool</t> depthSwapchain, <t>uint32_t</t> view) <k>const</k>|Fetches the image view handle which corresponds to a given image in the XR swapchains|
|glm::<t>u32vec2</t> <f>GetExtent</f>() <k>const</k>|ets the size of the swapchain (and framebuffers) in pixels|

|<k>class</k> <t>RenderPass</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>RenderPass</f>(std::<t>shared_ptr</t>\<<t>Swapchain</t>\> swapchain)||
|<k>[initialiser]</k> <f>RenderPass</f>(glm::<t>u32vec2</t> extent)||
|<t>GPUHandle</t> <f>GetHandle</f>() <k>const</k>|Fetches the GPU render pass handle|
|std::<t>shared_ptr</t>\<<t>Texture</t>\> <f>GetImage</f>(<t>size_t</t> texture) <k>const</k>|Fetches one of the output textures written to by this render pass|
|<k>void</k> <f>Resize</f>(glm::<t>u32vec2</t> extent)|Re-initialises the render pass (and subresources) at a different extent|
|<k>void</k> <f>Begin</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which start the render pass, and binds and clears framebuffers|

|<k>class</k> <t>RenderServer</t> |Job|
|-|-|
|<k>static</k> <t>bool</t> <f>Init</f>(<k>const</k> std::<t>string</t>& splash_screen_path)|Initialises the rendering server, with control over the image displayed while the renderer is still loading|
|<k>static</k> <k>void</k> <f>Destroy</f>()|Shuts down the render server and frees all resources|
|<k>static</k> <k>void</k> <f>WaitIdle</f>()|Waits for the GPU to be idle, needed for synchronisation sometimes|
|<k>static</k> <t>GPUHandle</t> <f>GetInstance</f>()|Fetches the GPU render API instance|
|<k>static</k> std::<t>shared_ptr</t>\<<t>XRServer</t>\> <f>GetXRServer</f>()|Fetches the XR server|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Swapchain</t>\> <f>GetSwapchain</f>()|Fetches the swapchain|
|<k>static</k> <t>RenderServer</t>* <f>GetServer</f>()|Fetches the graphics server instance|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Texture</t>\> <f>GetRenderPassOutput</f>()|Fetches the colour attachment of the intermediate render pass|
|<k>static</k> <t>GPUHandle</t> <f>GetDevice</f>()|Fetches the GPU logical device|
|<k>static</k> <t>GPUHandle</t> <f>GetPhysicalDevice</f>()|Fetches the GPU physical device|
|<k>static</k> <t>QueueFamilies</t> <f>GetQueueFamilyIndices</f>()|Fetches the GPU device queue families|
|<k>static</k> <t>GPUHandle</t> <f>GetSurface</f>()|Fetches the window surface handle|
|<k>static</k> <t>uint32_t</t> <f>GetFramesInFlight</f>()|Fetches the number of concurrently renderable frames|
|<k>static</k> <t>GPUHandle</t> <f>GetGraphicsQueue</f>()|Fetches the GPU graphics queue|
|<k>static</k> <t>GPUHandle</t> <f>GetDescriptorPool</f>()|Fetches the GPU descriptor pool handle|
|<k>static</k> <t>GPUHandle</t> <f>GetSceneDescriptorSetLayout</f>()|Fetches descriptor set layout for set 0|
|<k>static</k> <t>GPUHandle</t> <f>GetObjectDescriptorSetLayout</f>()|Fetches descriptor set layout for set 1|
|<k>static</k> <t>GPUHandle</t> <f>GetCommandPool</f>()|Fetches GPU command pool handle for allocating new command buffers|
|<k>static</k> <t>GPUHandle</t> <f>GetPipelineLayout</f>()|Fetches the currently in use pipeline layout|
|<k>static</k> <k>void</k> <f>SetPipelineLayout</f>()|Sets the current pipeline layout, which will be used with subsequent draw calls|
|<k>static</k> <t>GPUHandle</t> <f>GetRenderPass</f>()|Gets the default off-screen render pass, needed for pipeline creation|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Mesh</t>\> <f>GetQuadMesh</f>()|Fetches the pre-loaded quad mesh, useful for testing and drawing full screen quads|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Shader</t>\> <f>GetTextureShader</f>()|Fetches the shader loaded for use with sprite rendering|
|<k>static</k> <t>Renderable</t> <f>GetGizmo</f>()|Fetches a renderable for drawing gizmos|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Shader</t>\> <f>GetSkyboxShader</f>()|Fetches the shader loaded for use with skybox rendering|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Mesh</t>\> <f>GetSkyboxShader</f>()|Fetches a mesh loaded for use with skybox rendering|
|<k>static</k> <t>bool</t> <f>ShouldWindowClose</f>()|Checks whether the GLFW window has had the close button pressed|
|<k>static</k> <t>GPUHandle</t> <f>GetWindow</f>()|Fetches the GLFW window handle|
|<k>static</k> glm::<t>u32vec2</t> <f>GetWindowSize</f>()|Queries the current size of the framebuffer|
|<k>static</k> <k>void</k> <f>SetWindowTitle</f>(std::<t>string</t> title)|Updates the title of the window via GLFW|
|<k>static</k> <t>bool</t> <f>GetVsyncEnabled</f>()|Checks if V-sync is enabled|
|<k>static</k> <k>void</k> <f>SetVsyncEnabled</f>(<t>bool</t> enabled)|Enables/disables V-sync|
|<k>static</k> <t>bool</t> <f>GetFullscreen</f>()|Checks if the window is fullscreen|
|<k>static</k> <k>void</k> <f>SetFullscreen</f>(<t>bool</t> enabled)|Enables/disables fullscreen|
|<k>static</k> <t>bool</t> <f>GetDrawWireframe</f>()|Checks if wireframe draw mode is enabled|
|<k>static</k> <k>void</k> <f>SetDrawWireframe</f>(<t>bool</t> wireframe)|Sets whether wireframe draw mode is enabled|
|<k>static</k> <k>void</k> <f>RenderFrame</f>()|Generates, submits, and presents a frame's worth of rendering commands|

|<k>class</k> <t>Mesh</t> |Job|
|-|-|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Mesh</t>\> <f>LoadOBJ</f>(std::<t>string</t> path)|Loads a stored mesh in Wavefront OBJ format|
|<k>[initialiser]</k> <f>Mesh</f>(std::<t>vector</t>\<<t>Vertex</t>\> vertices, std::<t>vector</t>\<<t>uint16_t</t>\> indices)||
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex)|Emits rendering commands which bind this mesh's vertex and index buffers, and causes them to be drawn|

|<k>class</k> <t>Texture</t> |Job|
|-|-|
|<k>static</k> std::<t>shared_ptr</t>\<<t>Texture</t>\> <f>LoadImage</f>(std::<t>string</t> path)|Loads a texture from the specified path, in PNG, JPG, or BMP format|
|<k>[initialiser]</k> <f>Texture</f>(std::<t>vector</t>\<glm::<t>u8vec4</t>\> data, glm::<t>u32vec2</t> extent)||
|<k>[initialiser]</k> <f>Texture</f>(glm::<t>u32vec2</t> extent, <t>TextureType</t> type)||
|<t>GPUHandle</t> <f>GetView</f>() <k>const</k>|Fetches the GPU image view allocated for this texture|
|<t>GPUHandle</t> <f>GetSampler</f>() <k>const</k>|Fetches the sampler allocated for this texture|
|glm::<t>ivec2</t> <f>GetSize</f>() <k>const</k>|Fetches the size of the texture in pixels|
|<k>void</k> <f>SetFiltering</f>(<t>bool</t> linear)|Switches the filtering mode of the sampler|
|<k>void</k> <f>SetRepeat</f>(<t>bool</t> repeat)|Switches the addressing mode of the sampler|
|<k>void</k> <f>TransitionToLayout</f>(<t>uint32_t</t> newLayout)|Used internally to switch the GPU image to be in a different layout for certain image pipeline situations|
|<k>void</k> <f>Clear</f>(<t>GPUHandle</t> commandBuffer, <t>glm::vec4</t> clearValue)|Clears the GPU image using a specified clear value|

|<k>class</k> <t>Shader</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>Shader</f>(std::<t>string</t> compiledPathBase, <t>size_t</t> uniformBufferSize, <t>size_t</t> textureBindings)||
|<t>GPUHandle</t> <f>GetDescriptorSetLayout</f>() <k>const</k>|Fetches the descriptor set layout GPU object for shader descriptor set 2|
|<t>size_t</t> <f>GetUniformBufferSize</f>() <k>const</k>|Fetches the expected size of the descriptor-set-2 uniform buffer|
|<t>GPUHandle</t> <f>CreatePipeline</f>(<t>bool</t> backfaceCull, <t>bool</t> drawWireframe, <t>bool</t> depthWriteEnable, <t>bool</t> depthTestEnable, <t>GPUHandle</t> renderPass)|Builds a GPU pipeline object from some specified parameters and internal shader modules|
|<k>void</k> <f>Bind</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which bind this shader's pipeline layout|

|<k>class</k> <t>Material</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>Material</f>(std::<t>shared_ptr</t>\<<t>Shader</t>\> shader, <t>bool</t> backfaceCull, <t>bool</t> drawWireframe, <t>bool</t> depthWriteEnable, <t>bool</t> depthTestEnable, std::<t>shared_ptr</t>\<<t>RenderPass</t>\> renderPass)||
|std::<t>shared_ptr</t>\<<t>UniformBuffer</t>\> <f>GetUniforms</f>() <k>const</k>|Returns the uniform buffer in order for the user to modify the shader parameters and texture bindings|
|<k>void</k> <f>Bind</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which bind the material uniform buffer|

|<k>class</k> <t>UniformBuffer</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>UniformBuffer</f>(<t>uint32_t</t> descriptorSetIndex, <t>GPUHandle</t> descriptorSetLayout, <t>size_t</t> uniformBufferSize)||
|<t>void</t>* <f>GetBuffer</f>()|Gets a pointer to the raw CPU-accessible uniform buffer, freely writeable by the program, although the buffer size must be respected|
|<t>size_t</t> <f>GetSize</f>() <k>const</k>|Fetches the size of the uniform buffer|
|<k>void</k> <f>SetTexture</f>(<t>uint32_t</t> binding, std::<t>shared_ptr</t>\<<t>Texture</t>\> texture)|Binds a specified texture to a particular descriptor set binding|
|<k>void</k> <f>SetTextureRaw</f>(<t>uint32_t</t> binding, <t>GPUHandle</t> texture)|Binds a specified GPU texture handle to a particular descriptor set binding|
|<k>void</k> <f>Bind</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which update the on-GPU uniform buffer and bind the matching descriptor set|

|<k>struct</k> <t>Renderable</t> |Job|
|-|-|
|<k>void</k> <f>BindAndDraw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which bind the material and the mesh vertex & index buffers, and draws them|

|<k>namespace</k> <t>PEngine</t> |Job|
|-|-|
|<t>uint32_t</t> <f>FindMemoryType</f>(<t>uint32_t</t> typeBits, <t>uint32_t</t> properties)|Internal function which queries Vulkan memory types|

##### Submodule: Graphics Components

|<k>class</k> <t>MeshRendererComponent</t> |Job|
|-|-|
|<k>void</k> <f>Start</f>()|Called to initialise the component|
|<k>void</k> <f>SetMesh</f>(std::<t>shared_ptr</t>\<<t>Mesh</t>\> mesh)|Updates the mesh used when rendering the component|
|<k>void</k> <f>SetMaterial</f>(std::<t>shared_ptr</t>\<<t>Material</t>\> mesh)|Updates the material used when rendering the component|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Issues draw commands needed to render the component|

|<k>class</k> <t>SpriteRendererComponent</t> |Job|
|-|-|
|<k>void</k> <f>Start</f>()|Called to initialise the component|
|<k>void</k> <f>SetTexture</f>(std::<t>shared_ptr</t>\<<t>Texture</t>\> mesh)|Updates the sprite texture used when rendering the component|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Issues draw commands needed to render the component|

|<k>class</k> <t>CameraComponent</t> |Job|
|-|-|
|<k>void</k> <f>Start</f>()|Called to initialise the component|
|<k>void</k> <f>Bind</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Issues draw commands needed to render the component|

|<k>class</k> <t>SimpleTextComponent</t> |Job|
|-|-|
|<k>void</k> <f>Start</f>()|Called to initialise the component|
|<k>void</k> <f>SetText</f>(<k>const</k> std::<t>string</t>& text)|Updates the mesh to show the specified text|
|<k>void</k> <f>SetAppearance</f>(<t>bool</t> italic, <t>bool</t> bold, glm::<t>vec3</t> colour, glm::<t>ivec2</t> characterSpacing)|Updates the appearance parameters of the text|
|<k>void</k> <f>SetAlignment</f>(<t>TextGenerator::TextAlign</t> align)|Updates the alignment of the text relative to its transform origin|
|<k>void</k> <f>SetFont</f>(std::<t>shared_ptr</t>\<<t>Font</t>\> font)|Updates the font used to display the text|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Issues draw commands needed to render the component|

##### Submodule: UI Graphics

|<k>class</k> <t>Font</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>Font</f>(glm::<t>ivec2</t> glyphsPerAxis, std::<t>string</t>& regularAtlasPath, std::<t>string</t>& boldAtlasPath)||
|std::<t>array</t>\<glm::<t>vec2</t>, 4\> <f>GetGlyphUVs</f>(<t>char</t> c)|Computes the UV coordinates needed to construct a quad which shows the specified character|
|glm::<t>ivec2</t> <f>GetGlyphSizePixels</f>() <k>const</k>|Retrieves the size of a glyph in pixels|
|<k>void</k> <f>BindMaterial</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex) <k>const</k>|Emits rendering commands which bind the material representing this font|

|<k>class</k> <t>TextGenerator</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>TextGenerator</f>()||
|<k>void</k> <f>ResetMesh</f>()|Clears the current mesh ready for new text to be constructed|
|<k>void</k> <f>AddText</f>(glm::<t>vec2</t> position, <k>const</k> std::<t>string</t>& text, glm::<t>vec3</t> colour, <t>TextAlign</t> align, <t>bool</t> bold, <t>bool</t> italic)|Constructs new text using the given parameters|
|<k>void</k> <f>FinaliseMesh</f>()|Transfers vertices and triangles produced by previous `AddText` calls into a GPU mesh|
|<k>void</k> <f>SetFont</f>(std::<t>shared_ptr</t>\<<t>Font</t>\> font)|Updates the font being used for mesh generation and rendering|
|<k>void</k> <f>SetCharacterSpacing</f>(glm::<t>ivec2</t> characterSpacing)|Updates the spacing used between characters/lines|
|glm::<t>vec2</t> <f>GetTextSize</f>(<k>const</k> std::<t>string</t>& text)|Calculates the estimated width of a string of text, in units|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex, <t>bool</t> worldSpace)|Emits rendering commands which bind the font material and draw the mesh geometry representing the text|

|<k>class</k> <t>NineSliceGenerator</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>NineSliceGenerator</f>()||
|<k>void</k> <f>ResetMesh</f>()|Clears the current mesh ready for new geometry to be constructed|
|<k>void</k> <f>AddBox</f>(glm::<t>vec2</t> position, glm::<t>vec2</t> size, glm::<t>vec3</t> colourModulate, <t>BorderFlags</t> borderFlags)|Adds a new quad which displays a 9-sliced box|
|<k>void</k> <f>SetTexture</f>(std::<t>shared_ptr</t>\<<t>Texture</t>\> texture)|Sets the texture used for 9-slicing|
|<k>void</k> <f>SetColourModulation</f>(<t>float</t> hue, <t>float</t> saturation, <t>float</t> value)|Sets the colour modulation used by the material|
|<k>void</k> <f>FinaliseMesh</f>()|Transfers vertices and triangles produced by previous `AddBox` calls into a GPU mesh|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex)|Emits rendering commands which bind the material and draw the mesh geometry|

|<k>class</k> <t>IconAtlasGenerator</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>IconAtlasGenerator</f>(std::<t>shared_ptr</t>\<<t>Texture</t>\> atlas, glm::<t>ivec2</t> segments)||
|<k>void</k> <f>ResetMesh</f>()|Clears the current mesh ready for new geometry to be constructed|
|<k>void</k> <f>AddIcon</f>(glm::<t>vec2</t> position, <t>int</t> atlasIndex, glm::<t>vec3</t> colourModulate)|Adds a new quad which displays a segment from the atlas|
|<k>void</k> <f>SetTexture</f>(std::<t>shared_ptr</t>\<<t>Texture</t>\> texture)|Sets the texture used for icons|
|<k>void</k> <f>SetColourModulation</f>(<t>float</t> hue, <t>float</t> saturation, <t>float</t> value)|Sets the colour modulation used by the material|
|<k>void</k> <f>FinaliseMesh</f>()|Transfers vertices and triangles produced by previous `AddIcon` calls into a GPU mesh|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex)|Emits rendering commands which bind the material and draw the mesh geometry|

|<k>class</k> <t>ImageGenerator</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>ImageGenerator</f>()||
|<k>void</k> <f>UpdateMesh</f>(glm::<t>vec2</t> position, glm::<t>vec2</t> size)|Generates geometry needed to show the image on the screen|
|<k>void</k> <f>UpdateImage</f>(std::<t>shared_ptr</t>\<<t>Texture</t>\> texture)|Sets the image being rendered by the mesh|
|<k>void</k> <f>SetColourModulation</f>(<t>float</t> hue, <t>float</t> saturation, <t>float</t> value)|Sets the colour modulation used by the material|
|<k>void</k> <f>Draw</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex)|Emits rendering commands which bind the material and draw the mesh geometry|

##### Submodule: XR Graphics

|<k>class</k> <t>XRServer</t> |Job|
|-|-|
|<k>static</k> glm::<t>mat4</t> <f>CreateProjectionMatrix</f>(<t>uint32_t</t> eye, <t>float</t> near, <t>float</t> far)|Creates a projection matrix for a corresponding eye index|
|<k>static</k> glm::<t>mat4</t> <f>CreateViewMatrix</f>(<t>uint32_t</t> eye)|Creates a view matrix for a corresponding eye index|
|<k>[initialiser]</k> <f>XRServer</f>()||
|<t>GPUHandle</t> <f>GetSession</f>()|Fetches the XR session handle|

#### Private

##### Submodule: Graphics Core

|<k>class</k> <t>Swapchain</t> |Job|
|-|-|
|<k>void</k> <f>CreateSwapchain</f>()|Creates the GPU swapchain itself|
|<k>void</k> <f>CreateImageViews</f>()|Creates image views for each of the images in the swapchain|
|<k>void</k> <f>DestroyEverything</f>()|Destroys all GPU resources related to the swapchain|

|<k>class</k> <t>RenderPass</t> |Job|
|-|-|
|<k>void</k> <f>DestroyResources</f>()|Frees all GPU resources related to the render pass|
|<k>void</k> <f>CreateResources</f>()|Creates peripheral resources, specifically the framebuffer(s) and their backing textures|
|<k>void</k> <f>CreateRenderPass</f>()|Constructs the render pass GPU resource|

|<k>class</k> <t>RenderServer</t> |Job|
|-|-|
|<k>[initialiser]</k> <f>RenderServer</f>(<t>bool</t>& initSuccess, <k>const</k> std::<t>string</t>& splash_screen_path)||
|<t>bool</t> <f>InitRenderer</f>()|Initialises the rendering environment|
|<k>void</k> <f>InitVulkanInstance</f>()|Creates the GPU rendering API instance|
|<k>void</k> <f>InitDevice</f>()|Creates the GPU logical device and selects a physical device|
|<k>void</k> <f>InitDescriptorPool</f>()|Initialises the GPU descriptor pool and DSL0/1|
|<k>void</k> <f>InitCommandPool</f>()|Creates the GPU command pool and rendering command buffers|
|<k>void</k> <f>InitSyncObjects</f>()|Creates GPU synchronisation resources|
|<k>void</k> <f>CreateGLFWWindow</f>(<t>bool</t> fullscreen)|Initialises the GLFW window|
|<k>void</k> <f>InitImGui</f>()|Initialises ImGui|
|<k>void</k> <f>SetVsyncEnabledInternal</f>(<t>bool</t> enabled)|Enables/disables V-sync|
|<k>void</k> <f>SetFullscreenInternal</f>(<t>bool</t> enabled)|Enables/disables fullscreen|
|<k>void</k> <f>UpdatePostProcessTextures</f>()|Updates the textures bound to the post-process material|
|<k>void</k> <f>RecordRenderCommands</f>(<t>GPUHandle</t> commandBuffer, <t>uint32_t</t> frameIndex)|Records commands for rendering a frame, to a command buffer|

|<k>class</k> <t>Texture</t> |Job|
|-|-|
|<k>void</k> <f>CreateImage</f>()|Creates the image from parameters and allocates memory|
|<k>void</k> <f>CreateSampler</f>()|Creates the sampler from parameters|

##### Submodule: Graphics Components

|<k>class</k> <t>SimpleTextComponent</t> |Job|
|-|-|
|<k>void</k> <f>UpdateMesh</f>()|Rebuilds the mesh to reflect updated text and parameters|

##### Submodule: UI Graphics

|<k>class</k> <t>TextGenerator</t> |Job|
|-|-|
|<k>void</k> <f>AddTextSingleLine</f>(glm::<t>vec2</t> position, <k>const</k> std::<t>string</t>& text, glm::<t>vec3</t> colour, <t>TextAlign</t> align, <t>bool</t> bold, <t>bool</t> italic)|Constructs a single line of text using the given parameters|

##### Submodule: XR Graphics

|<k>class</k> <t>XRServer</t> |Job|
|-|-|
|<k>void</k> <f>InitXRInstance</f>()|Initialises the XR instance|
|<t>GPUHandle</t> <f>GetPhysicalDeviceForXR</f>()|Selects an appropriate XR physical device|
|std::<t>vector</t>\<std::<t>string</t>\> <f>GetInstanceExtensions</f>()|Identifies needed instance extensions to use XR|
|std::<t>vector</t>\<std::<t>string</t>\> <f>GetDeviceExtensions</f>()|Identifies needed device extensions to use XR|
|<k>void</k> <f>InitXRSession</f>()|Initialises the XR session|
|<t>bool</t> <f>InitViews</f>()|Initialises the XR views based on information from the headset|
|std::<t>shared_ptr</t>\<<t>Swapchain</t>\> <f>CreateSwapchain</f>()|Initialises the XR-specific swapchain|
|<k>void</k> <f>FinishSetup</f>()|Performs final XR setup operations, such as post-process setup|
|<k>void</k> <f>Poll</f>()|Polls the XR session for events|
|<t>bool</t> <f>isEnding</f>() <k>const</k>|Checks if the user is ending the XR session, i.e. the application is closing|
|<k>void</k> <f>RenderFrame</f>()|Records and performs XR-specific rendering commands|

## Revisions/Updates

|Date|Revision|Description % Rationale|
|-|-|-|
|04/03/26|Base|Implemented minimal rendering engine with window, swapchain, render pass, as well as mesh, texture, shader, uniform buffer management, and simple material|
|05/03/26|Rev 1|Improved window control allowing title modification and access to the handle. Prevented window from being visible until the render engine is ready|
|06/03/26|Rev 2|Improved window control allowing title modification and access to the handle. Prevented window from being visible until the render engine is ready. Window size can now be queried|
|06/03/26|Rev 3|Refactored function/member names for standards compliance|
|06/03/26|Rev 4|Added scene components for rendering meshes and sprites easily|
|08/03/26|Rev 5|Implemented texture sampling control (interpolation/filter and wrapping)|
|09/03/26|Rev 6|Added support for a post-processing shader via an extra render pass|
|11/03/26|Rev 7|Added font rendering and text mesh generation support, including a simple text scene component, and fixed some issues with crashing when shaders fail to load and with certain graphics drivers|
|12/03/26|Rev 8|Implemented support for V-sync toggling, full-screen window, and window resizing in general|
|16/03/26|Rev 9|Added XR rendering engine support for VR devices|
|16/03/26|Rev 10|Added helper classes for generating meshes and materials for UI rendering|
|16/03/26|Rev 11|Added the ability to toggle global wireframe rendering, enabling geometry debugging for developers|
|23/03/26|Rev 12|Improved Vulkan validation layer support to be optional at runtime, rather than compile time, added support for 3D object debug gizmos, and added a splash screen for while the scene is still being loaded|
|23/03/26|Rev 13|Improved customisability of nine-slice, icon, and image UI generators adding a colour modulation parameter|
|07/04/26|Rev 14|Added support for skybox rendering in the scene using a slightly custom shader and mesh. Added option to disable debug axis rendering. Added option to customise the splash screen image, displayed while waiting for a scene to start rendering (gives the user more control of the branding of their game). Added option to disable rendering ImGui entirely. Generally speaking most of these changes are focussed on eliminating debug visuals to allow the end game built with the engine to be more presentable.|

## Reflective Writings

The shader/material system could be improved in several significant ways. Firstly, runtime shader compilation would make building the project easier and allow easy modification of shader assets, for instance by mod developers. Although this would increase load times, it could significantly improve the developer experience. Ideally the engine should be capable of loading both pre-compiled and text-only shaders. In addition, a custom shader format which builds on the basic GLSL syntax (such as the 'GDShader' language used by Godot) would make writing shaders much easier, with desirable features such as:
- hidden/implicit descriptor set 0 and 1 for engine use
- ability to define both `vertex` and `fragment` functions in a single shader file
- rich support for `#include`ing files, such as files with "res://" prefixes
- automatic uniform layout binding computation, eliminating user error for this
Another improvement would be the use of a shader reflection library to give text-based, intuitive control of shader uniforms (variables and textures) to the user. This would make material modification much easier, and is really a necessity for a modern game engine, especially if a graphical editor is to be developed (i.e. where enumerating shader uniform variables would be a necessary part of exposing their modification to the user).

The texture/sampler system could also be improved by separating the two from one another. Most graphics APIs treat the two as separate GPU resources; however from a user perspective it makes more intuitive sense to combine the two. For example, Godot allows the user to specify the texture interpolation and wrapping (i.e. sampling) parameters within the shader code using 'hints' against the texture declarations. The decision was made to combine the texture and shader into a single object to reduce the number of graphics resources the developer needs to handle, however after field testing, it might be better to move texture sampling control to be part of the material (or uniform buffer) class, as a developer may want to use a single texture in multiple materials with different sampler parameters (which is currently impossible without duplicating the entire texture).

The OpenXR implementation is currently quite barebones, and would benefit from more thorough communication with the API to take advantage of features such as roomscale boundary tracking, controlling the appearance of the virtual controllers, supporting blending the rendered image with the real environment, etc. However, testing with VR devices has proven quite challenging, limiting the speed of iteration and development on XR platforms. The OpenXR implementation also currently lacks support for receiving input from VR controllers, which is a priority feature.

The UI generator classes were developed at request of the UI programmer Kal, in order to facilitate his higher-level development of a user-facing UI toolkit. The colour modulation parameter was added in Rev 13 in response to a feature request from him. An additional feature request which has yet to be fulfilled is the request for non-conforming text sizes. Since all text is currently rendered as bitmaps, for quality the text has to be rendered at the correct pixel scale to not appear badly aliased. This could be improved by adding options to use linear interpolation for fonts and rescale text quads, allowing for very high resolution fonts to _appear_ as vector fonts and allow changing text size dynamically. In addition, a major improvement to the text rendering capability of the engine would be support for vector font rendering, although this would require complex shader code which could be very expensive in terms of rendering.

The UI generator classes could also be improved to return trackable data keys for particular draw operations. What this means is that when `AddText` is called, rather than just returning `void`, the function returns a struct (or opaque key object) which points to the location of the quads representing the text in the vertex and index buffers. This would allow the user of the generator to modify existing geometry more easily, without being forced to simply clear the entire mesh and redraw everything. For example, consider a `TextGenerator` which has been told to render a large paragraph of text (consisting of hundreds of letters and thus quads). In order to change the colour of that text, *all* of it would need to be cleared, recomputed, and re-appended to the vertex and index buffers, involving both math and allocation. With the trackable data key approach, changing the colour simply involves overwriting a single value for each vertex, saving a large amount of time. Likewise an icon atlas generator could have a single quad be moved or resized, without the need for all of its quads to be cleared and recalculated.

Overall, the render engine is highly robust and quite complete on the technical side. It is modular in a way which means custom or scenario-specific elements such as particle systems can be implemented without changes to the core system - a particle system component would simply need to construct an appropriate mesh and supply an appropriate material. It supports a single post-processing step, though this could be greatly expanded to allow multi-step or even freeform post-processing (multiple passes feeding into one another to produce very advanced visual effects). Additionally, the render engine does not provide much control over the post-processing pass, which should definitely be improved. 

[Added on 08/05/26] An additional feature to consider implementing would be command buffer re-ordering. Currently, `Renderable`s in the scene are executed simply in the order they are discovered - depth-first, and according to the ordering of children in the `Hierarchy`, and according to the ordering of `Component`s within an `Entity`. This gives limited control of the order in which aspects of the scene are rendered, as well as potentially leading to rendering inefficiency.

I experimented in another project with using a draw-call sorting system to address this, but ultimately decided it likely wouldn't be worth it in this project due to the complexity of refactoring involved and seemingly (at least at the scale i've tested at) minimal benefit. The idea is that objects that use the same material or mesh could be re-ordered to reduce the number of commands in the command buffer. For instance:
```
> Bind pipeline A
> Bind mesh X
> Draw
> Bind pipeline B
> Bind mesh Y
> Draw
> Bind pipeline A
> Bind mesh Z
> Draw
> Bind mesh X
> Draw
```
Could be re-ordered (without side-effects) to:
```
> Bind pipeline A
> Bind mesh X
> Draw
> Draw
> Bind mesh Z
> Draw
> Bind pipeline B
> Bind mesh Y
> Draw
```
Cutting out two commands from a buffer with four draw calls. In a scene with a vast number of draw commands being submitted, with many of which using the same material and/or the same mesh, a re-ordering process could save a lot of command buffer space.

This could also allow for a rendering priority system to be implemented, where the user (or a particular component, or anything submitting a draw command) can specify that a particular draw command should always be rendered before/after others. This would be useful for creating objects which always appear in the background (as if part of the skybox), or for world-space UI elements which are intended to always appear on top of other content. It could also be used to ensure ordering of certain objects to prevent Z-fighting in specific instances, or be extended to facilitate depth-sorting for a future implementation of blended transparency (a major feature of most graphics engines!).

## Diagrams

One of the potentially confusing aspects of the rendering process is the act of recording render commands. Many classes in the engine have functions which bind or otherwise submit rendering commands to a command buffer (you can recognise them since they will nearly always have the arguments `GPUHandle commandBuffer, uint32_t frameIndex`). Below is a diagram which illustrates when and how these functions are called by the renderer.

![RenderFrame call structure](render_frame.png)

In addition, it's worth clarifying somewhat how the complex Vulkan system of resources is folded together to actually render stuff to the screen, including how the graphics module encapsulates those resources into easily handleable objects.

![Vulkan summary (simplified)](vulkan.png)

## Relevant Sources

I made heavy use of the Vulkan documentation[^1], as well as the Vulkan Tutorial[^2] which explains the necessary implementation details in order to put geometry on the screen. The Vulkan documentation site contains extremely detailed information about the behaviour and usage of the API, allowing me to diagnose problems with rendering including those identified by the Vulkan validation layers. The Vulkan Guide[^3] has also provided insights on challenges such as understanding the order of operations during pipeline blending.

I also referenced the GLFW documentation[^4] in order to correctly make use of window properties, such as making the window invisible until it can be rendered to (which prevents the user from being flash-banged by a bright white window).

When implementing VR support, I made significant use of the OpenXR Tutorial[^5], which explains implementation details for integrating with VR devices; in particular I spent significant time exploring their examples in order to develop the understanding needed to integrate XR support into our existing rendering server without requiring large architectural changes.

I took consideration from the game engine Godot[^6] in terms of potentially beneficial architecture choices, and shader/material improvements.

I also found Game Engine Architecture[^7] to be a useful read when building the rendering engine core.

[^1]: [https://docs.vulkan.org/spec/latest/index.html](https://docs.vulkan.org/spec/latest/index.html)
[^2]: [https://vulkan-tutorial.com/](https://vulkan-tutorial.com/)
[^3]: [https://vkguide.dev/](https://vkguide.dev/)
[^4]: [https://www.glfw.org/docs/latest/](https://www.glfw.org/docs/latest/)
[^5]: [https://openxr-tutorial.com/](https://openxr-tutorial.com/)
[^6]: Godot (2025). [Software].
[^7]: Gregory, J. (2009) Game Engine Architecture. Wellesley, Mass: A K Peters. 
