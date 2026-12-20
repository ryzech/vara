include(FetchContent)

find_package(Python3 COMPONENTS Interpreter REQUIRED)
find_package(Vulkan REQUIRED COMPONENTS volk)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
fetchcontent_declare(
  glfw3
  URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
  DOWNLOAD_EXTRACT_TIMESTAMP OFF
  SYSTEM)
fetchcontent_makeavailable(glfw3)

set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_GPU OFF CACHE BOOL "" FORCE)
set(SDL_AUDIO OFF CACHE BOOL "" FORCE)
set(SDL_RENDER OFF CACHE BOOL "" FORCE)
set(SDL_CAMERA OFF CACHE BOOL "" FORCE)
set(SDL_JOYSTICK OFF CACHE BOOL "" FORCE)
set(SDL_HIDAPI OFF CACHE BOOL "" FORCE)
set(SDL_HAPTIC OFF CACHE BOOL "" FORCE)
set(SDL_SENSOR OFF CACHE BOOL "" FORCE)
set(SDL_DIALOG OFF CACHE BOOL "" FORCE)
set(SDL_TRAY OFF CACHE BOOL "" FORCE)
set(SDL_POWER OFF CACHE BOOL "" FORCE)
fetchcontent_declare(
  SDL3
  URL https://github.com/libsdl-org/SDL/archive/refs/tags/release-3.4.22.zip
  DOWNLOAD_EXTRACT_TIMESTAMP OFF
  SYSTEM)
fetchcontent_makeavailable(SDL3)

set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
fetchcontent_declare(
  Freetype
  URL https://github.com/freetype/freetype/archive/refs/tags/VER-2-14-3.zip
  DOWNLOAD_EXTRACT_TIMESTAMP OFF
  SYSTEM)
fetchcontent_makeavailable(Freetype)

if(TARGET freetype AND NOT TARGET Freetype::Freetype)
  add_library(Freetype::Freetype ALIAS freetype)
endif()

set(GLSLANG_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
fetchcontent_declare(
  glslang
  URL https://github.com/KhronosGroup/glslang/archive/refs/tags/16.7.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP OFF
  SYSTEM)
fetchcontent_makeavailable(glslang)

set(SPIRV_CROSS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_C_API ON CACHE BOOL "" FORCE)
set(SPIRV_CROSS_CLI OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_SHARED OFF CACHE BOOL "" FORCE)
fetchcontent_declare(
  spirv-cross
  URL
    https://github.com/KhronosGroup/SPIRV-Cross/archive/refs/tags/vulkan-sdk-1.4.335.0.zip
  DOWNLOAD_EXTRACT_TIMESTAMP OFF
  SYSTEM)
fetchcontent_makeavailable(spirv-cross)
