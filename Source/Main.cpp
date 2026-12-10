#define GLM_ENABLE_EXPERIMENTAL

#include "Renderer.h"
#include "FrameBuffer.h"
#include "Scene.h"
#include "Camera.h"
#include "Sphere.h"
#include "Plane.h"
#include "Material.h"
#include "Random.h"

#include <glm/glm.hpp>
#include <glm/gtx/color_space.hpp>
#include <memory>

int main(int argc, char* argv[])
{
   
    constexpr int WIDTH = 1200;
    constexpr int HEIGHT = 675;
    constexpr size_t SAMPLES = 150;

    Renderer renderer;

    if (!renderer.Initialize("Path Tracer", WIDTH, HEIGHT))
    {
        SDL_Log("Renderer initialization failed: %s", SDL_GetError());
        return 1;
    }

    FrameBuffer framebuffer(renderer.GetRenderer(), WIDTH, HEIGHT);

    const float aspectRatio = static_cast<float>(WIDTH) / static_cast<float>(HEIGHT);
    Camera camera;
    camera.SetView(glm::vec3{ 13.0f, 2.0f, 3.0f }, glm::vec3{ 0.0f, 0.0f, 0.0f });

    Scene scene;

    auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });
    scene.AddObject(std::make_unique<Plane>(
        glm::vec3{ 0.0f, 0.0f, 0.0f },
        glm::vec3{ 0.0f, 1.0f, 0.0f },
        groundMaterial
    ));

   
    for (int a = -11; a < 11; a++)
    {
        for (int b = -11; b < 11; b++)
        {
            glm::vec3 position{ a + 0.9f * Random::GetFloat(0.0f, 1.0f), 0.2f, b + 0.9f * Random::GetFloat(0.0f, 1.0f) };
            glm::vec3 largeSpherePosition{ 4.0f, 0.2f, 0.0f };

            if (glm::length(position - largeSpherePosition) > 0.9f)
            {
                std::shared_ptr<Material> sphereMaterial;

                float chooseMaterial = Random::GetFloat(0.0f, 1.0f);
                if (chooseMaterial < 0.7f)
                {
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });
                    sphereMaterial = std::make_shared<Lambertian>(albedo);
                }
                else if (chooseMaterial < 0.85f)
                {
                    glm::vec3 albedo{
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f),
                        Random::GetFloat(0.5f, 1.0f)
                    };
                    float fuzz = 0.0f;
                    sphereMaterial = std::make_shared<Metal>(albedo, fuzz);
                }
                else if (chooseMaterial < 0.9f)
                {
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });
                    sphereMaterial = std::make_shared<Dielectric>(albedo, 1.5f);
                }
                else
                {
                    glm::vec3 albedo = glm::rgbColor(glm::vec3{ Random::GetFloat(0.0f, 360.0f), 1.0f, 1.0f });
                    sphereMaterial = std::make_shared<Emissive>(albedo, Random::GetFloat(2.0f, 5.0f));
                }

                scene.AddObject(std::make_unique<Sphere>(position, 0.2f, sphereMaterial));
            }
        }
    }

    // Create dielectric materials (different IORs)
    auto glassMaterial = std::make_shared<Dielectric>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 1.5f);
    auto tintedGlassMaterial = std::make_shared<Dielectric>(glm::vec3{ 0.5f, 0.8f, 1.0f }, 1.33f);

    // Create emissive materials (different colors and intensities)
    auto whiteLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 1.0f, 1.0f }, 4.0f);
    auto redLightMaterial = std::make_shared<Emissive>(glm::vec3{ 1.0f, 0.15f, 0.1f }, 3.5f);

    // Create metal and Lambertian materials
    auto metalMaterial = std::make_shared<Metal>(glm::vec3{ 0.9f, 0.9f, 0.9f }, 0.0f);
    auto diffuseMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.2f, 0.7f, 0.3f });
    //auto groundMaterial = std::make_shared<Lambertian>(glm::vec3{ 0.5f, 0.5f, 0.5f });

    // Add dielectric spheres
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -1.6f, -0.5f, -4.5f }, 1.0f, glassMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 1.6f, -0.7f, -3.8f }, 0.8f, tintedGlassMaterial));

    // Add metal and diffuse spheres
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, -0.5f, -5.5f }, 1.0f, metalMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ -2.8f, -0.8f, -6.5f }, 0.7f, diffuseMaterial));

    // Add emissive light spheres
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 0.0f, 2.2f, -5.0f }, 1.0f, whiteLightMaterial));
    scene.AddObject(std::make_unique<Sphere>(glm::vec3{ 2.6f, 0.5f, -5.0f }, 0.65f, redLightMaterial));

    // Add Lambertian ground plane
    scene.AddObject(std::make_unique<Plane>(glm::vec3{ 0.0f, -1.5f, 0.0f }, glm::vec3{ 0.0f, 1.0f, 0.0f }, groundMaterial));

    
    scene.Render(framebuffer, camera, SAMPLES);
    framebuffer.Update();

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

        renderer.Present(framebuffer.GetTexture());
    }

    return 0;
}