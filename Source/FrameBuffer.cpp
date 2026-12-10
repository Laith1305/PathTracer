#include "FrameBuffer.h"
#include <algorithm>
#include <stdexcept>



  FrameBuffer::FrameBuffer(SDL_Renderer* renderer, int width, int height)
    : m_width(width),
    m_height(height),
    m_pixels(width* height, SDL_Color{ 0, 0, 0, 255 })
{
    m_texture = SDL_CreateTexture(
        renderer,
        SDL_PIXELFORMAT_RGBA32,
        SDL_TEXTUREACCESS_STREAMING,
        width,
        height
    );

    if (!m_texture)
        throw std::runtime_error(SDL_GetError());

    SDL_SetTextureBlendMode(m_texture, SDL_BLENDMODE_NONE);
}

FrameBuffer::~FrameBuffer()
{
    SDL_DestroyTexture(m_texture);
}

void FrameBuffer::Clear(const glm::vec3& color)
{
    std::fill(m_pixels.begin(), m_pixels.end(), ToPixel(color));
}

void FrameBuffer::SetPixel(int x, int y, const glm::vec3& color)
{

    glm::vec3 clamped = glm::clamp(color, 0.0f, 1.0f);
    uint8_t r = static_cast<uint8_t>(clamped.r * 255.0f);
    uint8_t g = static_cast<uint8_t>(clamped.g * 255.0f);
    uint8_t b = static_cast<uint8_t>(clamped.b * 255.0f);
    if (x < 0 || x >= m_width || y < 0 || y >= m_height)
        return;

    m_pixels[y * m_width + x] = ToPixel(color);
}

void FrameBuffer::Update()
{
    SDL_UpdateTexture(
        m_texture,
        nullptr,
        m_pixels.data(),
        m_width * sizeof(SDL_Color)
    );
}

SDL_Color FrameBuffer::ToPixel(glm::vec3 color)
{
    color = glm::clamp(color, 0.0f, 1.0f) * 255.0f;

    return {
        static_cast<Uint8>(color.r),
        static_cast<Uint8>(color.g),
        static_cast<Uint8>(color.b),
        255
    };
}