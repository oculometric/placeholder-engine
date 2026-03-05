# CMakeList.txt : CMake project for project-placeholder, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project(demo)

add_subdirectory("engine")

file(GLOB SOURCE_FILES
	"demo/*.h"
	"demo/*.cpp")
include_directories("engine/inc"
					"lib/glm")
add_executable(demo ${SOURCE_FILES})
target_link_libraries(demo engine)
add_dependencies(demo packager)

file(GLOB RESOURCE_FILES "")

add_custom_target(package_game
  COMMAND packager "game.pack" ${RESOURCE_FILES}
  WORKING_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/demo
)
add_dependencies(demo package_game)

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET demo PROPERTY CXX_STANDARD 20)
endif()
