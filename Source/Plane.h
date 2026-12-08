#pragma once
#include "Object.h"
#include <glm/geometric.hpp>

class Plane : public Object
{
public:
	Plane() :
		Object{ glm::vec3{ 0 }, glm::vec3{ 1 } }
	{}

	Plane(const glm::vec3& position, const glm::vec3& normal, const glm::vec3& color) :
		Object{ position, color },
		m_normal{ glm::normalize(normal) }
	{}

	bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const override;

private:
	glm::vec3 m_normal{ 0, 1, 0 };
};