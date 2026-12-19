#pragma once

#include <vara/core/defines.h>
#include <vara/core/platform/platform_window.h>
#include <vara/renderer/swapchain.h>

#include "vara/renderer/swapchain_vulkan_backend.h"
#include "vara/renderer/vulkan_common.h"
#include "vara/renderer/vulkan_device.h"

typedef struct VulkanRendererState VulkanRendererState;

struct VulkanRendererState {
    VaraWindow* window;
    VkInstance instance;
    VkSurfaceKHR surface;
    VulkanDevice device;
    VkAllocationCallbacks* allocator;
    VmaAllocator vma_allocator;
    Swapchain* swapchain;
    VkDescriptorPool descriptor_pool;
#if defined(VARA_DEBUG)
    VkDebugUtilsMessengerEXT debug_messenger;
#endif
};

static inline void vulkan_set_name(
    VulkanRendererState* renderer, VkObjectType type, u64 handle, const char* name
) {
    if (!vkSetDebugUtilsObjectNameEXT || !name) {
        return;
    }

    const VkDebugUtilsObjectNameInfoEXT info = {
        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_OBJECT_NAME_INFO_EXT,
        .objectType = type,
        .objectHandle = handle,
        .pObjectName = name,
    };
    vkSetDebugUtilsObjectNameEXT(renderer->device.logical_device, &info);
}
