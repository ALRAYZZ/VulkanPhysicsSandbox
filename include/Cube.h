#pragma once

#include <vulkan/vulkan.h>
#include <glm/glm.hpp>
#include <vector>

struct Vertex
{
	glm::vec3 pos;
	glm::vec3 color;
};

class Cube
{
public:
	Cube(VkDevice device, VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily);
	~Cube();

	Cube(const Cube&) = delete;
	Cube& operator=(const Cube&) = delete;

	void bind(VkCommandBuffer commandBuffer) const;
	VkBuffer getVertexBuffer() const { return vertexBuffer; }
	VkBuffer getIndexBuffer() const { return indexBuffer; }
	uint32_t getIndexCount() const { return static_cast<uint32_t>(indices.size()); }

private:
	VkDevice device;
	VkBuffer vertexBuffer;
	VkDeviceMemory vertexBufferMemory;
	VkBuffer indexBuffer;
	VkDeviceMemory indexBufferMemory;

	std::vector<Vertex> vertices;
	std::vector<uint16_t> indices;

	void createVertexBuffer(VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily);
	void createIndexBuffer(VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily);
	VkDeviceMemory allocateBufferMemory(VkPhysicalDevice physicalDevice, VkBuffer buffer, VkMemoryPropertyFlags properties);
};