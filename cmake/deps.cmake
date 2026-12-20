include(FetchContent)

find_package(Python3 COMPONENTS Interpreter REQUIRED)
find_package(Vulkan REQUIRED COMPONENTS volk)

set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        glfw3
        URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
FetchContent_MakeAvailable(glfw3)

set(FT_DISABLE_PNG ON CACHE BOOL "" FORCE)
set(FT_DISABLE_BROTLI ON CACHE BOOL "" FORCE)
FetchContent_Declare(
        Freetype
        URL https://github.com/freetype/freetype/archive/refs/tags/VER-2-14-3.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
FetchContent_MakeAvailable(Freetype)

if (TARGET freetype AND NOT TARGET Freetype::Freetype)
  add_library(Freetype::Freetype ALIAS freetype)
endif ()

set(GLSLANG_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
set(BUILD_EXTERNAL OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        glslang
        URL https://github.com/KhronosGroup/glslang/archive/refs/tags/16.7.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
FetchContent_MakeAvailable(glslang)

set(SPIRV_CROSS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_C_API ON CACHE BOOL "" FORCE)
set(SPIRV_CROSS_CLI OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_SHARED OFF CACHE BOOL "" FORCE)
FetchContent_Declare(
        spirv-cross
        URL https://github.com/KhronosGroup/SPIRV-Cross/archive/refs/tags/vulkan-sdk-1.4.335.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
FetchContent_MakeAvailable(spirv-cross)
