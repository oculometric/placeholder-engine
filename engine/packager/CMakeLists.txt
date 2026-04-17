cmake_minimum_required (VERSION 3.10)

file(GLOB SOURCE_FILES
	"main.cpp"
	"../src/mainengine/filesystem.cpp"
	"../src/logger/logger.cpp")
include_directories("${CMAKE_SOURCE_DIR}/engine/inc"
					"${CMAKE_SOURCE_DIR}/lib/glm")
add_executable(packager ${SOURCE_FILES})

set_property(TARGET engine PROPERTY LINKER_LANGUAGE CXX)
set_property(TARGET packager PROPERTY CXX_STANDARD 20)