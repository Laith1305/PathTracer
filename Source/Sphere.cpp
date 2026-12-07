#include "Sphere.h"
#include "Intersection.h"

bool Sphere::Hit(const Ray& ray, float tMin, float tMax, HitRecord& hit) const
{
	float t;

	// Check for a valid ray-sphere intersection.
	if (!Intersection::RaySphere(ray, m_position, m_radius, tMin, tMax, t))
		return false;

	// Store the intersection parameter.
	hit.t = t;

	// Set the hit point using ray.At(t).
	hit.point = ray.At(t);

	// Calculate and set the surface normal.
	hit.normal = (hit.point - m_position) / m_radius;

	// Set the hit color from the object color.
	hit.color = m_color;

	return true;
}