#include "Cube.h"
#include <stdexcept>

Cube::Cube(VkDevice device, VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily) : device(device),
vertexBuffer(VK_NULL_HANDLE), vertexBufferMemory(VK_NULL_HANDLE), indexBuffer(VK_NULL_HANDLE), indexBufferMemory(VK_NULL_HANDLE)
{
	// Cube vertices and colors
	vertices = {
		{{-0.5f, -0.5f, -0.5f}, {1.0f, 0.0f, 0.0f}}, // Back face
		{{0.5f, -0.5f, -0.5f}, {0.0f, 1.0f, 0.0f}},
		{{0.5f,  0.5f, -0.5f}, {0.0f, 0.0f, 1.0f}},
		{{-0.5f,  0.5f, -0.5f}, {1.0f, 1.0f, 0.0f}},
		{{-0.5f, -0.5f,  0.5f}, {1.0f, 0.0f, 1.0f}}, // Front face
		{{0.5f, -0.5f,  0.5f}, {0.0f, 1.0f, 1.0f}},
		{{0.5f,  0.5f,  0.5f}, {1.0f, 1.0f, 1.0f}},
		{{-0.5f,  0.5f,  0.5f}, {0.5f, 0.5f, 0.5f}}
	};

	// Define indices for 12 traingles (2 per face)
	indices = {
		0, 1, 2, 2, 3, 0, // Front
		5, 4, 7, 7, 6, 5, // Back
		4, 5, 1, 1, 0, 4, // Bottom
		3, 2, 6, 6, 7, 3, // Top
		1, 5, 6, 6, 2, 1, // Right
		4, 0, 3, 3, 7, 4  // Left
	};

	createVertexBuffer(physicalDevice, graphicsQueueFamily);
	createIndexBuffer(physicalDevice, graphicsQueueFamily);
}

Cube::~Cube()
{
	vkDestroyBuffer(device, indexBuffer, nullptr);
	vkFreeMemory(device, indexBufferMemory, nullptr);
	vkDestroyBuffer(device, vertexBuffer, nullptr);
	vkFreeMemory(device, vertexBufferMemory, nullptr);
}

void Cube::createVertexBuffer(VkPhysicalDevice physicalDevice, uint32_t grpahicsQueueFamily)
{
	VkBufferCreateInfo bufferInfo = {};
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.size = sizeof(vertices[0]) * vertices.size();
	bufferInfo.usage = VK_BUFFER_USAGE_VERTEX_BUFFER_BIT;
	bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	if (vkCreateBuffer(device, &bufferInfo, nullptr, &vertexBuffer) != VK_SUCCESS)
	{
		throw std::runtime_error("Failed to create vertex buffer");
	}

	vertexBufferMemory = allocateBufferMemory(physicalDevice, vertexBuffer, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

	void* data;
	vkMapMemory(device, vertexBufferMemory, 0, bufferInfo.size, 0, &data);
	memcpy(data, vertices.data(), (size_t)bufferInfo.size);
	vkUnmapMemory(device, vertexBufferMemory);
}

void Cube::createIndexBuffer(VkPhysicalDevice physicalDevice, uint32_t graphicsQueueFamily)
{
	VkBufferCreateInfo bufferInfo = {};
	bufferInfo.sType = VK_STRUCTURE_TYPE_BUFFER_CREATE_INFO;
	bufferInfo.size = sizeof(indices[0]) * indices.size();
	bufferInfo.usage = VK_BUFFER_USAGE_INDEX_BUFFER_BIT;
	bufferInfo.sharingMode = VK_SHARING_MODE_EXCLUSIVE;

	if (vkCreateBuffer(device, &bufferInfo, nullptr, &indexBuffer) != VK_SUCCESS)
	{
		throw std::runtime_error("Failed to create index buffer");
	}

	indexBufferMemory = allocateBufferMemory(physicalDevice, indexBuffer, VK_MEMORY_PROPERTY_HOST_VISIBLE_BIT | VK_MEMORY_PROPERTY_HOST_COHERENT_BIT);

	void* data;
	vkMapMemory(device, indexBufferMemory, 0, bufferInfo.size, 0, &data);
	memcpy(data, indices.data(), (size_t)bufferInfo.size);
	vkUnmapMemory(device, indexBufferMemory);
}

VkDeviceMemory Cube::allocateBufferMemory(VkPhysicalDevice physicalDevice, VkBuffer buffer, VkMemoryPropertyFlags properties)
{
	VkMemoryRequirements memRequirements;
	vkGetBufferMemoryRequirements(device, buffer, &memRequirements);

	VkPhysicalDeviceMemoryProperties memProperties;
	vkGetPhysicalDeviceMemoryProperties(physicalDevice, &memProperties);

	uint32_t memoryTypeIndex = -1;
	for (uint32_t i = 0; i < memProperties.memoryTypeCount; i++)
	{
		if ((memRequirements.memoryTypeBits & (1 << i)) && (memProperties.memoryTypes[i].propertyFlags & properties) == properties)
		{
			memoryTypeIndex = i;
			break;
		}
	}
	if (memoryTypeIndex == -1)
	{
		throw std::runtime_error("Failed to find suitable memory type for buffer");
	}

	VkMemoryAllocateInfo allocInfo = {};
	allocInfo.sType = VK_STRUCTURE_TYPE_MEMORY_ALLOCATE_INFO;
	allocInfo.allocationSize = memRequirements.size;
	allocInfo.memoryTypeIndex = memoryTypeIndex;

	VkDeviceMemory memory;
	if (vkAllocateMemory(device, &allocInfo, nullptr, &memory) != VK_SUCCESS)
	{
		throw std::runtime_error("Failed to allocate buffer memory");
	}

	vkBindBufferMemory(device, buffer, memory, 0);
	return memory;
}

void Cube::bind(VkCommandBuffer commandBuffer) const
{
	VkBuffer vertexBuffers[] = { vertexBuffer };
	VkDeviceSize offsets[] = { 0 };
	vkCmdBindVertexBuffers(commandBuffer, 0, 1, vertexBuffers, offsets);
	vkCmdBindIndexBuffer(commandBuffer, indexBuffer, 0, VK_INDEX_TYPE_UINT16);
}