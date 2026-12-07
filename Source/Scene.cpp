#include "Scene.h"
#include <glm/glm.hpp>
#include <utility>

void Scene::Render(FrameBuffer& framebuffer, Camera& camera)
{
	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			// Convert pixels to normalized UV coordinates.
			float u = (x + 0.5f) / framebuffer.GetWidth();
			float v = 1 - ((y + 0.5f) / framebuffer.GetHeight());
			glm::vec2 uv{ u, v };

			// Generate a ray from the camera through the viewport.
			Ray ray = camera.GetRay(uv);

			// Initialize intersection information.
			HitRecord record;
			bool hit = false;
			float closestT = 1000.0f;

			// Test the ray against each object.
			for (auto& object : m_objects)
			{
				if (object->Hit(ray, 0.0f, closestT, record))
				{
					closestT = record.t;
					hit = true;
				}
			}

			// Determine the pixel color.
			glm::vec3 color = (hit) ? record.color : GetSkyColor(ray);

			// Set the framebuffer pixel.
			framebuffer.SetPixel(x, y, color);
		}
	}
}

void Scene::AddObject(std::unique_ptr<Object> object)
{
	m_objects.push_back(std::move(object));
}

glm::vec3 Scene::GetSkyColor(const Ray& ray) const
{
	const glm::vec3 direction = glm::normalize(ray.m_direction);
	const float t = 0.5f * (direction.y + 1.0f);

	const glm::vec3 white{ 1.0f, 1.0f, 1.0f };
	const glm::vec3 skyBlue{ 0.5f, 0.7f, 1.0f };

	return glm::mix(white, skyBlue, t);
}