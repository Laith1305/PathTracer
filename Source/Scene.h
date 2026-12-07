#pragma once
#include "Object.h"
#include "FrameBuffer.h"
#include "Camera.h"
#include <vector>
#include <memory>

class Scene
{
public:
	void Render(FrameBuffer& framebuffer, Camera& camera);
	void AddObject(std::unique_ptr<Object> object);

private:
	glm::vec3 GetSkyColor(const Ray& ray) const;

private:
	std::vector<std::unique_ptr<Object>> m_objects;
};