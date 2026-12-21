#include <SDL3/SDL.h>
#include <glad/gl.h>
#include <vara/core/defines.h>
#include <vara/core/logger.h>
#include <vara/core/math/types.h>
#include <vara/core/memory/memory.h>
#include <vara/core/platform/platform_window.h>
#include <vara/renderer/internal/renderer_internal.h>

#include "vara/renderer/buffer_opengl_backend.h"
#include "vara/renderer/render_pass_opengl_backend.h"
#include "vara/renderer/render_pipeline_opengl_backend.h"
#include "vara/renderer/shader_opengl_backend.h"
#include "vara/renderer/swapchain_opengl_backend.h"
#include "vara/renderer/texture_opengl_backend.h"

typedef struct OpenGLRendererState {
    VaraWindow* window;
    SDL_GLContext context;
} OpenGLRendererState;

static b8 renderer_opengl_create(RendererBackend* backend) {
    OpenGLRendererState* state = backend->backend_data;
    state->context = SDL_GL_CreateContext(platform_window_get_native_handle(state->window));
    SDL_GL_MakeCurrent(platform_window_get_native_handle(state->window), state->context);
    gladLoadGL((GLADloadfunc)platform_window_get_proc_address);
    DEBUG("Loaded OpenGL: %s | %s", glGetString(GL_VERSION), glGetString(GL_RENDERER));
    return true;
}

static void renderer_opengl_submit(RendererBackend* backend, const RenderCommandBuffer* buffer) {
    OpenGLRendererState* state = backend->backend_data;

    u8* cmd = buffer->buffer;
    const u8* end = buffer->buffer + buffer->used;

    while (cmd < end) {
        const RenderCommandHeader* header = (RenderCommandHeader*)cmd;

        switch (header->type) {
            case RENDER_CMD_BEGIN_PASS: {
                const RenderCmdBeginPass* begin_pass = (RenderCmdBeginPass*)cmd;
                render_pass_opengl_begin(begin_pass->pass, begin_pass->target);
                break;
            }
            case RENDER_CMD_END_PASS: {
                const RenderCmdEndPass* end_pass = (RenderCmdEndPass*)cmd;
                render_pass_opengl_end(end_pass->pass);
                break;
            }
            case RENDER_CMD_BIND_PIPELINE: {
                const RenderCmdBindPipeline* bind_pipeline = (RenderCmdBindPipeline*)cmd;
                render_pipeline_opengl_bind(bind_pipeline->pipeline);
                break;
            }
            case RENDER_CMD_BIND_SHADER: {
                const RenderCmdBindShader* bind_shader = (RenderCmdBindShader*)cmd;
                shader_opengl_bind(bind_shader->shader);
                break;
            }
            case RENDER_CMD_BIND_VERTEX_BUFFER: {
                const RenderCmdBindVertexBuffer* bind_buffer = (RenderCmdBindVertexBuffer*)cmd;
                buffer_opengl_bind(bind_buffer->vertex_buffer);
                break;
            }
            case RENDER_CMD_BIND_INDEX_BUFFER: {
                const RenderCmdBindIndexBuffer* bind_buffer = (RenderCmdBindIndexBuffer*)cmd;
                buffer_opengl_bind(bind_buffer->index_buffer);
                break;
            }
            case RENDER_CMD_BIND_TEXTURE: {
                const RenderCmdBindTexture* bind_texture = (RenderCmdBindTexture*)cmd;
                texture_opengl_bind(bind_texture->texture, bind_texture->slot);
                break;
            }
            case RENDER_CMD_DRAW: {
                const RenderCmdDraw* draw = (RenderCmdDraw*)cmd;
                glDrawArrays(GL_TRIANGLES, draw->first_vertex, draw->vertex_count);
                break;
            }
            case RENDER_CMD_DRAW_INDEXED: {
                const RenderCmdDrawIndexed* draw_indexed = (RenderCmdDrawIndexed*)cmd;
                glDrawElements(
                    GL_TRIANGLES, (GLsizei)draw_indexed->index_count, GL_UNSIGNED_INT, NULL
                );
                break;
            }
            case RENDER_CMD_SET_VIEWPORT: {
                const RenderCmdSetViewport* viewport = (RenderCmdSetViewport*)cmd;
                // Calculate scaled size (framebuffer size).
                // Should be the same regardless of window, so we query the main window.
                const f32 scale = state->window->pixel_density;
                const i32 scaled_x = (i32)((f32)viewport->width * scale);
                const i32 scaled_y = (i32)((f32)viewport->height * scale);
                glViewport(0, 0, scaled_x, scaled_y);
                break;
            }
            case RENDER_CMD_SET_SHADER_MAT4: {
                const RenderCmdSetShaderMat4* set_mat4 = (RenderCmdSetShaderMat4*)cmd;
                shader_opengl_set_mat4(set_mat4->shader, set_mat4->name, set_mat4->matrix);
                break;
            }
            case RENDER_CMD_SET_SHADER_INT_ARRAY: {
                const RenderCmdSetShaderIntArray* set_int_array = (RenderCmdSetShaderIntArray*)cmd;
                shader_opengl_set_int_array(
                    set_int_array->shader,
                    set_int_array->name,
                    set_int_array->array,
                    set_int_array->count
                );
                break;
            }
            default: {
                ERROR("Unknown render command type!");
                break;
            }
        }

        cmd += header->size;
    }
}

static void renderer_opengl_destroy(RendererBackend* backend) {
    OpenGLRendererState* state = backend->backend_data;
    if (!state) {
        return;
    }
    vara_free(state, sizeof(OpenGLRendererState));
}

void renderer_opengl_init(RendererBackend* backend, VaraWindow* window) {
    OpenGLRendererState* state = vara_allocate(sizeof(OpenGLRendererState));
    if (!state) {
        return;
    }

    backend->backend_data = state;
    state->window = window;

    backend->name = "OpenGL";
    backend->type = RENDERER_TYPE_OPENGL;

    // Core Renderer
    backend->renderer.create = renderer_opengl_create;
    backend->renderer.submit = renderer_opengl_submit;
    backend->renderer.destroy = renderer_opengl_destroy;

    // Buffer API
    backend->buffer.create = buffer_opengl_create;
    backend->buffer.destroy = buffer_opengl_destroy;
    backend->buffer.bind = buffer_opengl_bind;
    backend->buffer.unbind = buffer_opengl_unbind;
    backend->buffer.set_data = buffer_opengl_set_data;

    // Render Pass API
    backend->render_pass.create = render_pass_opengl_create;
    backend->render_pass.destroy = render_pass_opengl_destroy;
    backend->render_pass.begin = render_pass_opengl_begin;
    backend->render_pass.end = render_pass_opengl_end;

    // Shader API
    backend->shader.create = shader_opengl_create;
    backend->shader.destroy = shader_opengl_destroy;
    backend->shader.bind = shader_opengl_bind;
    backend->shader.unbind = shader_opengl_unbind;
    backend->shader.set_int_array = shader_opengl_set_int_array;
    backend->shader.set_mat4 = shader_opengl_set_mat4;
    backend->shader.dispatch = shader_opengl_dispatch;

    // Texture API
    backend->texture.create = texture_opengl_create;
    backend->texture.destroy = texture_opengl_destroy;
    backend->texture.bind = texture_opengl_bind;
    backend->texture.unbind = texture_opengl_unbind;
    backend->texture.set_data = texture_opengl_set_data;

    // Framebuffer API (Need to refactor for RenderTarget once finished)
    // backend->framebuffer.create = framebuffer_opengl_create;
    // backend->framebuffer.destroy = framebuffer_opengl_destroy;
    // backend->framebuffer.bind = framebuffer_opengl_bind;
    // backend->framebuffer.unbind = framebuffer_opengl_unbind;
    // backend->framebuffer.resize = framebuffer_opengl_resize;

    // Pipeline API
    backend->render_pipeline.create = render_pipeline_opengl_create;
    backend->render_pipeline.destroy = render_pipeline_opengl_destroy;
    backend->render_pipeline.bind = render_pipeline_opengl_bind;

    backend->swapchain.create = swapchain_opengl_create;
    backend->swapchain.destroy = swapchain_opengl_destroy;
    backend->swapchain.present = swapchain_opengl_present;

    DEBUG("Creating RendererBackend named('%s')", backend->name);
}
