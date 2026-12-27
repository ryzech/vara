cmake_minimum_required(VERSION 3.29)

if(POLICY CMP0156)
  cmake_policy(SET CMP0156 NEW)
endif()

project(vara-engine LANGUAGES C CXX VERSION 0.1.0)
if(APPLE)
  enable_language(OBJC)
endif()

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS ON)

if(PROJECT_IS_TOP_LEVEL)
  set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

  add_custom_target(
    update-compile-commands
    ALL
    COMMAND
      ${CMAKE_COMMAND} -E create_symlink
      "${CMAKE_BINARY_DIR}/compile_commands.json"
      "${CMAKE_SOURCE_DIR}/compile_commands.json"
    COMMENT "Pointing compile_commands.json at ${CMAKE_BINARY_DIR}"
    VERBATIM)
endif()

include(cmake/options.cmake)
include(cmake/deps.cmake)
include(cmake/definitions.cmake)
include(cmake/macos_bundle.cmake)
include(cmake/generate_shader.cmake)

add_subdirectory(core)
add_subdirectory(runtime)
add_subdirectory(renderer)
add_subdirectory(sandbox)
#add_subdirectory(editor)
