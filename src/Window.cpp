#include "Window.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

Window::Window(int width, int height, const std::string& title)
{
	logger = spdlog::get("Window");
	if (!logger)
	{
		logger = spdlog::stdout_color_mt("Window");
	}

	logger->info("Creating window: {} ({}x{})", title, width, height);


	if (!glfwInit())
	{
		logger->error("Failed to initialzie GLFW");
		throw std::runtime_error("GLFW initialization failed");
	}
	logger->debug("GLFW Initialized");

	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API); // No OpenGL context

	window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
	if (!window)
	{
		logger->error("Failed to create GLFW window");
		glfwTerminate();
		throw std::runtime_error("GLFW window creation failed");
	}
	logger->debug("GLFW window created successfully");
}

Window::~Window()
{
	if (window)
	{
		logger->info("Destroying window");
		glfwDestroyWindow(window);
	}
	logger->debug("Terminating GLFW");
	glfwTerminate();
}