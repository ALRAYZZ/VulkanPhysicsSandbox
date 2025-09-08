cmake_minimum_required(VERSION 3.10)
project(VulkanPhysicsSandbox)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find Vulkan
find_package(Vulkan REQUIRED)

# Find spdlog
find_package(spdlog CONFIG REQUIRED)

# Setting paths
set(GLFW_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/glfw-3.4.bin.WIN64")
set(GLM_ROOT "${CMAKE_CURRENT_SOURCE_DIR}/external/glm")

# Add GLFW manually
include_directories(${GLFW_ROOT}/include)
link_directories(${GLFW_ROOT}/lib-vc2022)
add_library(glfw STATIC IMPORTED)
set_target_properties(glfw PROPERTIES
	IMPORTED_LOCATION "${GLFW_ROOT}/lib-vc2022/glfw3.lib"
)

# Add GLM manually
include_directories(${GLM_ROOT}) # GLM headers on root path

# Add include directories for the project headers
include_directories(${CMAKE_CURRENT_SOURCE_DIR}/include)

# Source files
add_executable(app 
	src/main.cpp
	src/Window.cpp
	src/VulkanContext.cpp
	src/Application.cpp
)


# Define platform-specific macros
target_compile_definitions(app PRIVATE VK_USE_PLATFORM_WIN32_KHR)

# Link libraries
target_link_libraries(app PRIVATE Vulkan::Vulkan)
target_link_libraries(app PRIVATE glfw)
target_link_libraries(app PRIVATE spdlog::spdlog)

# Copy DLLs to output directory
get_target_property(APP_OUTPUT_DIR app RUNTIME_OUTPUT_DIRECTORY)
add_custom_command(TARGET app POST_BUILD
	COMMAND ${CMAKE_COMMAND} -E copy
	"${GLFW_ROOT}/lib-vc2022/glfw3.dll"
	$<TARGET_FILE_DIR:app>
	COMMENT "Copying gldw3.dll to output directory"
)