#pragma once
#include <glm/vec3.hpp>

class Ray
{
public:
	Ray() = default;
	Ray(const glm::vec3& origin, const glm::vec3& direction);

	glm::vec3 At(float t) const;

	const glm::vec3& GetOrigin() const { return m_origin; }
	const glm::vec3& GetDirection() const { return m_direction; }

	glm::vec3 m_origin{ 0 };
	glm::vec3 m_direction{ 0 };
private:
};

struct HitRecord
{
	float t{ 0 };
	glm::vec3 point{ 0 };
	glm::vec3 normal{ 0 };
	glm::vec3 color{ 0 };
};