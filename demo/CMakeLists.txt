cmake_minimum_required(VERSION 3.10)

project(demo)

file(GLOB SOURCE_FILES
	"*.cpp"
)

add_executable(demo ${SOURCE_FILES})

set_property(TARGET demo PROPERTY LINKER_LANGUAGE CXX)
set_property(TARGET demo PROPERTY CXX_STANDARD 20)

target_include_directories(demo
	PRIVATE "${CMAKE_SOURCE_DIR}/engine/inc"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib/glm"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib"
)
add_dependencies(demo placeholder-engine)
if (WIN32)
target_link_libraries(demo "${CMAKE_BINARY_DIR}/placeholder-engine/engine.lib")
else()
target_link_libraries(demo "${CMAKE_BINARY_DIR}/placeholder-engine/libengine.so")
endif()
# if(WIN32)
# else()
# 	find_package(glfw3 3.4 REQUIRED)
# 	target_link_libraries(demo glfw)
# endif()

set(DEMO_RESOURCES $<TARGET_FILE:demo> "${CMAKE_CURRENT_BINARY_DIR}/demo.pack" PARENT_SCOPE)
pack_resources(
	demo
	"${CMAKE_CURRENT_SOURCE_DIR}/res"
	"${CMAKE_CURRENT_BINARY_DIR}/demo.pack"
)
copy_dlls(demo "${CMAKE_CURRENT_BINARY_DIR}")