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

	inline float GetReal()
	{
		thread_local std::uniform_real_distribution<float> distribution(0.0f, 1.0f);
		return distribution(Generator());
	}

	inline float GetReal(float min, float max)
	{
		return min + (max - min) * GetReal();
	}

	inline int GetInt(int min, int max)
	{
		thread_local std::uniform_int_distribution<int> distribution(min, max - 1);
		return distribution(Generator());
	}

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
	inline float GetFloat(float min, float max)
	{
		return GetReal(min, max);
	}

	inline glm::vec3 OnUnitSphere()
	{
		return glm::normalize(InUnitSphere());
	}
}