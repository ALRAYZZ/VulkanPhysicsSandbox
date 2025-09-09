#pragma once

#include <vulkan/vulkan.h>
#include <GLFW/glfw3.h>
#include <vector>
#include <glm/glm.hpp>
#include <memory>
#include <glm/gtc/matrix_transform.hpp>

namespace spdlog
{
	class logger;
}

class Cube; 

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

	VkPipeline getGraphicsPipeline() const { return graphicsPipeline; }
	VkPipelineLayout getPipelineLayout() const { return pipelineLayout; }
	VkDescriptorSet getDescriptorSet() const { return descriptorSet; }

	void drawFrame(const glm::mat4& mvp);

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

	VkPipelineLayout pipelineLayout;
	VkPipeline graphicsPipeline;
	std::vector<VkFramebuffer> swapChainFrameBuffers;
	VkCommandPool commandPool;
	std::vector<VkCommandBuffer> commandBuffers;
	VkSemaphore imageAvailableSemaphore;
	VkSemaphore renderFinishedSemaphore;
	VkFence inFlightFence;

	VkBuffer uniformBuffer;
	VkDeviceMemory uniformBufferMemory;
	VkDescriptorSetLayout descriptorSetLayout;
	VkDescriptorPool descriptorPool;
	VkDescriptorSet descriptorSet;

	std::unique_ptr<Cube> cube;

	std::shared_ptr<spdlog::logger> logger;

	void createInstance();
	void createSurface(GLFWwindow* window);
	void selectPhysicalDevice();
	void createLogicalDevice();
	void createSwapChain(GLFWwindow* window);
	void createImageViews();
	void createRenderPass();
	void createGraphicsPipeline();
	void createFramebuffers();
	void createCommandPool();
	void createCommandBuffers();
	void createSyncObjects();
	void createUniformBuffers();
	void createDescriptorSetLayout();
	void createDescriptorPool();
	void createDescriptorSets();
};