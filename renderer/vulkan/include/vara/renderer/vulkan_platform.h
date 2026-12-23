#pragma once

#include <vara/core/defines.h>

void vulkan_platform_get_required_extensions(const char*** array);
b8 vulkan_platform_initialize_loader(void);
