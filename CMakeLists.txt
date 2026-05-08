cmake_minimum_required(VERSION 3.10)

project(placeholder-demos)

add_subdirectory("engine")

add_subdirectory("demo")
add_subdirectory("jetball")
add_subdirectory("2DGame")

project(exporting)

set(EXPORT_DIR "${CMAKE_BINARY_DIR}/exported")

file(MAKE_DIRECTORY ${EXPORT_DIR})
string(TIMESTAMP TODAY "%d_%m_%Y %H.%M.%S")
set(ZIP_COMMAND "tar")
if(WIN32)
	set(PLATFORM Windows)
	set(TAR_OPTIONS -caf)
	set(TAR_OUTPUT "${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.zip")
else()
	set(PLATFORM Linux)
	set(TAR_OPTIONS -czf)
	set(TAR_OUTPUT
		"${CMAKE_SOURCE_DIR}/ProjectPlaceholder-${PLATFORM}-${TODAY}.tar.gz"
	)
endif()

add_custom_target(prepare-export
	COMMAND ${CMAKE_COMMAND} -E copy ${DEMO_RESOURCES} ${JETBALL_RESOURCES} ${2DGAME_RESOURCES} "${EXPORT_DIR}/"
	DEPENDS jetball
	DEPENDS demo
	DEPENDS 2DGame
)
copy_dlls(prepare-export ${EXPORT_DIR})

add_custom_target(export
	COMMAND ${ZIP_COMMAND} ${TAR_OPTIONS} ${TAR_OUTPUT} "exported" "placeholder-engine"
	DEPENDS prepare-export
	COMMENT "Generating exported zip..."
)
