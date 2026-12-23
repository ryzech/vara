add_library(vara-renderers INTERFACE)
add_library(vara::renderers ALIAS vara-renderers)

if(VARA_ENABLE_OPENGL)
  add_subdirectory(opengl)
  target_link_libraries(vara-renderers INTERFACE vara-opengl-renderer)
  target_compile_definitions(vara-runtime PRIVATE VARA_ENABLE_OPENGL)
endif()

if(VARA_ENABLE_VULKAN)
  add_subdirectory(vulkan)
  target_link_libraries(vara-renderers INTERFACE vara-vulkan-renderer)
  target_compile_definitions(vara-runtime PRIVATE VARA_ENABLE_VULKAN)
endif()
