#include <stdio.h>
#include <vara/application/application.h>
#include <vara/camera/camera.h>
#include <vara/core/event/event.h>
#include <vara/core/input/input.h>
#include <vara/core/math/math.h>
#include <vara/renderer/buffer.h>
#include <vara/renderer/render_command.h>
#include <vara/renderer/render_packet.h>
#include <vara/renderer/render_pass.h>
#include <vara/renderer/render_pipeline.h>
#include <vara/renderer/shader.h>
#include <vara/shaders/basic_shader.glsl.gen.h>

#include "vara/core/math/vec3.h"
#include "vara/renderer/swapchain.h"

static Buffer* index_buffer;
static Buffer* vertex_buffer;
static Shader* shader;
static RenderPass* render_pass;
static RenderPipeline* base_pipeline;
static Buffer* ubo;

static Camera* camera;
static f32 timer;
static u32 scene_index_count;

typedef struct CameraUBO {
    Matrix4 view;
    Matrix4 projection;
} CameraUBO;

static b8 on_window_resize(i16 event_code, void* sender, const EventData* event) {
    const i32 width = event->i32[0];
    const i32 height = event->i32[1];
    const Vector2i size = {width, height};

    camera_update(camera, size);
    return false;
}

void sandbox_init(void) {
    event_register(EVENT_WINDOW_RESIZE, on_window_resize);

    const Vector3 corners[8] = {
        vec3(-0.5f, -0.5f, -0.5f),
        vec3(0.5f, -0.5f, -0.5f),
        vec3(0.5f, 0.5f, -0.5f),
        vec3(-0.5f, 0.5f, -0.5f),
        vec3(-0.5f, -0.5f, 0.5f),
        vec3(0.5f, -0.5f, 0.5f),
        vec3(0.5f, 0.5f, 0.5f),
        vec3(-0.5f, 0.5f, 0.5f),
    };

    const u32 cube_indices[36] = {
        4, 5, 6, 4, 6, 7, 1, 0, 3, 1, 3, 2, 5, 1, 2, 5, 2, 6,
        0, 4, 7, 0, 7, 3, 7, 6, 2, 7, 2, 3, 0, 1, 5, 0, 5, 4,
    };

    const f32 cubes[4][4] = {
        {1.5f, 0.75f, -3.5f, 1.5f},
        {-2.6f, 0.5f, -1.0f, 1.0f},
        {-2.0f, 0.8f, -0.6f, 1.0f},
        {3.0f, 0.2f, 0.0f, 1.0f},
    };

    Renderer* renderer = application_get_renderer();
    Vector3 vertices[4 + 8 * 4];
    u32 indices[6 + 36 * 4];
    u32 v = 0;
    u32 i = 0;

    vertices[v++] = vec3(-10.0f, 0.0f, -10.0f);
    vertices[v++] = vec3(10.0f, 0.0f, -10.0f);
    vertices[v++] = vec3(10.0f, 0.0f, 10.0f);
    vertices[v++] = vec3(-10.0f, 0.0f, 10.0f);
    indices[i++] = 3;
    indices[i++] = 2;
    indices[i++] = 1;
    indices[i++] = 3;
    indices[i++] = 1;
    indices[i++] = 0;

    for (u32 c = 0; c < 4; c++) {
        const u32 base = v;
        for (u32 k = 0; k < 8; k++) {
            vertices[v++] = vec3(
                cubes[c][0] + corners[k].x * cubes[c][3],
                cubes[c][1] + corners[k].y * cubes[c][3],
                cubes[c][2] + corners[k].z * cubes[c][3]
            );
        }
        for (u32 k = 0; k < 36; k++) {
            indices[i++] = base + cube_indices[k];
        }
    }
    scene_index_count = i;

    const BufferConfig vertex_buffer_config = {
        .type = BUFFER_TYPE_VERTEX,
        .usage = BUFFER_USAGE_DYNAMIC,
        .data = vertices,
        .size = sizeof(vertices)
    };
    vertex_buffer = buffer_create(renderer, &vertex_buffer_config);

    const BufferConfig index_buffer_config = {
        .type = BUFFER_TYPE_INDEX,
        .usage = BUFFER_USAGE_DYNAMIC,
        .data = indices,
        .size = sizeof(indices)
    };
    index_buffer = buffer_create(renderer, &index_buffer_config);

    ShaderSource sources[] = {
        {.stage = SHADER_STAGE_VERTEX, .source = basic_shader_vertex_source},
        {.stage = SHADER_STAGE_FRAGMENT, .source = basic_shader_fragment_source},
    };
    const ShaderConfig shader_config = {
        .name = "basic_shader",
        .stages = sources,
        .stage_count = 2,
    };
    shader = shader_create(renderer, &shader_config);

    RenderPassAttachment color = {
        .load = ATTACHMENT_LOAD_OP_CLEAR,
        .store = ATTACHMENT_STORE_OP_STORE,
        .clear = vec4(0.2f, 0.1f, 0.1f, 1.0f),
    };
    RenderPassAttachment depth = {
        .load = ATTACHMENT_LOAD_OP_CLEAR,
        .store = ATTACHMENT_STORE_OP_DONT_CARE,
        .clear = vec4(1.0f, 0.0f, 0.0f, 0.0f),
    };
    const RenderPassConfig pass_config = {
        .name = "main_pass",
        .color_attachments = &color,
        .color_attachment_count = 1,
        .depth_stencil_attachment = &depth,
    };
    render_pass = render_pass_create(renderer, &pass_config);

    const RenderPipelineConfig base_pipeline_config = {
        .name = "base_pipeline",
        .shader = shader,
        .pass = render_pass,
        .depth = {
            .test = true,
            .write = true,
            .compare = COMPARE_LESS,
        },
    };
    base_pipeline = render_pipeline_create(renderer, &base_pipeline_config);

    camera = camera_create();
    camera_set_position(camera, vec3(0.0f, 2.5f, 8.0f));
    camera_update(
        camera,
        (Vector2i){
            application_get_window()->width,
            application_get_window()->height,
        }
    );

    const BufferConfig ubo_config = {
        .type = BUFFER_TYPE_UNIFORM,
        .binding = 0,
        .size = sizeof(CameraUBO),
        .usage = BUFFER_USAGE_DYNAMIC,
    };
    ubo = buffer_create(renderer, &ubo_config);
}

void sandbox_update(f32 delta_time) {
    if (input_is_key_down(KEY_ESCAPE)) {
        application_exit();
    }

    timer += delta_time;
    // Otherwise title goes brrrr
    if (timer >= 0.5f) {
        // Temporary FPS debug title.
        f32 fps = 1.0f / delta_time;
        char fps_str[32];
        snprintf(fps_str, sizeof(fps_str), "Sandbox - %.2f fps", fps);
        platform_window_set_title(application_get_window(), fps_str);
        timer = 0.0f;
    }

    Vector3 delta = vec3_zero();
    const f32 speed = 5.0f * delta_time;

    // Lateral movements
    if (input_is_key_down(KEY_W) || input_is_key_down(KEY_UP)) {
        delta.z -= speed;
    }
    if (input_is_key_down(KEY_S) || input_is_key_down(KEY_DOWN)) {
        delta.z += speed;
    }
    if (input_is_key_down(KEY_A) || input_is_key_down(KEY_LEFT)) {
        delta.x -= speed;
    }
    if (input_is_key_down(KEY_D) || input_is_key_down(KEY_RIGHT)) {
        delta.x += speed;
    }

    // Vertical movements
    if (input_is_key_down(KEY_SPACE)) {
        delta.y += speed;
    }
    if (input_is_key_down(KEY_RIGHT_SHIFT) || input_is_key_down(KEY_LEFT_SHIFT)) {
        delta.y -= speed;
    }

    // Only move if delta isn't zero
    if (delta.x != 0.0f || delta.z != 0.0f || delta.y != 0.0f) {
        camera_move(camera, delta);
    }

    Renderer* renderer = application_get_renderer();
    render_pass_begin(render_pass, swapchain_get_current_target(renderer->swapchain));
    {
        // This needs majorly cleaned up.
        const CameraUBO ubo_data = {
            .view = camera_get_view(camera),
            .projection = camera_get_projection(camera),
        };
        render_cmd_push_constants(
            render_pass->command_buffer, base_pipeline, 0, sizeof(ubo_data), &ubo_data
        );
        RenderPacket packet = {
            .pipeline = base_pipeline,
            .vertex_buffer = vertex_buffer,
            .index_buffer = index_buffer,
            .index_count = scene_index_count,
        };
        render_pass_submit(render_pass, &packet);
    }
    render_pass_end(renderer, render_pass);
}

void sandbox_shutdown() {
    shader_destroy(shader);
    buffer_destroy(vertex_buffer);
    buffer_destroy(index_buffer);
    buffer_destroy(ubo);
    render_pipeline_destroy(base_pipeline);
    render_pass_destroy(render_pass);
}

void application_init(ApplicationConfig* config) {
    static VaraWindowConfig window_config = {
        .x = 100,
        .y = 100,
        .width = 800,
        .height = 600,
        .renderer_type = RENDERER_TYPE_VULKAN,
        .title = "Vara Engine - Sandbox",
        .name = "vara_sandbox"
    };

    config->name = window_config.name;
    config->level = LOG_LEVEL_DEBUG;
    config->window_config = &window_config;
    config->renderer_type = window_config.renderer_type;

    config->app.on_init = sandbox_init;
    config->app.on_update = sandbox_update;
    config->app.on_shutdown = sandbox_shutdown;
}
