#include "Random.h"
#include "Material.h"
#include <glm/geometric.hpp>

bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	// Set direction from normal + random unit sphere.
	glm::vec3 direction = hit.normal + Random::OnUnitSphere();

	// Prevent a zero-length scattering direction.
	if (glm::dot(direction, direction) < 0.000001f)
	{
		direction = hit.normal;
	}

	// Set scattered ray (bounce ray).
	scattered.m_origin = hit.point;
	scattered.m_direction = glm::normalize(direction);

	attenuation = m_albedo;

	return true;
}

static float Reflectance(float cosine, float refIdx)
{
	// Use Schlick's approximation for reflectance.
	float r0 = (1.0f - refIdx) / (1.0f + refIdx);
	r0 = r0 * r0;
	return r0 + (1.0f - r0) * pow((1.0f - cosine), 5.0f);
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	// Calculate the perfect reflection vector.
	glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

	// Add fuzz randomness (0 = mirror, 1 = rough metal).
	glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

	// Prevent a zero-length scattering direction.
	if (glm::dot(direction, direction) < 0.000001f)
	{
		direction = reflected;
	}

	scattered.m_origin = hit.point;
	scattered.m_direction = glm::normalize(direction);

	attenuation = m_albedo;

	// Check that the reflected ray is going away from the surface normal.
	return glm::dot(scattered.m_direction, hit.normal) > 0.0f;
}