add_executable(vara-sandbox src/main.c)

target_link_libraries(vara-sandbox PRIVATE
  vara-core
  vara-runtime
  vara-opengl-renderer
  vara-vulkan-renderer
)
vara_apply_definitions(vara-sandbox)
