#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>
#include <vara/core/defines.h>
#include <vara/core/logger.h>
#include <vara/core/memory/memory.h>
#include <vara/core/platform/platform_window.h>
#include <vara/core/util/array.h>
#include <vara/core/util/string.h>
#include <vara/renderer/internal/renderer_internal.h>

#include "vara/renderer/buffer_vulkan_backend.h"
#include "vara/renderer/render_pass_vulkan_backend.h"
#include "vara/renderer/render_pipeline_vulkan_backend.h"
#include "vara/renderer/render_target_vulkan_backend.h"
#include "vara/renderer/renderer_vulkan_backend.h"
#include "vara/renderer/shader_vulkan_backend.h"
#include "vara/renderer/texture_vulkan_backend.h"
#include "vara/renderer/vulkan_platform.h"
#include "vara/renderer/vulkan_utils.h"

VKAPI_ATTR VkBool32 VKAPI_CALL vk_debug_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT severity,
    VkDebugUtilsMessageTypeFlagsEXT types,
    const VkDebugUtilsMessengerCallbackDataEXT* data,
    void* user
) {
    switch (severity) {
        default:
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT:
            ERROR("%s", data->pMessage);
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT:
            WARN("%s", data->pMessage);
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_INFO_BIT_EXT:
            INFO("%s", data->pMessage);
            break;
        case VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT:
            TRACE("%s", data->pMessage);
            break;
    }
    return VK_FALSE;
}

static b8 has_extension(VkExtensionProperties* available, const char* name) {
    for (u32 i = 0; i < array_length(available); i++) {
        if (strings_equal(name, available[i].extensionName)) {
            return true;
        }
    }
    return false;
}

static b8 renderer_vulkan_create(RendererBackend* backend) {
    VulkanRendererState* state = backend->backend_data;
    // Add allocator callbacks later.
    state->allocator = NULL;

    if (!vulkan_platform_initialize_loader()) {
        FATAL("Failed to initialize Vulkan loader");
        return false;
    }

    const u32 major = VK_VERSION_MAJOR(volkGetInstanceVersion());
    const u32 minor = VK_VERSION_MINOR(volkGetInstanceVersion());
    const u32 patch = VK_VERSION_PATCH(volkGetInstanceVersion());
    const VkApplicationInfo application = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .apiVersion = VK_MAKE_API_VERSION(0, major, minor, patch),
        .pApplicationName = state->window->name,
        .applicationVersion = VK_MAKE_VERSION(1, 0, 0),
        .pEngineName = "Vara Engine",
        .engineVersion = VK_MAKE_VERSION(1, 0, 0),
    };

    const char** required_extensions = array(const char*, NULL);
    const char** optional_extensions = array(const char*, NULL);
    vulkan_platform_get_required_extensions(&required_extensions);
#if defined(VARA_PLATFORM_APPLE)
    array_append(required_extensions, VK_KHR_PORTABILITY_ENUMERATION_EXTENSION_NAME);
#endif
#if defined(VARA_DEBUG)
    array_append(optional_extensions, VK_EXT_DEBUG_UTILS_EXTENSION_NAME);
#endif
    const char** enabled_extensions = array(const char*, NULL);

    u32 extension_count = 0;
    VK_CHECK(vkEnumerateInstanceExtensionProperties(NULL, &extension_count, NULL));
    VkExtensionProperties* available_extensions =
        array_sized(extension_count, VkExtensionProperties, NULL);
    VK_CHECK(vkEnumerateInstanceExtensionProperties(NULL, &extension_count, available_extensions));
    array_set_length(available_extensions, extension_count);

    DEBUG("Required Vulkan Extensions:")
    for (u32 i = 0; i < array_length(required_extensions); i++) {
        DEBUG("\t%s", required_extensions[i]);
    }

    for (u32 i = 0; i < array_length(required_extensions); i++) {
        if (!has_extension(available_extensions, required_extensions[i])) {
            FATAL("Missing required Vulkan extension: %s", required_extensions[i]);
            return false;
        }
        array_append(enabled_extensions, required_extensions[i]);
    }

    for (u32 i = 0; i < array_length(optional_extensions); i++) {
        if (!has_extension(available_extensions, optional_extensions[i])) {
            WARN("Missing optional Vulkan extension: %s", optional_extensions[i]);
            continue;
        }
        array_append(enabled_extensions, optional_extensions[i]);
    }
    array_destroy(available_extensions);
    array_destroy(required_extensions);
    array_destroy(optional_extensions);

    const char* validation_layers[] = {
        "VK_LAYER_KHRONOS_validation",
    };

    const VkInstanceCreateInfo instance_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &application,
        .enabledExtensionCount = array_length(enabled_extensions),
        .ppEnabledExtensionNames = enabled_extensions,
#if defined(VARA_DEBUG)
        .enabledLayerCount = 1,
        .ppEnabledLayerNames = validation_layers,
#else
        .enabledLayerCount = 0,
        .ppEnabledLayerNames = NULL,
#endif
#if defined(VARA_PLATFORM_APPLE)
        .flags = VK_INSTANCE_CREATE_ENUMERATE_PORTABILITY_BIT_KHR,
#endif
    };

    const VkResult instance = vkCreateInstance(&instance_info, state->allocator, &state->instance);
    if (instance != VK_SUCCESS) {
        FATAL("Failed to create VkInstance! Code: %d", instance);
        return false;
    }
    array_destroy(enabled_extensions);
    volkLoadInstance(state->instance);

#if defined(VARA_DEBUG)
    const VkDebugUtilsMessengerCreateInfoEXT debug_info = {
        .sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT,
        .messageSeverity = VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT
                           | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT,
        .messageType = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT
                       | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT
                       | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT,
        .pfnUserCallback = vk_debug_callback,
    };

    VK_CHECK(vkCreateDebugUtilsMessengerEXT(
        state->instance, &debug_info, state->allocator, &state->debug_messenger
    ));
#endif

    if (!SDL_Vulkan_CreateSurface(
            platform_window_get_native_handle(state->window),
            state->instance,
            state->allocator,
            &state->surface
        )) {
        FATAL("Failed to create VkSurfaceKHR: %s", SDL_GetError());
        return false;
    }

    if (!vulkan_device_create(state->instance, state->surface, &state->device)) {
        FATAL("Failed to create VulkanDevice!");
        return false;
    }

    VmaAllocatorCreateInfo vma_info = {
        .physicalDevice = state->device.physical_device,
        .device = state->device.logical_device,
        .instance = state->instance,
        .vulkanApiVersion = VK_MAKE_API_VERSION(0, major, minor, patch),
        .pAllocationCallbacks = state->allocator,
    };

    VmaVulkanFunctions vulkan_functions;
    VkResult result = vmaImportVulkanFunctionsFromVolk(&vma_info, &vulkan_functions);
    if (result != VK_SUCCESS) {
        FATAL("Failed to retrieve vulkan functions from Volk.");
        return false;
    }
    vma_info.pVulkanFunctions = &vulkan_functions;

    result = vmaCreateAllocator(&vma_info, &state->vma_allocator);
    if (result != VK_SUCCESS) {
        FATAL("Failed to create VmaAllocator.");
        return false;
    }

    VkDescriptorPoolSize pool_sizes[] = {
        {VK_DESCRIPTOR_TYPE_UNIFORM_BUFFER, 128},
        {VK_DESCRIPTOR_TYPE_COMBINED_IMAGE_SAMPLER, 128},
    };
    const VkDescriptorPoolCreateInfo pool_info = {
        .sType = VK_STRUCTURE_TYPE_DESCRIPTOR_POOL_CREATE_INFO,
        .flags = VK_DESCRIPTOR_POOL_CREATE_FREE_DESCRIPTOR_SET_BIT,
        .maxSets = 512,
        .poolSizeCount = 2,
        .pPoolSizes = pool_sizes,
    };
    result = vkCreateDescriptorPool(
        state->device.logical_device, &pool_info, state->allocator, &state->descriptor_pool
    );
    if (result != VK_SUCCESS) {
        FATAL("Failed to create VkDescriptorPool.");
        return false;
    }

    if (!swapchain_vulkan_create(backend)) {
        FATAL("Failed to create the Swapchain.");
        return false;
    }

    return true;
}

static void renderer_vulkan_destroy(RendererBackend* backend) {
    VulkanRendererState* state = backend->backend_data;
    if (!state) {
        return;
    }

    if (state->swapchain) {
        swapchain_vulkan_destroy(backend);
        state->swapchain = NULL;
    }

    if (state->descriptor_pool != VK_NULL_HANDLE) {
        vkDestroyDescriptorPool(
            state->device.logical_device, state->descriptor_pool, state->allocator
        );
        state->descriptor_pool = VK_NULL_HANDLE;
    }

    if (state->vma_allocator) {
        vmaDestroyAllocator(state->vma_allocator);
        state->vma_allocator = NULL;
    }

    vulkan_device_destroy(&state->device);

    if (state->surface != VK_NULL_HANDLE) {
        vkDestroySurfaceKHR(state->instance, state->surface, state->allocator);
        state->surface = VK_NULL_HANDLE;
    }

#if defined(VARA_DEBUG)
    if (state->debug_messenger != VK_NULL_HANDLE) {
        vkDestroyDebugUtilsMessengerEXT(state->instance, state->debug_messenger, state->allocator);
    }
#endif

    if (state->instance != VK_NULL_HANDLE) {
        vkDestroyInstance(state->instance, state->allocator);
        state->instance = VK_NULL_HANDLE;
    }

    volkFinalize();
    vara_free(state, sizeof(VulkanRendererState));
}

static void renderer_vulkan_submit(RendererBackend* backend, const RenderCommandBuffer* buffer) {
    VulkanRendererState* state = backend->backend_data;
    VulkanSwapchainState* swapchain = state->swapchain;
    VulkanFrame* frame = &swapchain->frames[swapchain->current_frame];

    u8* cmd = buffer->buffer;
    const u8* end = buffer->buffer + buffer->used;

    while (cmd < end) {
        const RenderCommandHeader* header = (RenderCommandHeader*)cmd;

        switch (header->type) {
            case RENDER_CMD_BEGIN_PASS: {
                const RenderCmdBeginPass* begin_pass = (RenderCmdBeginPass*)cmd;
                render_pass_vulkan_begin(begin_pass->pass, begin_pass->target);
                break;
            }
            case RENDER_CMD_END_PASS: {
                const RenderCmdEndPass* end_pass = (RenderCmdEndPass*)cmd;
                render_pass_vulkan_end(end_pass->pass);
                break;
            }
            case RENDER_CMD_BIND_PIPELINE: {
                const RenderCmdBindPipeline* bind_pipeline = (RenderCmdBindPipeline*)cmd;
                render_pipeline_vulkan_bind(bind_pipeline->pipeline);
                break;
            }
            case RENDER_CMD_BIND_VERTEX_BUFFER: {
                const RenderCmdBindVertexBuffer* bind_buffer = (RenderCmdBindVertexBuffer*)cmd;
                const VulkanBufferState* buffer_state = bind_buffer->vertex_buffer->backend_data;
                VkDeviceSize offset = 0;
                vkCmdBindVertexBuffers(frame->command_buffer, 0, 1, &buffer_state->buffer, &offset);
                break;
            }
            case RENDER_CMD_BIND_INDEX_BUFFER: {
                const RenderCmdBindIndexBuffer* bind_buffer = (RenderCmdBindIndexBuffer*)cmd;
                const VulkanBufferState* buffer_state = bind_buffer->index_buffer->backend_data;
                vkCmdBindIndexBuffer(
                    frame->command_buffer, buffer_state->buffer, 0, VK_INDEX_TYPE_UINT32
                );
                break;
            }
            case RENDER_CMD_BIND_UNIFORM_BUFFER: {
                const RenderCmdBindUniformBuffer* bind_uniform = (RenderCmdBindUniformBuffer*)cmd;
                render_pipeline_vulkan_bind_buffer(
                    bind_uniform->pipeline, bind_uniform->uniform_buffer
                );
                break;
            }
            case RENDER_CMD_PUSH_CONSTANTS: {
                const RenderCmdPushConstants* push_constants = (RenderCmdPushConstants*)cmd;
                const VulkanPipelineState* pipeline_state = push_constants->pipeline->backend_data;
                vkCmdPushConstants(
                    frame->command_buffer,
                    pipeline_state->layout,
                    VK_SHADER_STAGE_VERTEX_BIT,
                    push_constants->offset,
                    push_constants->size,
                    push_constants->data
                );
                break;
            }
            case RENDER_CMD_SET_VIEWPORT: {
                const RenderCmdSetViewport* viewport = (RenderCmdSetViewport*)cmd;
                VkViewport viewport_info = {
                    .x = 0,
                    .y = viewport->height,
                    .width = viewport->width,
                    .height = -viewport->height,
                    .minDepth = 0.0f,
                    .maxDepth = 1.0f,
                };
                vkCmdSetViewport(frame->command_buffer, 0, 1, &viewport_info);
                break;
            }
            case RENDER_CMD_SET_SCISSOR: {
                const RenderCmdSetScissor* scissor = (RenderCmdSetScissor*)cmd;
                VkRect2D scissor_info = {
                    .offset = {0, 0},
                    .extent = {scissor->width, scissor->height},
                };
                vkCmdSetScissor(frame->command_buffer, 0, 1, &scissor_info);
                break;
            }
            case RENDER_CMD_DRAW_INDEXED: {
                const RenderCmdDrawIndexed* draw_indexed = (RenderCmdDrawIndexed*)cmd;
                vkCmdDrawIndexed(
                    frame->command_buffer,
                    draw_indexed->index_count,
                    1,
                    draw_indexed->first_index,
                    0,
                    0
                );
                break;
            }
            case RENDER_CMD_DRAW: {
                const RenderCmdDraw* draw = (RenderCmdDraw*)cmd;
                vkCmdDraw(frame->command_buffer, draw->vertex_count, 1, draw->first_vertex, 0);
                break;
            }
            default: {
                break;
            }
        }

        cmd += header->size;
    }
}

static b8 renderer_vulkan_begin_frame(RendererBackend* backend) {
    VulkanRendererState* state = backend->backend_data;
    if (!state || !state->swapchain) {
        return false;
    }

    if (!swapchain_vulkan_begin_frame(backend)) {
        return false;
    }

    VulkanSwapchainState* swapchain = state->swapchain;
    VulkanFrame* frame = &swapchain->frames[swapchain->current_frame];

    VK_CHECK(vkResetCommandPool(state->device.logical_device, frame->command_pool, 0));

    const VkCommandBufferBeginInfo begin_info = {
        .sType = VK_STRUCTURE_TYPE_COMMAND_BUFFER_BEGIN_INFO,
        .flags = VK_COMMAND_BUFFER_USAGE_ONE_TIME_SUBMIT_BIT,
    };
    VK_CHECK(vkBeginCommandBuffer(frame->command_buffer, &begin_info));

    return true;
}

static void renderer_vulkan_end_frame(RendererBackend* backend) {
    VulkanRendererState* state = backend->backend_data;
    VulkanSwapchainState* swapchain = state->swapchain;
    VulkanFrame* frame = &swapchain->frames[swapchain->current_frame];

    VK_CHECK(vkEndCommandBuffer(frame->command_buffer));

    VkPipelineStageFlags flags = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT;
    const VkSubmitInfo submit_info = {
        .sType = VK_STRUCTURE_TYPE_SUBMIT_INFO,
        .waitSemaphoreCount = 1,
        .pWaitSemaphores = &frame->image_available,
        .pWaitDstStageMask = &flags,
        .commandBufferCount = 1,
        .pCommandBuffers = &frame->command_buffer,
        .signalSemaphoreCount = 1,
        .pSignalSemaphores = &swapchain->render_finished[swapchain->image_index],
    };
    VK_CHECK(vkQueueSubmit(state->device.graphics_queue, 1, &submit_info, frame->in_flight));
    swapchain_vulkan_present(backend);
}

void renderer_vulkan_init(RendererBackend* backend, VaraWindow* window) {
    VulkanRendererState* state = vara_allocate(sizeof(VulkanRendererState));
    vara_zero_memory(state, sizeof(VulkanRendererState));
    if (!state) {
        return;
    }

    backend->backend_data = state;
    state->window = window;

    backend->name = "Vulkan";
    backend->type = RENDERER_TYPE_VULKAN;

    // Core Renderer
    backend->renderer.create = renderer_vulkan_create;
    backend->renderer.destroy = renderer_vulkan_destroy;
    backend->renderer.begin_frame = renderer_vulkan_begin_frame;
    backend->renderer.submit = renderer_vulkan_submit;
    backend->renderer.end_frame = renderer_vulkan_end_frame;
    backend->renderer.get_backbuffer = swapchain_vulkan_get_current_target;

    // Render Pass
    backend->render_pass.create = render_pass_vulkan_create;
    backend->render_pass.destroy = render_pass_vulkan_destroy;
    backend->render_pass.begin = render_pass_vulkan_begin;
    backend->render_pass.end = render_pass_vulkan_end;

    // Shader
    backend->shader.create = shader_vulkan_create;
    backend->shader.destroy = shader_vulkan_destroy;
    backend->shader.set_mat4 = shader_vulkan_set_mat4;
    backend->shader.set_int_array = shader_vulkan_set_int_array;
    backend->shader.bind = shader_vulkan_bind;
    backend->shader.unbind = shader_vulkan_unbind;
    backend->shader.dispatch = shader_vulkan_dispatch;

    // Pipeline
    backend->render_pipeline.create = render_pipeline_vulkan_create;
    backend->render_pipeline.destroy = render_pipeline_vulkan_destroy;
    backend->render_pipeline.bind = render_pipeline_vulkan_bind;

    // Buffer
    backend->buffer.create = buffer_vulkan_create;
    backend->buffer.destroy = buffer_vulkan_destroy;
    backend->buffer.set_data = buffer_vulkan_set_data;

    // Texture
    backend->texture.create = texture_vulkan_create;
    backend->texture.destroy = texture_vulkan_destroy;
    backend->texture.set_data = texture_vulkan_set_data;

    // Render Target
    backend->render_target.create = render_target_vulkan_create;
    backend->render_target.destroy = render_target_vulkan_destroy;
    backend->render_target.resize = render_target_vulkan_resize;

    DEBUG("Creating RendererBackend named('%s')", backend->name);
}
