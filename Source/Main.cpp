#include "Renderer.h"
#include "FrameBuffer.h"
#include "Plane.h"
#include "Material.h"
#include "Scene.h"
#include "Camera.h"
#include "Random.h"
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
	camera.SetView(glm::vec3{ 0.0f, 1.0f, 5.0f }, glm::vec3{ 0.0f, 0.0f, -1.0f });

    
    Scene scene;
	scene.SetSkyColor(glm::vec3{ 0.5f, 0.7f, 1.0f }, glm::vec3{ 0.1f, 0.2f, 0.5f });

    // Create materials
    std::shared_ptr<Material> red_material = std::make_shared<Lambertian>(glm::vec3{ 1.0f, 0.2f, 0.2f });
    std::shared_ptr<Material> green_material = std::make_shared<Lambertian>(glm::vec3{ 0.2f, 0.8f, 0.2f });
    std::shared_ptr<Material> blue_material = std::make_shared<Lambertian>(glm::vec3{ 0.2f, 0.3f, 1.0f });
    std::shared_ptr<Material> white_material = std::make_shared<Lambertian>(glm::vec3{ 0.8f, 0.8f, 0.8f });
    std::shared_ptr<Material> mirror_metal = std::make_shared<Metal>(glm::vec3{ 0.95f, 0.95f, 0.95f }, 0.0f);
    std::shared_ptr<Material> fuzzy_metal = std::make_shared<Metal>(glm::vec3{ 0.85f, 0.75f, 0.4f }, 0.35f);

    // Add scene objects
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 0.0f, -5.0f }, 1.0f, mirror_metal));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.0f, 0.0f, -7.0f }, 2.0f, red_material));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.0f, 0.0f, -3.5f }, 0.9f, fuzzy_metal));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -1.2f, -0.5f, -3.2f }, 0.5f, blue_material));
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.0f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, white_material));

	std::shared_ptr<Material> materials[] = { red_material, green_material, blue_material, white_material, mirror_metal, fuzzy_metal };


	for (size_t i = 0; i < 10; ++i)
	{
		float x = Random::GetReal(-5.0f, 5.0f);
		float y = Random::GetReal(-1.0f, 1.0f);
		float z = Random::GetReal(-10.0f, -1.0f);
		float radius = Random::GetReal(0.2f, 1.0f);
		scene.AddObject(std::make_unique<Sphere>(glm::vec3{ x, y, z }, radius, materials[Random::GetInt(0, 6)]));
	}

	scene.Render(framebuffer, camera, 50);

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