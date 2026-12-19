#pragma once

#include <vara/core/defines.h>
#include <vara/core/logger.h>
#include <vara/renderer/render_types.h>
#include <vara/renderer/texture.h>

#include "vara/renderer/vulkan_common.h"

static inline VkFormat vertex_attribute_type_to_vk(VertexAttributeType type) {
    switch (type) {
        case VERTEX_ATTRIBUTE_FLOAT:
            return VK_FORMAT_R32_SFLOAT;
        case VERTEX_ATTRIBUTE_FLOAT2:
            return VK_FORMAT_R32G32_SFLOAT;
        case VERTEX_ATTRIBUTE_FLOAT3:
            return VK_FORMAT_R32G32B32_SFLOAT;
        case VERTEX_ATTRIBUTE_FLOAT4:
            return VK_FORMAT_R32G32B32A32_SFLOAT;
        case VERTEX_ATTRIBUTE_INT:
            return VK_FORMAT_R32_SINT;
        case VERTEX_ATTRIBUTE_INT2:
            return VK_FORMAT_R32G32_SINT;
        case VERTEX_ATTRIBUTE_INT3:
            return VK_FORMAT_R32G32B32_SINT;
        case VERTEX_ATTRIBUTE_INT4:
            return VK_FORMAT_R32G32B32A32_SINT;
        default:
            return VK_FORMAT_UNDEFINED;
    }
}

static inline u32 vertex_attribute_type_size(VertexAttributeType type) {
    switch (type) {
        case VERTEX_ATTRIBUTE_FLOAT:
            return 4;
        case VERTEX_ATTRIBUTE_FLOAT2:
            return 8;
        case VERTEX_ATTRIBUTE_FLOAT3:
            return 12;
        case VERTEX_ATTRIBUTE_FLOAT4:
            return 16;
        case VERTEX_ATTRIBUTE_INT:
            return 4;
        case VERTEX_ATTRIBUTE_INT2:
            return 8;
        case VERTEX_ATTRIBUTE_INT3:
            return 12;
        case VERTEX_ATTRIBUTE_INT4:
            return 16;
        default:
            return 4;
    }
}

static inline VkFormat format_to_vk(TextureFormat format) {
    switch (format) {
        case TEXTURE_FORMAT_R8:
            return VK_FORMAT_R8_UNORM;
        case TEXTURE_FORMAT_RG8:
            return VK_FORMAT_R8G8_UNORM;
        case TEXTURE_FORMAT_RGB8:
            return VK_FORMAT_R8G8B8_UNORM;
        case TEXTURE_FORMAT_RGBA8:
            return VK_FORMAT_R8G8B8A8_UNORM;
        case TEXTURE_FORMAT_R16:
            return VK_FORMAT_R16_UNORM;
        case TEXTURE_FORMAT_RG16:
            return VK_FORMAT_R16G16_UNORM;
        case TEXTURE_FORMAT_RGB16:
            return VK_FORMAT_R16G16B16_UNORM;
        case TEXTURE_FORMAT_RGBA16:
            return VK_FORMAT_R16G16B16A16_UNORM;
        case TEXTURE_FORMAT_D24:
            return VK_FORMAT_D24_UNORM_S8_UINT;
        case TEXTURE_FORMAT_D32:
            return VK_FORMAT_D32_SFLOAT;
        case TEXTURE_FORMAT_S8:
            return VK_FORMAT_S8_UINT;
        default:
            return VK_FORMAT_R8G8B8A8_UNORM;
    }
}

#define VK_CHECK(expr)                                                                             \
    {                                                                                              \
        VkResult result = expr;                                                                    \
        if (result == VK_SUCCESS) {                                                                \
        } else {                                                                                   \
            WARN("Vulkan call failed at line %d with code %d", __LINE__, result);                  \
        }                                                                                          \
    }
