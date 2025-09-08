#pragma once

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <memory>

namespace spdlog
{
	class logger;
}

class VulkanContext
{
public:
	VulkanContext(GLFWwindow* window);
	~VulkanContext();

	VulkanContext(const VulkanContext&) = delete;
	VulkanContext& operator=(const VulkanContext&) = delete;

	VkInstance getInstance() const { return instance; }
	VkSurfaceKHR getSurface() const { return surface; }
	VkPhysicalDevice getPhysicalDevice() const { return physicalDevice; }
	uint32_t getGraphicsQueueFamilyIndex() const { return graphicsQueueFamily; }
	uint32_t getPresentQueueFamilyIndex() const { return presentQueueFamily; }

private:
	VkInstance instance;
	VkSurfaceKHR surface;
	VkPhysicalDevice physicalDevice;
	uint32_t graphicsQueueFamily;
	uint32_t presentQueueFamily;

	std::shared_ptr<spdlog::logger> logger;

	void createInstance();
	void createSurface(GLFWwindow* window);
	void selectPhysicalDevice();
};