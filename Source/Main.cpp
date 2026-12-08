#include "Renderer.h"
#include "FrameBuffer.h"
#include "Plane.h"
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

    // Green sphere on the left (extends below y = -1 so the plane clips its bottom)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ -1.5f, 0.0f, -6.5f },
        1.5f,
        glm::vec3{ 0, 1, 0 }
    ));

    // Red sphere in the center (overlaps in front of the green sphere)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 0.0f, 0.0f, -5.0f },
        0.85f,
        glm::vec3{ 1, 0, 0 }
    ));

    // Blue sphere on the right (closer to the camera, sitting above the plane)
    scene.AddObject(std::make_unique<Sphere>(
        glm::vec3{ 1.5f, 0.0f, -3.5f },
        0.95f,
        glm::vec3{ 0, 0, 1 }
    ));

    // Cyan ground plane
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0, -1, 0 },
        glm::vec3{ 0, 1, 0 },
        glm::vec3{ 0, 1, 1 }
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