add_executable(vara-sandbox MACOSX_BUNDLE src/main.c)
if(APPLE)
  set_target_properties(
    vara-sandbox
    PROPERTIES
      MACOSX_BUNDLE_BUNDLE_NAME
      "Vara Sandbox"
      MACOSX_BUNDLE_GUI_IDENTIFIER
      "net.ryzech.vara.sandbox"
      MACOSX_BUNDLE_BUNDLE_VERSION
      "${PROJECT_VERSION}"
      MACOSX_BUNDLE_SHORT_VERSION_STRING
      "${PROJECT_VERSION}"
      BUILD_RPATH
      "@executable_path/../Frameworks"
      INSTALL_RPATH
      "@executable_path/../Frameworks")
  vara_bundle_vulkan(vara-sandbox)
endif()

target_link_libraries(
  vara-sandbox
  PRIVATE vara-core vara-runtime vara-opengl-renderer vara-vulkan-renderer)
vara_apply_definitions(vara-sandbox)
