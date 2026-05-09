cmake_minimum_required(VERSION 3.10)

project(2DGame)

file(GLOB SOURCE_FILES
	"*.cpp"
)

add_executable(2DGame ${SOURCE_FILES})

set_property(TARGET 2DGame PROPERTY LINKER_LANGUAGE CXX)
set_property(TARGET 2DGame PROPERTY CXX_STANDARD 20)

target_include_directories(2DGame
	PRIVATE "${CMAKE_SOURCE_DIR}/engine/inc"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib/glm"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib/asio/include"
)
add_dependencies(2DGame placeholder-engine)
if (WIN32)
target_link_libraries(2DGame "${CMAKE_BINARY_DIR}/placeholder-engine/engine.lib")
else()
target_link_libraries(2DGame "${CMAKE_BINARY_DIR}/placeholder-engine/libengine.so")
target_link_options(2DGame PRIVATE -rpath $ORIGIN)
endif()

set(2DGAME_RESOURCES $<TARGET_FILE:2DGame> "${CMAKE_CURRENT_BINARY_DIR}/2DGame.pack" PARENT_SCOPE)
pack_resources(
	2DGame
	"${CMAKE_CURRENT_SOURCE_DIR}/res"
	"${CMAKE_CURRENT_BINARY_DIR}/2DGame.pack"
)
copy_dlls(2DGame "${CMAKE_CURRENT_BINARY_DIR}")