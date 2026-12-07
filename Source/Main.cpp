#include "Renderer.h"
#include "FrameBuffer.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"

#include <glm/glm.hpp>
#include <memory>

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

    Scene scene;

    // Ground sphere (creates a horizon/floor beneath the scene)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0.0f, -101.0f, -5.0f },
        100.0f,
        glm::vec3{ 0.35f, 0.45f, 0.35f }
    ));

    // Farther green sphere (partially behind the red sphere on the right)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.4f, 0.4f, -7.0f },
        1.5f,
        glm::vec3{ 0.2f, 0.85f, 0.3f }
    ));

    // Center red sphere (mid-ground)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0.0f, 0.0f, -5.0f },
        1.0f,
        glm::vec3{ 1.0f, 0.2f, 0.2f }
    ));

    // Closer blue sphere (overlaps in front of the red sphere on the left)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -0.75f, -0.25f, -3.8f },
        0.65f,
        glm::vec3{ 0.2f, 0.4f, 1.0f }
    ));

    // Small yellow accent sphere (upper left)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -2.2f, 1.2f, -6.5f },
        0.7f,
        glm::vec3{ 1.0f, 0.85f, 0.1f }
    ));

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

        // Render the scene into the framebuffer.
        scene.Render(framebuffer, camera);

        // Upload the pixel data to the SDL texture.
        framebuffer.Update();

        // Display the framebuffer texture.
        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}