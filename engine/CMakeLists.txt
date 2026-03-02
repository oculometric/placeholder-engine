cmake_minimum_required (VERSION 3.8)
project (engine)

include_directories(inc)
file(GLOB SOURCE_FILES
	"inc/*.h"
	"src/*.cpp")
add_library(engine STATIC ${SOURCE_FILES})

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET engine PROPERTY CXX_STANDARD 20)
endif()