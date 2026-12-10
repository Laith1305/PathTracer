#include "Material.h"
#include "Random.h"
#include <glm/geometric.hpp>

// Schlick's approximation for Fresnel reflectance
static float Reflectance(float cosine, float refractionRatio)
{
	float r0 = (1.0f - refractionRatio) / (1.0f + refractionRatio);
	r0 = r0 * r0;

	return r0 + (1.0f - r0) * glm::pow((1.0f - cosine), 5.0f);
}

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

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	// Calculate the perfect reflection vector.
	glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

	// Set scattered ray from reflected ray + random point on sphere * fuzz.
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

bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit,
	glm::vec3& attenuation, Ray& scattered) const
{
	glm::vec3 direction = glm::normalize(incident.m_direction);

	// Determine whether the ray is entering or exiting.
	bool frontFace = glm::dot(direction, hit.normal) < 0.0f;

	// Flip the normal if hitting the back face.
	glm::vec3 normal = frontFace ? hit.normal : -hit.normal;

	float refractionRatio = frontFace ?
		1.0f / m_refractiveIndex : m_refractiveIndex;

	// Calculate the cosine and sine of the incident angle.
	float cosTheta = glm::clamp(glm::dot(-direction, normal), 0.0f, 1.0f);
	float sinTheta = glm::sqrt(1.0f - cosTheta * cosTheta);

	// Determine whether refraction is possible.
	bool cannotRefract = refractionRatio * sinTheta > 1.0f;

	glm::vec3 scatterDirection;

	// Reflect or refract based on the material properties.
	if (cannotRefract || Reflectance(cosTheta, refractionRatio) > Random::GetFloat(0.0f, 1.0f))
	{
		scatterDirection = glm::reflect(direction, normal);
	}
	else
	{
		scatterDirection = glm::refract(direction, normal, refractionRatio);
	}

	scattered.m_origin = hit.point;
	scattered.m_direction = scatterDirection;

	attenuation = m_albedo;

	return true;
}