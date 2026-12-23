#include <vara/core/logger.h>
#include <vara/core/memory/memory.h>
#include <vara/core/platform/platform_window.h>

#include "vara/renderer/internal/renderer_internal.h"
#include "vara/renderer/renderer.h"

#if defined(VARA_ENABLE_OPENGL)
extern void renderer_opengl_init(RendererBackend* backend, VaraWindow* window);
#endif

#if defined(VARA_ENABLE_VULKAN)
extern void renderer_vulkan_init(RendererBackend* backend, VaraWindow* window);
#endif

RendererBackend* renderer_backend_create(VaraWindow* window) {
    RendererBackend* backend = vara_allocate(sizeof(RendererBackend));
    vara_zero_memory(backend, sizeof(RendererBackend));

    switch (window->renderer_type) {
#if defined(VARA_ENABLE_OPENGL)
        case RENDERER_TYPE_OPENGL:
            renderer_opengl_init(backend, window);
            break;
#endif
#if defined(VARA_ENABLE_VULKAN)
        case RENDERER_TYPE_VULKAN:
            renderer_vulkan_init(backend, window);
            break;
#endif
        default:
            ERROR("Unsupported renderer type.");
            vara_free(backend, sizeof(RendererBackend));
            break;
    }

    if (!backend->renderer.create(backend)) {
        FATAL("Failed to initialize Renderer!");
        renderer_backend_destroy(backend);
        vara_free(backend, sizeof(RendererBackend));
        return NULL;
    }

    return backend;
}

void renderer_backend_destroy(RendererBackend* backend) {
    if (backend) {
        backend->renderer.destroy(backend);
    }
}

RendererBackend* renderer_backend_get(Renderer* renderer) {
    if (renderer->backend) {
        return renderer->backend;
    }

    return NULL;
}
