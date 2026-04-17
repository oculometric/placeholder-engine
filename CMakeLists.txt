cmake_minimum_required(VERSION 3.10)

project(placeholder-demos)

add_subdirectory("engine")

add_subdirectory("demo")
add_subdirectory("jetball")

project(exporting)

set(EXPORT_DIR "${CMAKE_BINARY_DIR}/exported")

file(MAKE_DIRECTORY ${EXPORT_DIR})
string(TIMESTAMP TODAY "%d_%m_%Y %H.%M.%S")
set(ZIP_COMMAND "tar")
if(WIN32)
	set(PLATFORM Windows)
	set(TAR_OPTIONS -caf)
	set(TAR_OUTPUT ${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.zip)
else()
	set(PLATFORM Linux)
	set(TAR_OPTIONS -cfz)
	set(TAR_OUTPUT
		${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.tar.gz
	)
endif()
add_custom_target(export
	COMMAND ${CMAKE_COMMAND} -E copy ${DEMO_RESOURCES} ${JETBALL_RESOURCES} ${EXPORT_DIR}
	COMMAND ${ZIP_COMMAND} ${TAR_OPTIONS} ${TAR_OUTPUT} "exported" "placeholder-engine"
	DEPENDS demo
	DEPENDS jetball
  DEPENDS placeholder-engine
	COMMENT "Generating exported zip..."
)
copy_dlls(export ${EXPORT_DIR})
