cmake_minimum_required (VERSION 3.10)

project(demo)

add_subdirectory("engine")

file(GLOB SOURCE_FILES
	"demo/*.h"
	"demo/*.cpp")
include_directories("engine/inc"
					"lib/glm"
					"lib"
          "lib/imgui")
add_executable(demo ${SOURCE_FILES})
add_dependencies(demo placeholder-engine)
target_link_libraries(demo engine)
if (WIN32)
else()
  find_package(glfw3 3.4 REQUIRED)
	target_link_libraries(demo glfw)
endif()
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

project(exporting)

message("Generating exported zip...")
string(TIMESTAMP TODAY "%d_%m_%Y %H.%M.%S")
set(ENGINE_PACKAGE_OUTPUT ${CMAKE_BINARY_DIR}/engine.pack)
set(ZIP_COMMAND "tar")
if (WIN32)
  set(PLATFORM Windows)
  set(GAME_EXE_PATH ${CMAKE_BINARY_DIR}/demo.exe)
  set(TAR_OPTIONS -caf)
  set(TAR_OUTPUT ${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.zip)
else()
  set(PLATFORM Linux)
  set(GAME_EXE_PATH ${CMAKE_BINARY_DIR}/demo)
  set(TAR_OPTIONS -cf)
  set(TAR_OUTPUT ${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.tar)
endif()
cmake_path(GET GAME_EXE_PATH FILENAME GAME_EXE)
cmake_path(GET ENGINE_PACKAGE_OUTPUT FILENAME ENGINE_PACK)

add_custom_target(export
  COMMAND ${ZIP_COMMAND} ${TAR_OPTIONS} ${TAR_OUTPUT} ${ENGINE_PACK} ${GAME_EXE}
)
add_dependencies(export demo)