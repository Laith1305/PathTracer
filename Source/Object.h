#pragma once
#include "Ray.h"
#include "Material.h"
#include <glm/vec3.hpp>
#include <memory>

class Object
{
public:
	Object() = default;
	Object(const glm::vec3& position, std::shared_ptr<Material> material) :
		m_position{ position },
		m_material{ material }
	{}

	virtual ~Object() = default;

	virtual bool Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const = 0;

protected:
	glm::vec3 m_position{ 0 };
	std::shared_ptr<Material> m_material;
};