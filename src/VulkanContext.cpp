#define GLFW_INCLUDE_VULKAN
#include "VulkanContext.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

VulkanContext::VulkanContext(GLFWwindow* window)
{
	logger = spdlog::get("VulkanContext");
	if (!logger)
	{
		logger = spdlog::stdout_color_mt("VulkanContext");
	}

	logger->info("Creating Vulkan Context");

	try
	{
		createInstance();
		createSurface(window);
		selectPhysicalDevice();
	}
	catch (const std::exception& e)
	{
		logger->critical("VulkanContext initialization failed: {}", e.what());
		throw; // Rethrow the exception after logging
	}
}

VulkanContext::~VulkanContext()
{
	logger->info("Destroying Vulkan context");

	if (instance)
	{
		if (surface)
		{
			vkDestroySurfaceKHR(instance, surface, nullptr);
			logger->debug("Vulkan surface destroyed");
		}
		vkDestroyInstance(instance, nullptr);
		logger->debug("Vulkan instance destroyed");
	}
}

void VulkanContext::createInstance()
{
	logger->debug("Creating Vulkan instance");

	VkApplicationInfo appInfo = {};
	appInfo.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
	appInfo.pApplicationName = "Vulkan Physics Sandbox";
	appInfo.applicationVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.pEngineName = "No Engine";
	appInfo.engineVersion = VK_MAKE_VERSION(1, 0, 0);
	appInfo.apiVersion = VK_API_VERSION_1_0;

	uint32_t glfwExtensionCount = 0;
	const char** glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

	VkInstanceCreateInfo createInfo = {};
	createInfo.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
	createInfo.pApplicationInfo = &appInfo;
	createInfo.enabledExtensionCount = glfwExtensionCount;
	createInfo.ppEnabledExtensionNames = glfwExtensions;
	createInfo.enabledLayerCount = 0; // No validation layers for simplicity

	if (vkCreateInstance(&createInfo, nullptr, &instance) != VK_SUCCESS)
	{
		logger->critical("Failed to create Vulkan instance");
		throw std::runtime_error("Vulkan instance creation failed");
	}
	logger->info("Vulkan instance created");
}

void VulkanContext::createSurface(GLFWwindow* window)
{
	if (glfwCreateWindowSurface(instance, window, nullptr, &surface) != VK_SUCCESS)
	{
		logger->error("Failed to create window surface");
		throw std::runtime_error("Failed to create window surface");
	}
}

void VulkanContext::selectPhysicalDevice()
{
	logger->debug("Selecting physical device (GPU)");

	uint32_t deviceCount = 0;
	vkEnumeratePhysicalDevices(instance, &deviceCount, nullptr);
	if (deviceCount == 0)
	{
		logger->error("Failed to find GPUs with Vulkan support");
		throw std::runtime_error("No Vulkan-capable GPU found");
	}

	std::vector<VkPhysicalDevice> devices(deviceCount);
	vkEnumeratePhysicalDevices(instance, &deviceCount, devices.data());
	logger->info("Number of Vulkan-capable devices: {}", deviceCount);
	physicalDevice = devices[0]; // Just pick the first device for simplicity

	// Find queue families
	uint32_t queueFamilyCount = 0;
	vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, nullptr); // Get the "workshops" the GPU has
	std::vector<VkQueueFamilyProperties> queueFamilies(queueFamilyCount); // Create vector of the size of the number of "workshops"
	vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilies.data()); // Get the properties of each "workshop"

	// Find a queue family that supports graphics and presentation
	for (uint32_t i = 0; i < queueFamilyCount; i++)
	{
		if (queueFamilies[i].queueFlags & VK_QUEUE_GRAPHICS_BIT)
		{
			graphicsQueueFamily = i;
		}
		VkBool32 presentSupport = false;
		vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, surface, &presentSupport);
		if (presentSupport)
		{
			presentQueueFamily = i;
		}
		if (graphicsQueueFamily >= 0 && presentQueueFamily >= 0)
		{
			break; // Found both required queue families
		}
	}

	if (graphicsQueueFamily < 0 || presentQueueFamily < 0)
	{
		logger->error("Failed to find required queue families");
		throw std::runtime_error("Required queue families not found");
	}
	
	VkPhysicalDeviceProperties props;
	vkGetPhysicalDeviceProperties(physicalDevice, &props);
	logger->info("Selected GPU: {}", props.deviceName);

}