#pragma once

#include <common.h>
#include <glm/glm.hpp>
#include <graphics.h>
#include <array>

namespace PEngine
{

/**
 * Conceptualises a font object, consisting of one or more texture
 * atlases for rendering, and a managed material. Generates UV coordinates
 * such that meshes can be created which render from the font.
 * 
 * @author Cassette Costen
 */
class Font
{
private:
    // Texture atlas for the regular text style
    std::shared_ptr<Texture> m_regularAtlas;
    // Texture atlas for the bold text style
    std::shared_ptr<Texture> m_boldAtlas;
    // Material managed internally by the font, with textures bound
    std::shared_ptr<Material> m_textMaterial;
    // Size of the atlases in glyphs (i.e. how many glyphs are stored
    // in a horizontal row, and a vertical column)
    glm::ivec2 m_dimensionsChars;
    // Size of a single glyph in the texture, in pixels
    glm::ivec2 m_glyphSize;

    glm::fvec2 m_textSize = { 1.0f, 1.0f };

public:
    DELETE_COPY_AND_MOVE(Font);
    Font(glm::ivec2 glyphsPerAxis, const std::string& regularAtlasPath, const std::string& boldAtlasPath = "");

    /**
     * @brief Computes the UV coordinates needed to construct a quad which shows
     * the specified character in the font when rendered.
     * 
     * Corner coordinates are emitted in the following order:
     * - Top left
     * - Top right
     * - Bottom left
     * - Bottom right
     * 
     * @param c Character for which to generate UV coordinates.
     * @returns Array of four UV coordinates representing texture positions
     * for the four corners of a quad.
     */
    std::array<glm::vec2, 4> GetGlyphUVs(char c);
    /**
     * @brief Retrieves the size of a glyph in pixels, for mesh generation use.
     * 
     * @returns Size of an individual glyph.
     */
    glm::fvec2 GetGlyphSizePixels() const { return glm::fvec2(m_glyphSize) * m_textSize; }

    void SetTextSize(const int textSize) { m_textSize = { textSize, textSize };}
    void SetTextSize(const glm::fvec2 textSize) { m_textSize = textSize; }
    /**
	 * @brief Emits rendering commands which bind the material representing this
     * font. Should only be called during as part of a
     * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
     * @param worldSpace `true` if the text is being rendered in world space, `false`
     * if the text is in view space.
	 */
    void BindMaterial(GPUHandle commandBuffer, uint32_t frameIndex, bool worldSpace);
};

/**
 * Class which handles creating drawable text geometry based on a font, text,
 * and some per-text customisation parameters.
 * 
 * @author Cassette Costen
 */
class TextGenerator
{
public:
    /**
     * Describes possible horizontal text alignment.
     */
    enum TextAlign
    {
        ALIGN_LEFT,
        ALIGN_CENTER,
        ALIGN_RIGHT
    };

      // Spacing between consecutive characters/lines
    glm::ivec2 m_characterSpacing = { 1, 2 };

private:
    // The mesh produced during construction, used for rendering
    std::shared_ptr<Mesh> m_textMesh;
    // The font which is used to build the mesh, and render it
    std::shared_ptr<Font> m_font;

    // In-progress list of vertices, used during construction
    std::vector<Mesh::Vertex> m_vertices;
    // In-progress list of indices, used during construction
    std::vector<uint16_t> m_indices;

public:
    DELETE_COPY_AND_MOVE(TextGenerator);
    TextGenerator();

    /**
     * @brief Clears the current mesh ready for new text to be
     * constructed using `AddText`.
     */
    void ResetMesh();
    /**
     * @brief Constructs new text using the given parameters and
     * font. Can be called as many times as needed.
     * 
     * @param position Starting position for the top left of the
     * first character of the text. The `align` parameter may
     * cause this to change to be the top center, or top right.
     * @param text String of characters to construct a mesh around.
     * May contain newlines`\n`, although other non-printing characters
     * will display incorrectly.
     * @param colour Colour to be used for the text foreground.
     * @param align Changes the alignment of the text relative to the
     * `position` parameter horizontally.
     * @param bold Whether or not to make the text use the bold typeface
     * (if available).
     * @param italic Whether to make the text italic.
     */
    void AddText(glm::vec2 position, const std::string& text, glm::vec3 colour, TextAlign align = ALIGN_LEFT, bool bold = false, bool italic = false);
    /**
     * @brief Transfers vertices and triangles produced by previous `AddText`
     * calls into a GPU mesh which can be rendered. Clears the internal vertex and
     * index arrays in the process.
     */
    void FinaliseMesh();
    
    /**
     * @brief Updates the font being used for mesh generation and rendering.
     * Likely will require a full rebuild of the text.
     * 
     * @param font New font to use.
     */
    void SetFont(std::shared_ptr<Font> font);
    /**
     * @brief Updates the spacing used between characters/lines. Has no
     * effect until a full rebuild of the text is performed.
     * 
     * @param characterSpacing New spacing value to use.
     */
    void SetCharacterSpacing(glm::ivec2 characterSpacing) { m_characterSpacing = characterSpacing; }

    /**
     * @brief Calculates the estimated width of a string of text, in units/pixels.
     * Does not account for newlines (i.e. assumes that the text is a single line).
     * 
     * @param text Text to evaluate.
     * @returns Width of the text in pixels/units.
     */
    glm::vec2 GetTextSize(const std::string& text);

    /**
	 * @brief Emits rendering commands which bind the font material and draw the
     * mesh geometry representing the text. Should only be called during as part
     * of a `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
     * @param worldSpace `true` if the text is being drawn in world space, `false`
     * if the text is rendered in view space.
	 */
    void Draw(GPUHandle commandBuffer, uint32_t frameIndex, bool worldSpace);

private:
    void AddTextSingleLine(glm::vec2 position, const std::string& text, glm::vec3 colour, TextAlign align, bool bold, bool italic);
};

/**
 * Class which handles creating drawable nine-sliced box geometry for UI rendering
 * based on an atlas.
 * 
 * @author Cassette Costen
 */
class NineSliceGenerator
{
public:
    /**
     * Defines which borders of a box should be visible.
     */
    enum BorderFlags
    {
        BORDER_NONE         = 0b0000,
        BORDER_TOP          = 0b0001,
        BORDER_BOTTOM       = 0b0010,
        BORDER_LEFT         = 0b0100,
        BORDER_RIGHT        = 0b1000,
        BORDER_HORIZONTAL   = 0b0011,
        BORDER_VERTICAL     = 0b1100,
        BORDER_NOT_TOP      = 0b1110,
        BORDER_NOT_BOTTOM   = 0b1101,
        BORDER_NOT_LEFT     = 0b1011,
        BORDER_NOT_RIGHT    = 0b0111,
        BORDER_ALL          = 0b1111,
    };

private:
    // Mesh used for rendering boxes
    std::shared_ptr<Mesh> m_mesh;
    // Material used for rendering boxes
    std::shared_ptr<Material> m_material;

    // In-progress list of vertices, used during construction
    std::vector<Mesh::Vertex> m_vertices;
    // In-progress list of indices, used during construction
    std::vector<uint16_t> m_indices;

public:
    DELETE_COPY_AND_MOVE(NineSliceGenerator);
    NineSliceGenerator(std::shared_ptr<Texture> atlas);

    /**
     * @brief Clears the current mesh ready for new geometry to be constructed using
     * subsequent `AddBox` calls.
     */
    void ResetMesh();
    /**
     * @brief Adds a new quad which displays a 9-sliced box.
     * 
     * @param position Top left position of the quad.
     * @param size Size of the quad in pixels/units.
     * @param colourModulate Colour value which is multiplied by the texture colour.
     * @param borderFlags Flags which enable/disable each of the border segments for the box.
     */
    void AddBox(glm::vec2 position, glm::vec2 size, glm::vec3 colourModulate, BorderFlags borderFlags);
    /**
     * @brief Sets the texture used for 9-slicing.
     * 
     * @param texture Texture to use for drawing.
     */
    void SetTexture(std::shared_ptr<Texture> texture);
    /**
     * @brief Sets the colour modulation used by the material.
     * 
     * @param hue Value added to the hue of the texture.
     * @param saturation Value multiplied by the saturation of the texture.
     * @param value Value multiplied by the value of the texture.
     */
    void SetColourModulation(float hue, float saturation, float value);
    /**
     * @brief Transfers vertices and triangles produced by previous `AddBox`
     * calls into a GPU mesh which can be rendered. Clears the internal vertex and
     * index arrays in the process.
     */
    void FinaliseMesh();

    /**
	 * @brief Emits rendering commands which bind the material and draw the
     * mesh geometry. Should only be called during as part of a
     * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
    void Draw(GPUHandle commandBuffer, uint32_t frameIndex);
};

/**
 * Class which handles creating drawable icon geometry for UI rendering based
 * on an atlas of simple images.
 * 
 * @author Cassette Costen
 */
class IconAtlasGenerator
{
private:
    // Mesh used for rendering icons
    std::shared_ptr<Mesh> m_mesh;
    // Material used for rendering icons
    std::shared_ptr<Material> m_material;
    // Size in UV coordinates of each segment of the atlas
    glm::vec2 m_uvSegmentSize = { 1, 1 };
    // Size in pixels of each segment of the atlas
    glm::vec2 m_pixSegmentSize = { 1, 1 };
    // Number of segments in the atlas
    glm::ivec2 m_segments = { 1, 1 };

    // In-progress list of vertices, used during construction
    std::vector<Mesh::Vertex> m_vertices;
    // In-progress list of indices, used during construction
    std::vector<uint16_t> m_indices;

public:
    DELETE_COPY_AND_MOVE(IconAtlasGenerator);
    IconAtlasGenerator(std::shared_ptr<Texture> atlas, glm::ivec2 segments);

    /**
    *@brief Updates the count used to specify number of icons in atlas
    *@param segements number of rows and columns in the current atlas texture
    */
    void SetSegmentCount(const glm::ivec2 segments);

    glm::vec2 GetSegmentSize() const { return m_pixSegmentSize; }
    
    /**
     * @brief Clears the current mesh ready for new geometry to be constructed using
     * subsequent `AddIcon` calls.
     */
    void ResetMesh();
    /**
     * @brief Adds a new quad which displays the specified icon from the atlas.
     * 
     * @param position Top left position of the quad.
     * @param atlasIndex Index into the icon atlas for the icon to use. Indexed
     * left->right, top->bottom.
     * @param colourModulate Colour value which is multiplied by the texture colour.
     */
    void AddIcon(glm::vec2 position, int atlasIndex, glm::vec3 colourModulate);
    /**
     * @brief Sets the texture used for icons.
     * 
     * @param texture Texture to use for drawing.
     */
    void SetTexture(std::shared_ptr<Texture> texture);
    /**
     * @brief Sets the colour modulation used by the material.
     * 
     * @param hue Value added to the hue of the texture.
     * @param saturation Value multiplied by the saturation of the texture.
     * @param value Value multiplied by the value of the texture.
     */
    void SetColourModulation(float hue, float saturation, float value);
    /**
     * @brief Transfers vertices and triangles produced by previous `AddIcon`
     * calls into a GPU mesh which can be rendered. Clears the internal vertex and
     * index arrays in the process.
     */
    void FinaliseMesh();

    /**
	 * @brief Emits rendering commands which bind the material and draw the
     * mesh geometry. Should only be called during as part of a
     * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
    void Draw(GPUHandle commandBuffer, uint32_t frameIndex);
};

/**
 * Class which handles creating drawable geometry based on an image for UI
 * rendering.
 * 
 * @author Cassette Costen
 */
class ImageGenerator
{
private:
    // Mesh used for rendering the image
    std::shared_ptr<Mesh> m_mesh;
    // Material used for rendering the image
    std::shared_ptr<Material> m_material;

public:
    DELETE_COPY_AND_MOVE(ImageGenerator);
    ImageGenerator();

    /**
     * @brief Generates geometry needed to show the image on the screen.
     * 
     * @param position Position of the top-left corner of the image.
     * @param size Size of the image.
     */
    void UpateMesh(glm::vec2 position, glm::vec2 size);
    /**
     * @brief Sets the image being rendered by the mesh.
     * 
     * @param texture Texture to use for drawing.
     */
    void UpdateImage(std::shared_ptr<Texture> texture);
    /**
     * @brief Sets the colour modulation used by the material.
     * 
     * @param hue Value added to the hue of the texture.
     * @param saturation Value multiplied by the saturation of the texture.
     * @param value Value multiplied by the value of the texture.
     */
    void SetColourModulation(float hue, float saturation, float value);

    /**
	 * @brief Emits rendering commands which bind the material and draw the
     * mesh geometry. Should only be called during as part of a
     * `RenderServer::RecordRenderCommands` call stack.
	 * 
	 * @param commandBuffer When using Vulkan, handle for a GPU command
	 * buffer object into which draw commands will be emitted.
	 * @param frameIndex Index of the frame being drawn; used for certain
	 * in-flight GPU resources such as descriptor sets.
	 */
    void Draw(GPUHandle commandBuffer, uint32_t frameIndex);
};

}