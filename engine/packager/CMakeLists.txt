cmake_minimum_required (VERSION 3.8)

project(packager)

file(GLOB SOURCE_FILES
	"main.cpp"
	"../src/mainengine/filesystem.cpp"
	"../src/logger/logger.cpp")
include_directories("${CMAKE_SOURCE_DIR}/engine/inc"
					"${CMAKE_SOURCE_DIR}/lib/glm")
add_executable(packager ${SOURCE_FILES})

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET packager PROPERTY CXX_STANDARD 20)
endif()