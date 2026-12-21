function(vara_bundle_vulkan target)
  get_filename_component(vulkan_lib_dir "${Vulkan_LIBRARY}" DIRECTORY)
  get_filename_component(vulkan_sdk_dir "${vulkan_lib_dir}" DIRECTORY)

  set(loader "${vulkan_lib_dir}/libvulkan.1.dylib")
  set(moltenvk "${vulkan_lib_dir}/libMoltenVK.dylib")
  set(manifest "${vulkan_sdk_dir}/share/vulkan/icd.d/MoltenVK_icd.json")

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
endfunction()
