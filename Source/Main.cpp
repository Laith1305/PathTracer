#include "Renderer.h"
#include "FrameBuffer.h"
#include "Camera.h"

#include <glm/glm.hpp>
#include <glm/geometric.hpp>

glm::vec3 RayColor(const Ray& ray)
{
    const glm::vec3 direction = glm::normalize(ray.direction);
    const float t = 0.5f * (direction.y + 1.0f);

    const glm::vec3 white{ 1.0f, 1.0f, 1.0f };
    const glm::vec3 skyBlue{ 0.5f, 0.7f, 1.0f };

    return glm::mix(white, skyBlue, t);
}

int main(int argc, char* argv[])
{
    constexpr int WIDTH = 800;
    constexpr int HEIGHT = 600;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    FrameBuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);
    Camera camera(static_cast<float>(WIDTH) / static_cast<float>(HEIGHT));

    bool quit = false;

    while (!quit)
    {
        SDL_Event event;

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_EVENT_QUIT)
                quit = true;

            if (event.type == SDL_EVENT_KEY_DOWN &&
                event.key.scancode == SDL_SCANCODE_ESCAPE)
                quit = true;
        }

        if (quit)
            break;

        // Clear the framebuffer to black.
        framebuffer.Clear();

        // Generate randomly positioned white pixels.
        for (int y = 0; y < HEIGHT; y++)
        {
            for (int x = 0; x < WIDTH; x++)
            {
                const glm::vec2 uv{
                    (static_cast<float>(x) + 0.5f) / static_cast<float>(WIDTH),
                    1.0f - ((static_cast<float>(y) + 0.5f) / static_cast<float>(HEIGHT))
                };

                const Ray ray = camera.GetRay(uv);
                const glm::vec3 color = RayColor(ray);

                framebuffer.SetPixel(x, y, color);
            }
        }

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}