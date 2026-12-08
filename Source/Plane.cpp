#include "Plane.h"
#include "Intersection.h"

bool Plane::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
	float t;

	// Check for a valid ray-plane intersection.
	if (!Intersection::RayPlane(ray, m_position, m_normal, tMin, tMax, t))
		return false;

	// Populate the hit record.
	hit.t = t;
	hit.point = ray.At(t);
	hit.normal = m_normal;
	hit.color = m_color;

	return true;
}