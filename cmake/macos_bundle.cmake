function(vara_bundle_vulkan target)
  cmake_path(GET Vulkan_LIBRARY PARENT_PATH lib_dir)
  set(loader "${lib_dir}/libvulkan.1.dylib")
  set(moltenvk "${lib_dir}/libMoltenVK.dylib")
  set(manifest "${lib_dir}/../share/vulkan/icd.d/MoltenVK_icd.json")

  foreach(path IN ITEMS "${loader}" "${moltenvk}" "${manifest}")
    if(NOT EXISTS "${path}")
      message(FATAL_ERROR "Missing Vulkan runtime file: ${path}")
    endif()
  endforeach()

  # Update the ICD manifest, needed so the libraries are able to be found
  set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${manifest}")
  file(READ "${manifest}" json)
  string(
    JSON json
    SET "${json}" ICD library_path [["../../../Frameworks/libMoltenVK.dylib"]])
  set(output "${CMAKE_CURRENT_BINARY_DIR}/${target}-bundle/MoltenVK_icd.json")
  file(CONFIGURE OUTPUT "${output}" CONTENT "${json}" @ONLY)

  set_source_files_properties(
    "${loader}" "${moltenvk}"
    PROPERTIES MACOSX_PACKAGE_LOCATION Frameworks)
  set_source_files_properties(
    "${output}"
    PROPERTIES MACOSX_PACKAGE_LOCATION Resources/vulkan/icd.d)
  target_sources(${target} PRIVATE "${loader}" "${moltenvk}" "${output}")

  set_property(
    TARGET ${target}
    APPEND
    PROPERTY INSTALL_RPATH "@executable_path/../Frameworks")
  set_property(TARGET ${target} PROPERTY BUILD_WITH_INSTALL_RPATH TRUE)
endfunction()
