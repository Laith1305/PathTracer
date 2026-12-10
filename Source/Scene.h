#pragma once
#include "Object.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include <vector>
#include <memory>

struct Ray;
class FrameBuffer;
class Camera;

class Scene
{
public:
	void Render(FrameBuffer& framebuffer, Camera& camera, int numSamples = 10);
	void AddObject(std::unique_ptr<Object> object);
	void SetSkyColor(const glm::vec3& skyTop, const glm::vec3& skyBottom)
	{
		m_skyTop = skyTop;
		m_skyBottom = skyBottom;
	}

private:
	glm::vec3 Trace(const Ray& ray, int depth);
	glm::vec3 GetSkyColor(const Ray& ray) const;
	glm::vec3 Trace(const Ray& ray, size_t depth);

private:
	glm::vec3 m_skyTop{ 0.5f, 0.7f, 1.0f };
	glm::vec3 m_skyBottom{ 0.1f, 0.2f, 0.5f };	
	std::vector<std::unique_ptr<Object>> m_objects;
};