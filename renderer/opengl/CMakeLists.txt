add_library(
  vara-opengl-renderer
  STATIC
    src/gl.c
    src/renderer_opengl_backend.c
    src/shader_opengl_backend.c
    src/render_pass_opengl_backend.c
    src/buffer_opengl_backend.c
    src/texture_opengl_backend.c
    src/render_pipeline_opengl_backend.c
    src/swapchain_opengl_backend.c)

target_include_directories(
  vara-opengl-renderer
  PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(vara-opengl-renderer PUBLIC vara-core vara-runtime)
vara_apply_definitions(vara-opengl-renderer)
