#include <GLFW/glfw3.h>
#include <iostream>

int main()
{
	if (!glfwInit())
	{
		std::cerr << "Failed to inititalzie GLFW\n";
		return -1;
	}

	// No OpenGL context
	glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

	// Create window
	GLFWwindow* window = glfwCreateWindow(800, 600, "Vulkan Physics Sandbox", nullptr, nullptr);
	if (!window)
	{
		std::cerr << "Failed to create GLFW window\n";
		glfwTerminate();
		return -1;
	}

	// Main loop: Keep window open until user closes it
	while (!glfwWindowShouldClose(window))
	{
		glfwPollEvents();
	}


	// Cleanup
	glfwDestroyWindow(window);
	glfwTerminate();
	return 0;
}