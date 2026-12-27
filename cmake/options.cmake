# Has to be set to suppress duplicate library warnings.
# Not an issue, just an artifact of being explicit in the links.
cmake_policy(SET CMP0156 NEW)

# Keeping OpenGL off until the renderer api is finalized, then it'll be
# refactored.
option(VARA_ENABLE_OPENGL "Build the OpenGL renderer" OFF)
option(VARA_ENABLE_VULKAN "Build the Vulkan renderer" ON)

if(NOT VARA_ENABLE_OPENGL AND NOT VARA_ENABLE_VULKAN)
  message(FATAL_ERROR "At least one rendering backend must be enabled.")
endif()

add_library(vara-warnings INTERFACE)
target_compile_options(vara-warnings INTERFACE -Wall -Wextra)
target_compile_options(
  vara-warnings
  INTERFACE
    -Wno-gnu-zero-variadic-macro-arguments
    -Wno-unused-variable
    -Wno-unused-parameter
    -Wno-missing-field-initializers
    -Wno-sign-compare
    -Wno-visibility
    -Wno-missing-braces
    -Wno-unused-function
    -Wno-nullability-completeness
    -Wno-unused-private-field)

add_library(vara-platform INTERFACE)
if(APPLE)
  find_library(FOUNDATION_FRAMEWORK Foundation REQUIRED)
  find_library(APPKIT_FRAMEWORK AppKit REQUIRED)
  find_library(IOKIT_FRAMEWORK IOKit REQUIRED)
  find_library(SECURITY_FRAMEWORK Security REQUIRED)
  target_link_libraries(
    vara-platform
    INTERFACE
      ${FOUNDATION_FRAMEWORK} ${APPKIT_FRAMEWORK} ${IOKIT_FRAMEWORK}
      ${SECURITY_FRAMEWORK})
elseif(UNIX AND NOT APPLE)
  target_link_libraries(vara-platform INTERFACE m rt)
endif()
