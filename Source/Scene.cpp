#include "Scene.h"
#include "Random.h"
#include <glm/glm.hpp>
#include <limits>
#include <utility>
#include <iostream>


void Scene::Render(FrameBuffer& framebuffer, Camera& camera, int numSamples)
{

	numSamples = glm::max<size_t>(1, numSamples);
	for (int y = 0; y < framebuffer.GetHeight(); y++)
	{
		for (int x = 0; x < framebuffer.GetWidth(); x++)
		{
			glm::vec3 color{ 0.0f };

			for (size_t i = 0; i < numSamples; i++)
			{

				glm::vec2 offset{ Random::GetFloat(0.0f, 1.0f), Random::GetFloat(0.0f, 1.0f) };
				float u = (x + Random::GetReal(0.0f, 1.0f)) / framebuffer.GetWidth();
				float v = 1.0f - ((y + Random::GetReal(0.0f, 1.0f)) / framebuffer.GetHeight());
				glm::vec2 uv{ u, v };

				Ray ray = camera.GetRay(uv);
				color += Trace(ray, 5);
			}

			color /= static_cast<float>(numSamples);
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
glm::vec3 Scene::Trace(const Ray& ray, int depth)
{
	if (depth == 0) return { 0.0f, 0.0f, 0.0f };

	// Find the closest object intersected by this ray.
	HitRecord record;
	bool hit = false;
	float closest = std::numeric_limits<float>::infinity();

	for (auto& object : m_objects)
	{
		if (object->Hit(ray, 0.01f, closest, record))
		{
			closest = record.t;
			hit = true;
		}
	}

	// Get color from ray.
	if (hit)
	{
		glm::vec3 attenuation;
		Ray scatter;

		if (record.material->Scatter(ray, record, attenuation, scatter)) {
			return attenuation * Trace(scatter, depth - 1);

		}
		else {
			return record.material->GetEmission(); // <-- Must NOT be { 0, 0, 0 }

		}

	}

	return GetSkyColor(ray);
}