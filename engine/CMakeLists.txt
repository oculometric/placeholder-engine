cmake_minimum_required(VERSION 3.10)

# ======================= PROJECT 'engine' ============================
project(engine)

# these are the files we'll compile. the *.cpp etc are wildcards that automatically collect all of the relevant files
file(GLOB SOURCE_FILES
	"src/*.cpp"
	"src/*/*.cpp"
	"src/*/*/*.cpp"
	"../lib/imgui/src/*.cpp"
)

# produces engine.dll, engine.exp, engine.lib
set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
add_library(engine SHARED ${SOURCE_FILES})

# make sure we're compiling to C++20
set_property(TARGET engine PROPERTY LINKER_LANGUAGE CXX)
set_property(TARGET engine PROPERTY CXX_STANDARD 20)

# these allow us to #include <thing> from these library directories
target_include_directories(engine
	PRIVATE
		"../lib/glm"
		"../lib/Vulkan/Include"
		"../lib/imgui"
		"../lib/imgui/backends"
		"../lib"
		"inc"
)

# we need to link against some static libraries, glfw and vulkan
if(WIN32)
	if(NOT XR_BUILD)
		target_link_libraries(engine
			PRIVATE "${CMAKE_SOURCE_DIR}/lib/GLFW/lib-vc2019/glfw3.lib"
		)
	endif()
	target_link_libraries(engine
		PRIVATE
			"${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/win64/steam_api64.lib"
			"${CMAKE_SOURCE_DIR}/lib/Vulkan/Lib/vulkan-1.lib"
	)
else()
	find_package(glfw3 3.4 REQUIRED)
	target_link_libraries(engine
		PRIVATE
			"${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/linux64/libsteam_api.so"
			pthread
			glfw
			vulkan
			dl
			X11
			Xrandr
			Xi
	)
endif()

if(XR_BUILD)
	list(APPEND CMAKE_MODULE_PATH "${CMAKE_SOURCE_DIR}/cmake")
	include(FetchContent)
	set(
		BUILD_API_LAYERS
		ON
		CACHE
			INTERNAL
			"Use OpenXR layers"
	)
	set(
		BUILD_TESTS
		OFF
		CACHE
			INTERNAL
			"Build tests"
	)
	FetchContent_Declare(
		OpenXR
		EXCLUDE_FROM_ALL
		DOWNLOAD_EXTRACT_TIMESTAMP
		URL_HASH
		MD5=f52248ef83da9134bec2b2d8e0970677
		URL
		https://github.com/KhronosGroup/OpenXR-SDK-Source/archive/refs/tags/release-1.1.49.tar.gz
		SOURCE_DIR
		openxr
	)
	FetchContent_MakeAvailable(OpenXR)

	target_include_directories(engine
		PRIVATE
			"${openxr_SOURCE_DIR}/src/common"
			"${openxr_SOURCE_DIR}/external/include"
	)

	add_dependencies(engine XrApiLayer_core_validation)
	target_link_libraries(engine PRIVATE openxr_loader)

	target_compile_definitions(engine PUBLIC XR_RENDERING)
endif()

# produces packager
add_subdirectory("packager")

# produces engine.pack
add_subdirectory("res")
add_dependencies(engine engine-pack)

if(WIN32)
	set(STEAM_LIB "${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/win64/steam_api64.dll")
else()
	set(STEAM_LIB "${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/linux64/libsteam_api.so")
endif()

# produces the placeholder-engine combined output
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/placeholder-engine/")
add_custom_target(placeholder-engine ALL
	DEPENDS engine
	DEPENDS packager
	DEPENDS engine-pack
	COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:engine>
		$<TARGET_IMPORT_FILE:engine> $<TARGET_LINKER_FILE:engine> "res/engine.pack"
		$<TARGET_FILE:packager> ${STEAM_LIB} "${CMAKE_BINARY_DIR}/placeholder-engine/"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/inc/" "${CMAKE_BINARY_DIR}/placeholder-engine/include/"
)