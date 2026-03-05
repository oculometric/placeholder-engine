cmake_minimum_required (VERSION 3.8)

# this is the engine project
project (engine)

# these are the files we'll compile. the *.cpp etc are wildcards that automatically collect all of the relevant files
file(GLOB SOURCE_FILES
	"src/*.cpp"
	"src/graphics/*.cpp"
	"src/logger/*.cpp"
	"src/mainengine/*.cpp")

# these are shaders that need compiling
file(GLOB SHADER_FILES
  "res/*.vert"
  "res/*.frag")

# compile the shaders
add_subdirectory("res/shaders")

# these allow us to #include <thing> from these library directories
include_directories("../lib/glm"
					"../lib/Vulkan/Include"
					"../lib"
					"inc")

# our build target is a static library called engine.lib
add_library(engine STATIC ${SOURCE_FILES})
add_dependencies(engine shaders)

# we need to link against some static libraries, glfw and vulkan
target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/GLFW/lib-vc2019/glfw3.lib")
target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/Vulkan/Lib/vulkan-1.lib")

# make sure we're compiling to C++20
set_property(TARGET engine PROPERTY LINKER_LANGUAGE CXX)
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET engine PROPERTY CXX_STANDARD 20)
endif()

add_subdirectory("packager")

# copy the rest of the resources to the binary dir....
file(GLOB ENGINE_RESOURCE_FILES "${CMAKE_CURRENT_BINARY_DIR}/res/shaders/*.spv")
add_custom_target(package_engine
  COMMAND packager ${CMAKE_BINARY_DIR}/engine.pack ${ENGINE_RESOURCE_FILES}
  WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/res
)

add_dependencies(package_engine shaders)
add_dependencies(engine package_engine)