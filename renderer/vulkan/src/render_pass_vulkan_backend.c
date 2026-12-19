#include <vara/core/logger.h>
#include <vara/core/memory/memory.h>
#include <vara/renderer/internal/renderer_internal.h>

#include "vara/renderer/render_pass_vulkan_backend.h"
#include "vara/renderer/render_target_vulkan_backend.h"
#include "vara/renderer/renderer_vulkan_backend.h"
#include "vara/renderer/swapchain_vulkan_backend.h"
#include "vara/renderer/texture_vulkan_backend.h"
#include "vara/renderer/vulkan_utils.h"
#include "vulkan/vulkan_core.h"

static VkAttachmentLoadOp get_vulkan_load_op(AttachmentLoadOp load_op) {
    switch (load_op) {
        case ATTACHMENT_LOAD_OP_LOAD:
            return VK_ATTACHMENT_LOAD_OP_LOAD;
        case ATTACHMENT_LOAD_OP_CLEAR:
            return VK_ATTACHMENT_LOAD_OP_CLEAR;
        case ATTACHMENT_LOAD_OP_DONT_CARE:
            return VK_ATTACHMENT_LOAD_OP_DONT_CARE;
        default:
            return VK_ATTACHMENT_LOAD_OP_DONT_CARE;
    }
}

static VkAttachmentStoreOp get_vulkan_store_op(AttachmentStoreOp store_op) {
    switch (store_op) {
        case ATTACHMENT_STORE_OP_STORE:
            return VK_ATTACHMENT_STORE_OP_STORE;
        case ATTACHMENT_STORE_OP_DONT_CARE:
            return VK_ATTACHMENT_STORE_OP_DONT_CARE;
        default:
            return VK_ATTACHMENT_STORE_OP_STORE;
    }
}

b8 render_pass_vulkan_create(RenderPass* pass, const RenderPassConfig* config) {
    DEBUG("Creating render pass named('%s')", config->name);

    VulkanRenderPassState* state = vara_allocate(sizeof(VulkanRenderPassState));
    vara_zero_memory(state, sizeof(VulkanRenderPassState));
    if (!state) {
        return false;
    }

    pass->backend_data = state;
    VulkanRendererState* renderer = pass->backend->backend_data;
    VulkanSwapchainState* swapchain = renderer->swapchain->backend_data;

    VkAttachmentDescription attachments[8];
    VkAttachmentReference color_refs[8];
    u32 attachment_index = 0;

    for (u32 i = 0; i < pass->color_attachment_count; i++) {
        attachments[attachment_index] = (VkAttachmentDescription){
            .format = swapchain->image_format.format,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = get_vulkan_load_op(pass->color_attachments[i].load),
            .storeOp = get_vulkan_store_op(pass->color_attachments[i].store),
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_PRESENT_SRC_KHR,
        };

        color_refs[i] = (VkAttachmentReference){
            .attachment = attachment_index,
            .layout = VK_IMAGE_LAYOUT_COLOR_ATTACHMENT_OPTIMAL,
        };

        attachment_index++;
    }

    VkAttachmentReference depth_ref;
    if (pass->depth_stencil_attachment) {
        attachments[attachment_index] = (VkAttachmentDescription){
            .format = swapchain->depth_format,
            .samples = VK_SAMPLE_COUNT_1_BIT,
            .loadOp = get_vulkan_load_op(pass->depth_stencil_attachment->load),
            .storeOp = get_vulkan_store_op(pass->depth_stencil_attachment->store),
            .stencilLoadOp = VK_ATTACHMENT_LOAD_OP_DONT_CARE,
            .stencilStoreOp = VK_ATTACHMENT_STORE_OP_DONT_CARE,
            .initialLayout = VK_IMAGE_LAYOUT_UNDEFINED,
            .finalLayout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        };
        depth_ref = (VkAttachmentReference){
            .attachment = attachment_index,
            .layout = VK_IMAGE_LAYOUT_DEPTH_STENCIL_ATTACHMENT_OPTIMAL,
        };
        attachment_index++;
        state->has_depth = true;
    }

    VkSubpassDescription subpass = {
        .pipelineBindPoint = VK_PIPELINE_BIND_POINT_GRAPHICS,
        .colorAttachmentCount = pass->color_attachment_count,
        .pColorAttachments = color_refs,
    };

    if (state->has_depth) {
        subpass.pDepthStencilAttachment = &depth_ref;
    }

    VkSubpassDependency subpass_dependency = {
        .srcSubpass = VK_SUBPASS_EXTERNAL,
        .dstSubpass = 0,
        .srcStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
        .srcAccessMask = 0,
        .dstStageMask = VK_PIPELINE_STAGE_COLOR_ATTACHMENT_OUTPUT_BIT,
        .dstAccessMask = VK_ACCESS_COLOR_ATTACHMENT_WRITE_BIT,
    };

    if (state->has_depth) {
        subpass_dependency.srcStageMask |=
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        subpass_dependency.dstStageMask |=
            VK_PIPELINE_STAGE_EARLY_FRAGMENT_TESTS_BIT | VK_PIPELINE_STAGE_LATE_FRAGMENT_TESTS_BIT;
        subpass_dependency.dstAccessMask |= VK_ACCESS_DEPTH_STENCIL_ATTACHMENT_WRITE_BIT;
    }

    VkRenderPassCreateInfo info = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_CREATE_INFO,
        .attachmentCount = attachment_index,
        .pAttachments = attachments,
        .subpassCount = 1,
        .pSubpasses = &subpass,
        .dependencyCount = 1,
        .pDependencies = &subpass_dependency,
    };

    VK_CHECK(vkCreateRenderPass(
        renderer->device.logical_device, &info, renderer->allocator, &state->render_pass
    ));
    vulkan_set_name(renderer, VK_OBJECT_TYPE_RENDER_PASS, (u64)state->render_pass, pass->name);

    state->active = false;
    return true;
}

void render_pass_vulkan_destroy(RenderPass* pass) {
    if (!pass || !pass->backend_data) {
        return;
    }

    VulkanRenderPassState* state = pass->backend_data;
    VulkanRendererState* renderer = pass->backend->backend_data;

    vkDeviceWaitIdle(renderer->device.logical_device);

    vkDestroyRenderPass(renderer->device.logical_device, state->render_pass, renderer->allocator);
    vara_free(state, sizeof(VulkanRenderPassState));
    pass->backend_data = NULL;
}

void render_pass_vulkan_begin(RenderPass* pass, RenderTarget* target) {
    if (!pass || !pass->backend_data) {
        return;
    }

    VulkanRenderPassState* state = pass->backend_data;

    if (state->active) {
        WARN("Render pass named('%s') is already active!", pass->name);
        return;
    }

    VulkanRendererState* renderer = pass->backend->backend_data;
    VulkanSwapchainState* swapchain = renderer->swapchain->backend_data;
    VulkanFrame* frame = &swapchain->frames[swapchain->current_frame];
    VulkanRenderTargetState* target_state = target->backend_data;

    if (target_state->framebuffer == VK_NULL_HANDLE
        || target_state->compatible_pass != state->render_pass) {
        if (target_state->framebuffer != VK_NULL_HANDLE) {
            vkDestroyFramebuffer(
                renderer->device.logical_device, target_state->framebuffer, renderer->allocator
            );
        }

        VkImageView attachments[8];
        u32 attachment_count = 0;

        const u32 requested = pass->color_attachment_count + (state->has_depth ? 1 : 0);
        for (u32 i = 0; i < requested; i++) {
            Texture* texture = target->attachments[i].texture;
            if (!texture || !texture->backend_data) {
                ERROR("RenderTarget attachment %u has invalid texture!", i);
                return;
            }

            VulkanTextureState* texture_state = texture->backend_data;
            attachments[attachment_count++] = texture_state->view;
        }

        VkFramebufferCreateInfo fb_info = {
            .sType = VK_STRUCTURE_TYPE_FRAMEBUFFER_CREATE_INFO,
            .renderPass = state->render_pass,
            .attachmentCount = attachment_count,
            .pAttachments = attachments,
            .width = target->width,
            .height = target->height,
            .layers = 1,
        };
        VK_CHECK(vkCreateFramebuffer(
            renderer->device.logical_device,
            &fb_info,
            renderer->allocator,
            &target_state->framebuffer
        ));
        vulkan_set_name(
            renderer, VK_OBJECT_TYPE_FRAMEBUFFER, (u64)target_state->framebuffer, target->name
        );

        target_state->compatible_pass = state->render_pass;
    }

    VkClearValue clear_value[8];
    u32 clear_count = 0;

    for (u32 i = 0; i < pass->color_attachment_count; i++) {
        Vector4 c = pass->color_attachments[i].clear;
        clear_value[clear_count++].color = (VkClearColorValue){{
            c.x,
            c.y,
            c.z,
            c.w,
        }};
    }

    if (pass->depth_stencil_attachment) {
        clear_value[clear_count++].depthStencil = (VkClearDepthStencilValue){
            1.0f,
            0,
        };
    }

    VkRenderPassBeginInfo render_pass_begin = {
        .sType = VK_STRUCTURE_TYPE_RENDER_PASS_BEGIN_INFO,
        .renderPass = state->render_pass,
        .framebuffer = target_state->framebuffer,
        .renderArea =
            {
                .offset = {0, 0},
                .extent = {target->width, target->height},
            },
        .clearValueCount = clear_count,
        .pClearValues = clear_value,
    };

    vkCmdBeginRenderPass(frame->command_buffer, &render_pass_begin, VK_SUBPASS_CONTENTS_INLINE);
    state->active = true;
}

void render_pass_vulkan_end(RenderPass* pass) {
    if (!pass || !pass->backend_data) {
        return;
    }

    VulkanRenderPassState* state = pass->backend_data;

    if (!state->active) {
        WARN("Render pass named('%s') is not active!", pass->name);
        return;
    }

    VulkanRendererState* renderer = pass->backend->backend_data;
    VulkanSwapchainState* swapchain = renderer->swapchain->backend_data;
    VulkanFrame* frame = &swapchain->frames[swapchain->current_frame];

    vkCmdEndRenderPass(frame->command_buffer);
    state->active = false;
}
