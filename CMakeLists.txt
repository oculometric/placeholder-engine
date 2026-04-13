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
					"lib/glm"
					"lib"
          "lib/imgui")
add_executable(demo ${SOURCE_FILES})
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

add_custom_target(copy_dlls ALL
	COMMAND ${CMAKE_COMMAND} -E copy "${CMAKE_SOURCE_DIR}/lib/steamworks/redistributable_bin/win64/steam_api64.dll" "${CMAKE_BINARY_DIR}/steam_api64.dll"
)

add_dependencies(demo package_game)
add_dependencies(demo copy_dlls)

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