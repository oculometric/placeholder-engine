cmake_minimum_required(VERSION 3.10)

# compile the shaders
if(WIN32)
	set(glslc_executable "${CMAKE_SOURCE_DIR}/lib/Vulkan/glslc.exe")
else()
	set(glslc_executable "glslc")
endif()

file(GLOB RES_ENGINE
	"*.*"
	"*/*.*"
	"*/*/*.*"
)

list(FILTER RES_ENGINE
	EXCLUDE
	REGEX "engine/*.log"
)

list(FILTER RES_ENGINE
	EXCLUDE
	REGEX "CMakeLists.txt"
)

file(GLOB SHADER_FILES
	"shaders/*.vert"
	"shaders/*.frag"
)

foreach(source IN LISTS SHADER_FILES)
	get_filename_component(FILENAME ${source} NAME)
	add_custom_command(
		COMMAND ${glslc_executable} -o
			${CMAKE_CURRENT_SOURCE_DIR}/shaders/${FILENAME}.spv ${source}
		OUTPUT ${CMAKE_CURRENT_SOURCE_DIR}/shaders/${FILENAME}.spv
		DEPENDS ${source}
		COMMENT "Compiling ${FILENAME}"
	)
	list(APPEND SPV_SHADERS "shaders/${FILENAME}.spv")
	list(APPEND RES_ENGINE "shaders/${FILENAME}.spv")
endforeach()

set(ENGINE_PACKAGE ${CMAKE_CURRENT_BINARY_DIR}/engine.pack)
add_custom_command(
	OUTPUT ${ENGINE_PACKAGE}
	COMMAND packager ${ENGINE_PACKAGE} ${RES_ENGINE}
	WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}
	DEPENDS ${SPV_SHADERS}
	COMMAND ${CMAKE_COMMAND} -E rm ${SPV_SHADERS}
	COMMENT "Packaging engine assets"
)
add_custom_target(engine-pack DEPENDS ${ENGINE_PACKAGE})
