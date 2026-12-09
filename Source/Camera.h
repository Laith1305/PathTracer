#pragma once
#include "Ray.h"
#include <glm/vec2.hpp>
#include <glm/vec3.hpp>

class Camera
{
public:
	Camera(float aspectRatio = 1.0f) :
		m_aspectRatio{ aspectRatio }
	{
		CalculateViewport();
	}

	void SetView(const glm::vec3& eye, const glm::vec3& target, const glm::vec3& up = glm::vec3{ 0, 1, 0 });

	Ray GetRay(const glm::vec2& uv) const;

private:
	void CalculateViewport();

private:
	glm::vec3 m_eye{ 0, 0, 0 };
	float m_aspectRatio{ 1.0f };
	float m_fov{ 60.0f };

	glm::vec3 m_forward{ 0, 0, -1 };
	glm::vec3 m_up{ 0, 1, 0 };
	glm::vec3 m_right{ 1, 0, 0 };

	glm::vec3 m_lowerLeft{ 0 };
	glm::vec3 m_horizontal{ 0 };
	glm::vec3 m_vertical{ 0 };
};