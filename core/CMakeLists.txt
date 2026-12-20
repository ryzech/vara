add_library(
  vara-core
  STATIC
    src/logger.c
    src/util/uuid.c
    src/input/input.c
    src/event/event.c
    src/util/string.c
    src/math/geometry.c
    src/memory/arena_allocator.c
    src/memory/memory.c
    src/util/array.c
    src/platform/platform_window_glfw.c)

if(APPLE)
  target_sources(vara-core PRIVATE src/platform/platform_darwin.m)
elseif(UNIX)
  target_sources(vara-core PRIVATE src/platform/platform_linux.c)
elseif(WIN32)
  target_sources(vara-core PRIVATE src/platform/platform_win32.c)
endif()

target_include_directories(vara-core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(
  vara-core
  PUBLIC glfw SDL3::SDL3 vara-platform vara-warnings)
vara_apply_definitions(vara-core)
