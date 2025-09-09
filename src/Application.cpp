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
		glm::mat4 mvp = glm::mat4(1.0f); // Identity matrix for now
		vulkanContext->drawFrame(mvp);
	}
	vkDeviceWaitIdle(vulkanContext->getDevice()); // Ensure all operations are finished before exiting
}