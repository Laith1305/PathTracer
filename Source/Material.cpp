#include "Random.h"
#include "Material.h"
#include <cmath>
#include <glm/geometric.hpp>

bool Lambertian::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	glm::vec3 direction = hit.normal + Random::OnUnitSphere();

	if (glm::dot(direction, direction) < 0.000001f)
	{
		direction = hit.normal;
	}

	scattered.m_origin = hit.point;
	scattered.m_direction = glm::normalize(direction);

	attenuation = m_albedo;

	return true;
}

static float Reflectance(float cosine, float refIdx)
{
	float r0 = (1.0f - refIdx) / (1.0f + refIdx);
	r0 = r0 * r0;
	return r0 + (1.0f - r0) * pow((1.0f - cosine), 5.0f);
}

bool Metal::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	glm::vec3 reflected = glm::reflect(glm::normalize(incident.m_direction), hit.normal);

	glm::vec3 direction = reflected + Random::OnUnitSphere() * m_fuzz;

	if (glm::dot(direction, direction) < 0.000001f)
	{
		direction = reflected;
	}

	scattered.m_origin = hit.point;
	scattered.m_direction = glm::normalize(direction);

	attenuation = m_albedo;
	return glm::dot(scattered.m_direction, hit.normal) > 0.0f;
}
static float Schlick(float cosine, float refractiveIndex)
{
	float r0 = (1.0f - refractiveIndex) / (1.0f + refractiveIndex);
	r0 = r0 * r0;
	return r0 + (1.0f - r0) * std::pow(1.0f - cosine, 5.0f);
}

bool Dielectric::Scatter(const Ray& incident, const HitRecord& hit, glm::vec3& attenuation, Ray& scattered) const
{
	attenuation = m_albedo;

	glm::vec3 unitDirection = glm::normalize(incident.m_direction);
	glm::vec3 outNormal;
	float refractionRatio;

	if (glm::dot(unitDirection, hit.normal) > 0.0f)
	{
		outNormal = -hit.normal;
		refractionRatio = m_refractiveIndex;
	}
	else
	{
		outNormal = hit.normal;
		refractionRatio = 1.0f / m_refractiveIndex;
	}

	float cosTheta = std::fmin(glm::dot(-unitDirection, outNormal), 1.0f);
	float sinTheta = std::sqrt(1.0f - cosTheta * cosTheta);

	bool cannotRefract = (refractionRatio * sinTheta) > 1.0f;
	glm::vec3 direction;

	if (cannotRefract || Schlick(cosTheta, m_refractiveIndex) > Random::GetFloat(0.0f, 1.0f))
	{
		direction = glm::reflect(unitDirection, outNormal);
	}
	else
	{
		direction = glm::refract(unitDirection, outNormal, refractionRatio);
	}

	scattered.m_origin = hit.point;
	scattered.m_direction = glm::normalize(direction);

	return true;
}