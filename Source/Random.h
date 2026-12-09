#pragma once
#include <glm/glm.hpp>
#include <glm/geometric.hpp>
#include <random>

namespace Random
{
	inline std::mt19937& Generator()
	{
		thread_local std::mt19937 generator{ std::random_device{}() };
		return generator;
	}

	// Returns a random float in [0.0f, 1.0f)
	inline float GetReal()
	{
		thread_local std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
		return distribution(Generator());
	}

	// Returns a random float in [min, max)
	inline float GetReal(float min, float max)
	{
		return min + (max - min) * GetReal();
	}

	inline int GetInt(int min, int max)
	{
		thread_local std::uniform_int_distribution<int> distribution(min, max - 1);
		return distribution(Generator());
	}

	// Returns a random point inside the unit sphere
	inline glm::vec3 InUnitSphere()
	{
		while (true)
		{
			glm::vec3 point{
				GetReal(-1.0f, 1.0f),
				GetReal(-1.0f, 1.0f),
				GetReal(-1.0f, 1.0f)
			};

			float lengthSq = glm::dot(point, point);
			if (lengthSq > 0.000001f && lengthSq < 1.0f)
				return point;
		}
	}
	inline float GetFloat()
	{
		return GetReal();
	}

	// Returns a random unit vector on the surface of the unit sphere
	inline glm::vec3 OnUnitSphere()
	{
		return glm::normalize(InUnitSphere());
	}
}