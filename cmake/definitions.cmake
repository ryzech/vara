function(vara_apply_definitions target)
  target_compile_definitions(
    ${target}
    PRIVATE
      VARA_VERSION="${PROJECT_VERSION}" $<$<CONFIG:Debug>:VARA_DEBUG>
      $<$<CONFIG:Release>:VARA_RELEASE>)
endfunction()
