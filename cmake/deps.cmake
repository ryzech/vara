include(FetchContent)

FetchContent_Declare(
        glfw3
        URL https://github.com/glfw/glfw/releases/download/3.4/glfw-3.4.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
        FIND_PACKAGE_ARGS 3.4 NAMES glfw3
)
FetchContent_MakeAvailable(glfw3)

FetchContent_Declare(
        Freetype
        URL https://github.com/freetype/freetype/archive/refs/tags/VER-2-14-3.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
        FIND_PACKAGE_ARGS 2.14.3 NAMES Freetype
)
FetchContent_MakeAvailable(Freetype)
if (TARGET freetype AND NOT TARGET Freetype::Freetype)
    add_library(Freetype::Freetype ALIAS freetype)
endif ()

FetchContent_Declare(
        glslang
        URL https://github.com/KhronosGroup/glslang/archive/refs/tags/16.7.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
set(GLSLANG_ENABLE_WERROR OFF CACHE BOOL "" FORCE)
set(GLSLANG_TESTS OFF CACHE BOOL "" FORCE)
set(ENABLE_OPT OFF CACHE BOOL "" FORCE)
set(ENABLE_GLSLANG_BINARIES OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(glslang)

FetchContent_Declare(
        spirv-cross
        URL https://github.com/KhronosGroup/SPIRV-Cross/archive/refs/tags/vulkan-sdk-1.4.335.0.zip
        DOWNLOAD_EXTRACT_TIMESTAMP OFF
        SYSTEM
)
set(SPIRV_CROSS_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
set(SPIRV_CROSS_ENABLE_C_API ON CACHE BOOL "" FORCE)
set(SPIRV_CROSS_CLI OFF CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(spirv-cross)

find_package(Vulkan REQUIRED COMPONENTS volk)
