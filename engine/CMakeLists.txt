cmake_minimum_required (VERSION 3.8)

# this is the engine project
project (engine)

# these are the files we'll compile. the *.cpp etc are wildcards that automatically collect all of the relevant files
file(GLOB SOURCE_FILES
	"src/*.cpp"
	"src/*/*.cpp"
	"src/*/*/*.cpp"
	"../lib/imgui/src/*.cpp")

# these are shaders that need compiling
file(GLOB SHADER_FILES
  "res/*.vert"
  "res/*.frag")

# compile the shaders
add_subdirectory("res/shaders")

# these allow us to #include <thing> from these library directories
include_directories("../lib/glm"
					"../lib/Vulkan/Include"
					"../lib/imgui"
					"../lib/imgui/backends"
					"../lib"
					"inc")
					
					
# our build target is a static library called engine.lib
add_library(engine STATIC ${SOURCE_FILES} "inc/eventmanager.h" )
add_dependencies(engine shaders)
					
if(XR_BUILD)
	list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
	include(FetchContent)
	set(BUILD_API_LAYERS
			ON
			CACHE INTERNAL "Use OpenXR layers"
	)
	set(BUILD_TESTS
			OFF
			CACHE INTERNAL "Build tests"
	)
	FetchContent_Declare(
		OpenXR
		EXCLUDE_FROM_ALL
		DOWNLOAD_EXTRACT_TIMESTAMP
		URL_HASH MD5=f52248ef83da9134bec2b2d8e0970677
		URL https://github.com/KhronosGroup/OpenXR-SDK-Source/archive/refs/tags/release-1.1.49.tar.gz
		SOURCE_DIR
		openxr
	)
	FetchContent_MakeAvailable(OpenXR)

	include_directories("${openxr_SOURCE_DIR}/src/common"
						"${openxr_SOURCE_DIR}/external/include")

	add_dependencies(engine XrApiLayer_core_validation)
	target_link_libraries(engine PRIVATE openxr_loader)
	link_libraries(openxr_loader)

	target_compile_definitions(engine PUBLIC XR_RENDERING)
endif()

# we need to link against some static libraries, glfw and vulkan
if(WIN32)
if(NOT XR_BUILD)
	target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/GLFW/lib-vc2019/glfw3.lib")
endif()
	target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/win64/steam_api64.lib")
	target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/Vulkan/Lib/vulkan-1.lib")
else()
	find_package(glfw3 3.4 REQUIRED)
	target_link_libraries(engine PRIVATE "${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/linux64/libsteam_api.so")
	target_link_libraries(engine pthread)
	target_link_libraries(engine glfw)
	target_link_libraries(engine vulkan)
	target_link_libraries(engine dl)
	target_link_libraries(engine X11)
	target_link_libraries(engine Xrandr)
	target_link_libraries(engine Xi)
endif()

# make sure we're compiling to C++20
set_property(TARGET engine PROPERTY LINKER_LANGUAGE CXX)
if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET engine PROPERTY CXX_STANDARD 20)
endif()

add_subdirectory("packager")

add_custom_target(copy_assets
    COMMAND ${CMAKE_COMMAND} -E copy_directory ${CMAKE_CURRENT_SOURCE_DIR}/res ${CMAKE_CURRENT_BINARY_DIR}/res
)

file(GLOB ENGINE_RESOURCE_FILES
	"${CMAKE_CURRENT_SOURCE_DIR}/res/audio/*.wav"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/*.txt"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/json/*.json"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/models/*.obj"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*/*.png"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*/*.jpg"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*/*.jpeg"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*/*.bmp"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*.png"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*.jpg"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*.jpeg"
	"${CMAKE_CURRENT_SOURCE_DIR}/res/textures/*.bmp")

foreach(source IN LISTS ENGINE_RESOURCE_FILES)
	set(file_temp ${source})
	cmake_path(RELATIVE_PATH file_temp BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/")
	cmake_path(APPEND file_temp "${CMAKE_CURRENT_BINARY_DIR}" "${file_temp}")
	list(APPEND ENGINE_RESOURCES_COPIED ${file_temp})
endforeach()

file(GLOB SHADER_FILES
  "${CMAKE_CURRENT_SOURCE_DIR}/res/shaders/*.vert"
  "${CMAKE_CURRENT_SOURCE_DIR}/res/shaders/*.frag")

foreach(source IN LISTS SHADER_FILES)
	set(file_temp ${source})
	cmake_path(RELATIVE_PATH file_temp BASE_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/")
	cmake_path(APPEND file_temp "${CMAKE_CURRENT_BINARY_DIR}" "${file_temp}.spv")
	list(APPEND ENGINE_RESOURCES_COPIED ${file_temp})
endforeach()

set(ENGINE_PACKAGE_OUTPUT ${CMAKE_BINARY_DIR}/engine.pack)
add_custom_target(package_engine
	COMMAND packager ${ENGINE_PACKAGE_OUTPUT} ${ENGINE_RESOURCES_COPIED}
	
	WORKING_DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/res
)

add_dependencies(package_engine copy_assets)
add_dependencies(package_engine shaders)
add_dependencies(engine package_engine)
add_dependencies(engine copy_dlls)