#include "Application.h"
#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>

int main()
{
	auto console_logger = spdlog::stdout_color_mt("VulkanPhysicsSandbox");
	spdlog::set_level(spdlog::level::debug); 

	console_logger->info("=== Starting Vulkan Physics Sandbox Application ===");

	try
	{
		Application app;
		app.run();
	}
	catch (const std::exception& e)
	{
		spdlog::critical("Application encountered a critical error: {}", e.what());
		return EXIT_FAILURE;
	}

	return EXIT_SUCCESS;
}