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
add_library(engine SHARED ${SOURCE_FILES} "src/component/ui_translator.cpp")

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
		"../lib/asio/include"
		"../lib"
		"inc"
)

# we need to link against some static libraries, glfw and vulkan
if(WIN32)
	#if(NOT XR_BUILD)
		target_link_libraries(engine
			PRIVATE "${CMAKE_SOURCE_DIR}/lib/GLFW/lib-vc2019/glfw3.lib"
		)
	#endif()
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
	target_link_options(engine PRIVATE -rpath $ORIGIN)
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

# function takes three arguments:
# - target which should depend on the resources
# - directory which provides the resources
# - pack file output
function(pack_resources)

	# compile the shaders
	if(WIN32)
		set(glslc_executable "${CMAKE_SOURCE_DIR}/lib/Vulkan/glslc.exe")
	else()
		set(glslc_executable "glslc")
	endif()

	file(GLOB RES_FILES
		"${ARGV1}/*.*"
		"${ARGV1}/*/*.*"
		"${ARGV1}/*/*/*.*"
	)

	list(FILTER RES_FILES
		EXCLUDE
		REGEX ".*/engine/.*.log"
	)

	list(FILTER RES_FILES
		EXCLUDE
		REGEX ".*/CMakeLists.txt"
	)

	file(GLOB SHADER_FILES
		"${ARGV1}/*.vert"
		"${ARGV1}/*.frag"
		"${ARGV1}/*/*.vert"
		"${ARGV1}/*/*.frag"
		"${ARGV1}/*/*/*.vert"
		"${ARGV1}/*/*/*.frag"
	)

	foreach(source IN LISTS SHADER_FILES)
		get_filename_component(FILENAME ${source} NAME)
		add_custom_command(
			COMMAND ${glslc_executable} -o ${source}.spv ${source}
			OUTPUT ${source}.spv
			DEPENDS ${source}
			COMMENT "Compiling ${FILENAME}"
		)
		list(APPEND SPV_SHADERS "${source}.spv")
		list(APPEND RES_FILES "${source}.spv")
	endforeach()

	add_custom_command(
		OUTPUT ${ARGV2}
		COMMAND packager ${ARGV2} ${RES_FILES}
		WORKING_DIRECTORY ${ARGV1}
		DEPENDS ${SPV_SHADERS}
		DEPENDS ${RES_FILES}
		COMMAND ${CMAKE_COMMAND} -E rm -f ${SPV_SHADERS} "dummy.spv"
		COMMENT "Packaging assets for ${ARGV0} (${ARGV1} -> ${ARGV2})"
	)
	add_custom_target(${ARGV0}-pack
		COMMAND packager ${ARGV2} ${RES_FILES}
		WORKING_DIRECTORY ${ARGV1}
		DEPENDS ${SPV_SHADERS}
		DEPENDS ${RES_FILES}
		COMMAND ${CMAKE_COMMAND} -E rm -f ${SPV_SHADERS} "dummy.spv"
		COMMENT "Packaging assets for ${ARGV0} (${ARGV1} -> ${ARGV2})"
	)
	add_dependencies(${ARGV0} ${ARGV0}-pack)

endfunction()

# produces engine.pack
pack_resources(
	engine
	"${CMAKE_CURRENT_SOURCE_DIR}/res"
	"${CMAKE_CURRENT_BINARY_DIR}/engine.pack"
)

if(WIN32)
	set(STEAM_LIB
		"${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/win64/steam_api64.dll"
	)
else()
	set(STEAM_LIB
		"${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/linux64/libsteam_api.so"
	)
endif()

# produces the placeholder-engine combined output
file(MAKE_DIRECTORY "${CMAKE_BINARY_DIR}/placeholder-engine/")
add_custom_target(placeholder-engine ALL
	BYPRODUCTS "${CMAKE_BINARY_DIR}/placeholder-engine/engine.lib"
	BYPRODUCTS "${CMAKE_BINARY_DIR}/placeholder-engine/libengine.so"
	DEPENDS engine
	DEPENDS packager
	DEPENDS engine-pack
	COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:engine>
		$<TARGET_IMPORT_FILE:engine> $<TARGET_LINKER_FILE:engine> "engine.pack"
		$<TARGET_FILE:packager> ${STEAM_LIB} "${CMAKE_BINARY_DIR}/placeholder-engine/"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_CURRENT_SOURCE_DIR}/inc/"
		"${CMAKE_BINARY_DIR}/placeholder-engine/include/"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/lib/glm/glm/"
		"${CMAKE_BINARY_DIR}/placeholder-engine/include/glm/"
	COMMAND ${CMAKE_COMMAND} -E copy_directory "${CMAKE_SOURCE_DIR}/lib/imgui/"
		"${CMAKE_BINARY_DIR}/placeholder-engine/include/imgui/"
)

function(copy_dlls)
	set(COPY_DLL_PACK "${CMAKE_BINARY_DIR}/placeholder-engine/engine.pack")
	if(WIN32)
		set(COPY_DLL_ENGINE "${CMAKE_BINARY_DIR}/placeholder-engine/engine.dll")
		set(COPY_DLL_STEAM "${CMAKE_BINARY_DIR}/placeholder-engine/steam_api64.dll")
	else()
		set(COPY_DLL_ENGINE "${CMAKE_BINARY_DIR}/placeholder-engine/libengine.so")
		set(COPY_DLL_STEAM "${CMAKE_BINARY_DIR}/placeholder-engine/libsteam_api.so")
	endif()
	add_custom_target(${ARGV0}-dlls
		COMMAND ${CMAKE_COMMAND} -E copy ${COPY_DLL_PACK} ${COPY_DLL_ENGINE}
			${COPY_DLL_STEAM} "${ARGV1}/"
		DEPENDS placeholder-engine
	)
	add_dependencies(${ARGV0} ${ARGV0}-dlls)
endfunction()