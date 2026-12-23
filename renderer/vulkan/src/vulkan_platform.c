#include <SDL3/SDL_vulkan.h>
#include <vara/core/util/array.h>
#include <volk/volk.h>

#include "vara/renderer/vulkan_platform.h"

void vulkan_platform_get_required_extensions(const char*** array) {
    u32 extension_count = 0;
    const char** extensions = SDL_Vulkan_GetInstanceExtensions(&extension_count);
    for (u32 i = 0; i < extension_count; i++) {
        array_append(*array, extensions[i]);
    }
}

b8 vulkan_platform_initialize_loader(void) {
    PFN_vkGetInstanceProcAddr proc =
        (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    if (!proc) {
        return false;
    }

    volkInitializeCustom(proc);
    return true;
}
