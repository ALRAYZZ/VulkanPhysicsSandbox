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
	VkDevice getDevice() const { return device; }
	VkQueue getGraphicsQueue() const { return graphicsQueue; }
	VkQueue getPresentQueue() const { return presentQueue; }
	VkSwapchainKHR getSwapChain() const { return swapChain; }
	VkRenderPass getRenderPass() const { return renderPass; }
	const std::vector<VkFramebuffer>& getSwapChainFramebuffers() const { return swapChainFrameBuffers;	}
	VkCommandPool getCommandPool() const { return commandPool; }
	const std::vector<VkCommandBuffer>& getCommandBuffers() const { return commandBuffers; }

	void drawFrame();

private:
	VkInstance instance;
	VkSurfaceKHR surface;
	VkPhysicalDevice physicalDevice;
	uint32_t graphicsQueueFamily;
	uint32_t presentQueueFamily;
	VkDevice device;
	VkQueue graphicsQueue;
	VkQueue presentQueue;
	VkSwapchainKHR swapChain;
	std::vector<VkImage> swapChainImages;
	VkFormat swapChainImageFormat;
	VkExtent2D swapChainExtent;
	std::vector<VkImageView> swapChainImageViews;
	VkRenderPass renderPass;
	std::vector<VkFramebuffer> swapChainFrameBuffers;
	VkCommandPool commandPool;
	std::vector<VkCommandBuffer> commandBuffers;
	VkSemaphore imageAvailableSemaphore;
	VkSemaphore renderFinishedSemaphore;
	VkFence inFlightFence;

	std::shared_ptr<spdlog::logger> logger;

	void createInstance();
	void createSurface(GLFWwindow* window);
	void selectPhysicalDevice();
	void createLogicalDevice();
	void createSwapChain(GLFWwindow* window);
	void createImageViews();
	void createRenderPass();
	void createFramebuffers();
	void createCommandPool();
	void createCommandBuffers();
	void createSyncObjects();
};