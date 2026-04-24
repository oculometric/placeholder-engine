cmake_minimum_required(VERSION 3.10)

project(jetball)

file(GLOB SOURCE_FILES
	"*.cpp"
)

add_executable(jetball ${SOURCE_FILES})

set_property(TARGET jetball PROPERTY LINKER_LANGUAGE CXX)
set_property(TARGET jetball PROPERTY CXX_STANDARD 20)

target_include_directories(jetball
	PRIVATE "${CMAKE_SOURCE_DIR}/engine/inc"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib/glm"
	PRIVATE "${CMAKE_SOURCE_DIR}/lib"
)
add_dependencies(jetball placeholder-engine)
if (WIN32)
target_link_libraries(jetball "${CMAKE_BINARY_DIR}/placeholder-engine/engine.lib")
else()
target_link_libraries(jetball "${CMAKE_BINARY_DIR}/placeholder-engine/libengine.so")
endif()
# if(WIN32)
# else()
# 	find_package(glfw3 3.4 REQUIRED)
# 	target_link_libraries(demo glfw)
# endif()

set(JETBALL_RESOURCES $<TARGET_FILE:jetball> "${CMAKE_CURRENT_BINARY_DIR}/jetball.pack" PARENT_SCOPE)
pack_resources(
	jetball
	"${CMAKE_CURRENT_SOURCE_DIR}/res"
	"${CMAKE_CURRENT_BINARY_DIR}/jetball.pack"
)
copy_dlls(jetball "${CMAKE_CURRENT_BINARY_DIR}")