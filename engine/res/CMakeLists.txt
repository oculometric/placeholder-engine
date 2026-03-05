cmake_minimum_required (VERSION 3.8)

# these are shaders that need compiling
file(GLOB SHADER_FILES
  "*.vert"
  "*.frag")

# compile the shaders
find_package(Vulkan REQUIRED COMPONENTS glslc)
find_program(glslc_executable NAMES glslc HINTS Vulkan::glslc)

foreach(source IN LISTS SHADER_FILES)
  get_filename_component(FILENAME ${source} NAME)
  add_custom_command(
    COMMAND
      ${glslc_executable}
      #      -MD -MF ${SHADER_BINARY_DIR}/${FILENAME}.d
      -o ${CMAKE_CURRENT_BINARY_DIR}/${FILENAME}.spv
      ${source}
    OUTPUT ${CMAKE_CURRENT_BINARY_DIR}/${FILENAME}.spv
    DEPENDS ${source} ${CMAKE_CURRENT_BINARY_DIR}
    COMMENT "Compiling ${FILENAME}"
  )
  list(APPEND SPV_SHADERS ${CMAKE_CURRENT_BINARY_DIR}/${FILENAME}.spv)
endforeach()

add_custom_target(shaders ALL DEPENDS ${SPV_SHADERS})
