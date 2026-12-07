#include "Camera.h"
#include <glm/glm.hpp>


Ray Camera::GetRay(const glm::vec2& uv) const
{
    Ray ray;

    ray.m_origin = m_eye;

    const glm::vec3 target = m_lowerLeft
        + (uv.x * m_horizontal)
        + (uv.y * m_vertical);
    ray.m_direction = glm::normalize(target - ray.m_origin);

    return ray;
}

void Camera::CalculateViewport()
{
    const float viewportHeight = 2.0f;
    const float viewportWidth = viewportHeight * m_aspectRatio;

    m_horizontal = viewportWidth * m_right;
    m_vertical = viewportHeight * m_up;
    m_lowerLeft = m_eye
        - (m_horizontal * 0.5f)
        - (m_vertical * 0.5f)
        + m_forward;
}