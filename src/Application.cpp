#include "Application.h"

Application::Application()
{
	window = new Window(800, 600, "Vulkan Physics Sandbox");
	vulkanContext = new VulkanContext(window->getGLFWwindow());
}

Application::~Application()
{
	delete vulkanContext;
	delete window;
}

void Application::run()
{
	while (!window->shouldClose())
	{
		window->pollEvents();
		vulkanContext->drawFrame();
	}
	vkDeviceWaitIdle(vulkanContext->getDevice()); // Ensure all operations are finished before exiting
}