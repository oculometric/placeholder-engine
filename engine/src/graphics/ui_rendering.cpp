#include <ui_rendering.h>
#include <cstring>

using namespace PEngine;
using namespace std;

Font::Font(glm::ivec2 glyphsPerAxis, const string& regularAtlasPath, const string& boldAtlasPath)
{
    m_regularAtlas = Texture::LoadImage(regularAtlasPath);
    m_regularAtlas->SetFiltering(false);
    if (boldAtlasPath.empty())
        m_boldAtlas = m_regularAtlas;
    else
        m_boldAtlas = Texture::LoadImage(boldAtlasPath);
    m_boldAtlas->SetFiltering(false);
    m_textMaterial = make_shared<Material>(make_shared<Shader>("res://shaders/text", sizeof(glm::vec4) + sizeof(uint32_t), 2), false, false, true, true);
    *((uint32_t*)(((glm::vec4*)m_textMaterial->GetUniforms()->GetBuffer()) + 1)) = 0xFFFFFFFF;
    m_textMaterial->GetUniforms()->SetTexture(1, m_regularAtlas);
    m_textMaterial->GetUniforms()->SetTexture(2, m_boldAtlas);

    m_dimensionsChars = glyphsPerAxis;
    m_glyphSize = m_regularAtlas->GetSize() / m_dimensionsChars;
}

array<glm::vec2, 4> Font::GetGlyphUVs(char c)
{
    int characterX = c % m_dimensionsChars.x;
    int characterY = c / m_dimensionsChars.x;

    glm::vec2 topLeft =
           glm::vec2{ 1.0f, 1.0f } // 1-pixel inset
        + (glm::vec2(m_glyphSize) * glm::vec2{ characterX, characterY }); // find the correct glyph
    glm::vec2 size = glm::vec2(m_glyphSize) - glm::vec2{ 2, 2 }; // size of the glyph in pixels
    topLeft /= glm::vec2(m_regularAtlas->GetSize());
    size /= glm::vec2(m_regularAtlas->GetSize());

    return
    {
        topLeft,                          // top left
        topLeft + glm::vec2{ size.x, 0 }, // top right
        topLeft + glm::vec2{ 0, size.y }, // bottom left
        topLeft + size                    // bottom right
    };
}

void Font::BindMaterial(GPUHandle commandBuffer, uint32_t frameIndex, bool worldSpace)
{
    *((uint32_t*)(((glm::vec4*)m_textMaterial->GetUniforms()->GetBuffer()) + 1)) = worldSpace ? 0 : 0xFFFFFFFF;
    m_textMaterial->Bind(commandBuffer, frameIndex);
}

TextGenerator::TextGenerator()
{
    m_font = make_shared<Font>(glm::ivec2{ 16, 16 }, "res://textures/fonts/Wyse700b_regular.png");
}

void TextGenerator::ResetMesh()
{
    RenderServer::WaitIdle();
    m_textMesh.reset();
    m_vertices.clear();
    m_indices.clear();
}

void TextGenerator::AddText(glm::vec2 position, const std::string& text, glm::vec3 colour, TextAlign align, bool bold, bool italic)
{
    glm::vec2 basePosition = position;
    size_t findStart = -1;
    do
    {
        size_t oldStart = findStart + 1;
        findStart = text.find('\n', oldStart);
        string substr = text.substr(oldStart, findStart - oldStart);
        AddTextSingleLine(basePosition, substr, colour, align, bold, italic);
        basePosition.y -= m_font->GetGlyphSizePixels().y + m_characterSpacing.y;
    } while (findStart != string::npos);
}

void TextGenerator::AddTextSingleLine(glm::vec2 position, const std::string& text, glm::vec3 colour, TextAlign align, bool bold, bool italic)
{
    float textWidth = GetTextSize(text).x;
    textWidth -= m_characterSpacing.x;

    glm::vec2 basePosition = position;
    if (align == ALIGN_RIGHT)
        basePosition.x -= textWidth;
    else if (align == ALIGN_CENTER)
        basePosition.x -= glm::round(textWidth * 0.5f);

    for (char c : text)
    {
        uint16_t indexStart = static_cast<uint16_t>(m_vertices.size());

        auto uvs = m_font->GetGlyphUVs(c);

        glm::vec2 topLeft = basePosition;
        glm::vec2 italicOffset = { 0, 0 };
        if (bold)
            italicOffset.x = glm::round(m_font->GetGlyphSizePixels().x * 0.4f);
        glm::vec2 size = m_font->GetGlyphSizePixels();

        m_vertices.emplace_back(
            glm::vec4(topLeft + italicOffset, 0, 0),
            glm::vec4(colour, 0),
            glm::vec4(italic ? 1 : 0, 0, 0, 0),
            glm::vec4(0, 0, 0, 0),
            glm::vec2(uvs[0])
        );

        m_vertices.emplace_back(
            glm::vec4(topLeft + glm::vec2{ size.x, 0 } + italicOffset, 0, 0),
            glm::vec4(colour, 0),
            glm::vec4(italic ? 1 : 0, 0, 0, 0),
            glm::vec4(0, 0, 0, 0),
            glm::vec2(uvs[1])
        );

        m_vertices.emplace_back(
            glm::vec4(topLeft + glm::vec2{ 0, -size.y }, 0, 0),
            glm::vec4(colour, 0),
            glm::vec4(italic ? 1 : 0, 0, 0, 0),
            glm::vec4(0, 0, 0, 0),
            glm::vec2(uvs[2])
        );

        m_vertices.emplace_back(
            glm::vec4(topLeft + glm::vec2{ size.x, -size.y }, 0, 0),
            glm::vec4(colour, 0),
            glm::vec4(italic ? 1 : 0, 0, 0, 0),
            glm::vec4(0, 0, 0, 0),
            glm::vec2(uvs[3])
        );

        m_indices.push_back(indexStart + 0);
        m_indices.push_back(indexStart + 2);
        m_indices.push_back(indexStart + 1);

        m_indices.push_back(indexStart + 1);
        m_indices.push_back(indexStart + 2);
        m_indices.push_back(indexStart + 3);

        basePosition.x += m_font->GetGlyphSizePixels().x + m_characterSpacing.x;
    }
}

void TextGenerator::FinaliseMesh()
{
    if (m_vertices.empty() || m_indices.empty())
        return;
    m_textMesh = make_shared<Mesh>(m_vertices, m_indices);
    m_vertices.clear();
    m_indices.clear();
}

void TextGenerator::SetFont(shared_ptr<Font> font)
{
    m_font = font;
}

glm::vec2 TextGenerator::GetTextSize(const std::string &text)
{
    if (!m_font)
        return { 0, 0 };

    return glm::vec2
    {
        static_cast<float>(text.size() * (m_font->GetGlyphSizePixels().x + m_characterSpacing.x)),
        m_font->GetGlyphSizePixels().y
    };
}

void TextGenerator::Draw(GPUHandle commandBuffer, uint32_t frameIndex, bool worldSpace)
{
    if (!m_textMesh || !m_font)
        return;
    m_font->BindMaterial(commandBuffer, frameIndex, worldSpace);
    m_textMesh->Draw(commandBuffer, frameIndex);
}

ImageGenerator::ImageGenerator()
{
    m_material = make_shared<Material>(make_shared<Shader>("res://shaders/simple_texture", sizeof(glm::vec4) + sizeof(uint32_t), 1), false, false, true, true);
    *((uint32_t*)(((glm::vec4*)m_material->GetUniforms()->GetBuffer()) + 1)) = 0xFFFFFFFF;
    SetColourModulation(0.0f, 1.0f, 1.0f);
}

void ImageGenerator::UpateMesh(glm::vec2 position, glm::vec2 size)
{
    RenderServer::WaitIdle();
    m_mesh.reset();
    vector<Mesh::Vertex> vertices;
    vector<uint16_t> indices;

    vertices.emplace_back(
        glm::vec4(position, 0, 0),
        glm::vec4(1, 1, 1, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(0, 0)
    );

    vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, 0 }, 0, 0),
        glm::vec4(1, 1, 1, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(1, 0)
    );

    vertices.emplace_back(
        glm::vec4(position + glm::vec2{ 0, -size.y }, 0, 0),
        glm::vec4(1, 1, 1, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(0, 1)
    );

    vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, -size.y }, 0, 0),
        glm::vec4(1, 1, 1, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(1, 1)
    );

    indices.push_back(0);
    indices.push_back(2);
    indices.push_back(1);

    indices.push_back(1);
    indices.push_back(2);
    indices.push_back(3);

    m_mesh = make_shared<Mesh>(vertices, indices);
}

void ImageGenerator::UpdateImage(shared_ptr<Texture> texture)
{
    m_material->GetUniforms()->SetTexture(1, texture);
}

void ImageGenerator::SetColourModulation(float hue, float saturation, float value)
{
    glm::vec4 mod_col = { hue, saturation, value, 0};
    memcpy(m_material->GetUniforms()->GetBuffer(), &mod_col, sizeof(glm::vec4));
}

void ImageGenerator::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
    if (!m_mesh || !m_material)
        return;
    m_material->Bind(commandBuffer, frameIndex);
    m_mesh->Draw(commandBuffer, frameIndex);
}

IconAtlasGenerator::IconAtlasGenerator(shared_ptr<Texture> atlas, glm::ivec2 segments)
{
    m_material = make_shared<Material>(make_shared<Shader>("res://shaders/simple_texture", sizeof(glm::vec4) + sizeof(uint32_t), 1), false, false, true, true);
    *((uint32_t*)(((glm::vec4*)m_material->GetUniforms()->GetBuffer()) + 1)) = 0xFFFFFFFF;
    m_material->GetUniforms()->SetTexture(1, atlas);
    m_uvSegmentSize = 1.0f / glm::vec2(segments);
    m_pixSegmentSize = glm::vec2(atlas->GetSize()) / glm::vec2(segments);
    m_segments = segments;
    SetColourModulation(0, 1, 1);
}

void PEngine::IconAtlasGenerator::SetSegmentCount(const glm::ivec2 segments)
{
    //m_uvSegmentSize = 1.0f / glm::vec2(segments);
    //m_pixSegmentSize = glm::vec2(atlas->GetSize()) / glm::vec2(segments);
    //m_segments = segments;
}
void IconAtlasGenerator::ResetMesh()
{
    RenderServer::WaitIdle();
    m_mesh.reset();
    m_vertices.clear();
    m_indices.clear();
}

void IconAtlasGenerator::AddIcon(glm::vec2 position, int atlasIndex, glm::vec3 colourModulate)
{
    uint16_t indexOffset = static_cast<uint16_t>(m_vertices.size());

    glm::vec2 size = m_pixSegmentSize;
    glm::vec2 uvTL = glm::vec2
    {
        (atlasIndex % m_segments.x),
        atlasIndex / m_segments.x
    } * m_uvSegmentSize;

    m_vertices.emplace_back(
        glm::vec4(position, 0, 0),
        glm::vec4(colourModulate, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(uvTL)
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, 0 }, 0, 0),
        glm::vec4(colourModulate, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(uvTL + glm::vec2{ m_uvSegmentSize.x, 0 })
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ 0, -size.y }, 0, 0),
        glm::vec4(colourModulate, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(uvTL + glm::vec2{ 0, m_uvSegmentSize.y })
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, -size.y }, 0, 0),
        glm::vec4(colourModulate, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec4(0, 0, 0, 0),
        glm::vec2(uvTL + m_uvSegmentSize)
    );

    m_indices.push_back(indexOffset + 0);
    m_indices.push_back(indexOffset + 2);
    m_indices.push_back(indexOffset + 1);

    m_indices.push_back(indexOffset + 1);
    m_indices.push_back(indexOffset + 2);
    m_indices.push_back(indexOffset + 3);
}

void IconAtlasGenerator::SetTexture(shared_ptr<Texture> texture)
{
    m_material->GetUniforms()->SetTexture(1, texture);
}

void IconAtlasGenerator::SetColourModulation(float hue, float saturation, float value)
{
    glm::vec4 mod_col = { hue, saturation, value, 1 };
    memcpy(m_material->GetUniforms()->GetBuffer(), &mod_col, sizeof(glm::vec4));
}

void IconAtlasGenerator::FinaliseMesh()
{
    if (m_vertices.empty() || m_indices.empty())
        return;
    m_mesh = make_shared<Mesh>(m_vertices, m_indices);
    m_vertices.clear();
    m_indices.clear();
}

void IconAtlasGenerator::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
    if (!m_mesh || !m_material)
        return;
    m_material->Bind(commandBuffer, frameIndex);
    m_mesh->Draw(commandBuffer, frameIndex);
}

NineSliceGenerator::NineSliceGenerator(shared_ptr<Texture> atlas)
{
    m_material = make_shared<Material>(make_shared<Shader>("res://shaders/nine_slice", sizeof(glm::vec4) + sizeof(uint32_t), 1), false, false, true, true);
    *((uint32_t*)(((glm::vec4*)m_material->GetUniforms()->GetBuffer()) + 1)) = 0xFFFFFFFF;
    m_material->GetUniforms()->SetTexture(1, atlas);
    SetColourModulation(0, 1, 1);
}

void NineSliceGenerator::ResetMesh()
{
    RenderServer::WaitIdle();
    m_mesh.reset();
    m_vertices.clear();
    m_indices.clear();
}

void NineSliceGenerator::AddBox(glm::vec2 position, glm::vec2 size, glm::vec3 colourModulate, BorderFlags borderFlags)
{
    uint16_t indexOffset = static_cast<uint16_t>(m_vertices.size());

    glm::vec4 normal = glm::vec4
    {
        borderFlags & 0b0001,
        borderFlags & 0b0010,
        borderFlags & 0b0100,
        borderFlags & 0b1000
    };

    glm::vec4 tangent = glm::vec4
    {
        size.x,
        size.y,
        0, 0
    };

    m_vertices.emplace_back(
        glm::vec4(position, 0, 0),
        glm::vec4(colourModulate, 0),
        normal,
        tangent,
        glm::vec2(0, 0)
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, 0 }, 0, 0),
        glm::vec4(colourModulate, 0),
        normal,
        tangent,
        glm::vec2(1, 0)
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ 0, -size.y }, 0, 0),
        glm::vec4(colourModulate, 0),
        normal,
        tangent,
        glm::vec2(0, 1)
    );

    m_vertices.emplace_back(
        glm::vec4(position + glm::vec2{ size.x, -size.y }, 0, 0),
        glm::vec4(colourModulate, 0),
        normal,
        tangent,
        glm::vec2(1, 1)
    );

    m_indices.push_back(indexOffset + 0);
    m_indices.push_back(indexOffset + 2);
    m_indices.push_back(indexOffset + 1);

    m_indices.push_back(indexOffset + 1);
    m_indices.push_back(indexOffset + 2);
    m_indices.push_back(indexOffset + 3);
}

void NineSliceGenerator::SetTexture(shared_ptr<Texture> texture)
{
    m_material->GetUniforms()->SetTexture(1, texture);
}

void NineSliceGenerator::SetColourModulation(float hue, float saturation, float value)
{
    glm::vec4 mod_col = { hue, saturation, value, 1 };
    memcpy(m_material->GetUniforms()->GetBuffer(), &mod_col, sizeof(glm::vec4));
}

void NineSliceGenerator::FinaliseMesh()
{
    if (m_vertices.empty() || m_indices.empty())
        return;
    m_mesh = make_shared<Mesh>(m_vertices, m_indices);
    m_vertices.clear();
    m_indices.clear();
}

void NineSliceGenerator::Draw(GPUHandle commandBuffer, uint32_t frameIndex)
{
    if (!m_mesh || !m_material)
        return;
    m_material->Bind(commandBuffer, frameIndex);
    m_mesh->Draw(commandBuffer, frameIndex);
}
