#pragma once
#include "Window.h"
#include "VulkanContext.h"


class Application
{
public:
	Application();
	~Application();

	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	void run();

private:
	Window* window;
	VulkanContext* vulkanContext;
};