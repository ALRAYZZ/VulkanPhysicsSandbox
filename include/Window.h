#pragma once
#include <GLFW/glfw3.h>
#include <string>
#include <memory>

namespace spdlog
{
	class logger;
}

class Window
{
public:
	Window(int width, int height, const std::string& title);
	~Window();

	// Deleted copy constructor and assignment operator to prevent copying
	Window(const Window&) = delete;
	Window& operator=(const Window&) = delete;

	// Public interface
	bool shouldClose() const { return glfwWindowShouldClose(window); }
	void pollEvents() const { glfwPollEvents(); }
	GLFWwindow* getGLFWwindow() const { return window; }

private:
	GLFWwindow* window;
	std::shared_ptr<spdlog::logger> logger;
};