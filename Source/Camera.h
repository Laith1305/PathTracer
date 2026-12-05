#pragma once
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

struct Ray
{
	glm::vec3 origin{ 0 };
	glm::vec3 direction{ 0 };

	Ray() = default;
	Ray(const glm::vec3& origin, const glm::vec3& direction) :
		origin{ origin },
		direction{ direction }
	{}

	glm::vec3 At(float t) const { return origin + direction * t; }
};

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) :
		m_aspectRatio{ aspectRatio }
	{
		CalculateViewport();
	}

	Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

private:
	glm::vec3 m_eye{ 0, 0, 0 };
	float m_aspectRatio{ 1.0f };

	glm::vec3 m_forward{ 0, 0, -1 };
	glm::vec3 m_up{ 0, 1, 0 };
	glm::vec3 m_right{ 1, 0, 0 };

	glm::vec3 m_lowerLeft{ 0 };
	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
};