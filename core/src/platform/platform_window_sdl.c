#include <SDL3/SDL.h>

#include "vara/core/event/event.h"
#include "vara/core/input/input.h"
#include "vara/core/logger.h"
#include "vara/core/memory/memory.h"
#include "vara/core/platform/platform.h"
#include "vara/core/platform/platform_window.h"

#define VARA_WINDOW_PROPERTY "vara.window"

struct VaraWindowState {
    SDL_Window* window;
    SDL_Cursor* cursors[CURSOR_MAX];
    b8 should_close;
};

static Key sdl_to_keycode(const SDL_Keycode keycode) {
    switch (keycode) {
        case SDLK_A:
            return KEY_A;
        case SDLK_B:
            return KEY_B;
        case SDLK_C:
            return KEY_C;
        case SDLK_D:
            return KEY_D;
        case SDLK_E:
            return KEY_E;
        case SDLK_F:
            return KEY_F;
        case SDLK_G:
            return KEY_G;
        case SDLK_H:
            return KEY_H;
        case SDLK_I:
            return KEY_I;
        case SDLK_J:
            return KEY_J;
        case SDLK_K:
            return KEY_K;
        case SDLK_L:
            return KEY_L;
        case SDLK_M:
            return KEY_M;
        case SDLK_N:
            return KEY_N;
        case SDLK_O:
            return KEY_O;
        case SDLK_P:
            return KEY_P;
        case SDLK_Q:
            return KEY_Q;
        case SDLK_R:
            return KEY_R;
        case SDLK_S:
            return KEY_S;
        case SDLK_T:
            return KEY_T;
        case SDLK_U:
            return KEY_U;
        case SDLK_V:
            return KEY_V;
        case SDLK_W:
            return KEY_W;
        case SDLK_X:
            return KEY_X;
        case SDLK_Y:
            return KEY_Y;
        case SDLK_Z:
            return KEY_Z;

        case SDLK_0:
            return KEY_0;
        case SDLK_1:
            return KEY_1;
        case SDLK_2:
            return KEY_2;
        case SDLK_3:
            return KEY_3;
        case SDLK_4:
            return KEY_4;
        case SDLK_5:
            return KEY_5;
        case SDLK_6:
            return KEY_6;
        case SDLK_7:
            return KEY_7;
        case SDLK_8:
            return KEY_8;
        case SDLK_9:
            return KEY_9;

        case SDLK_F1:
            return KEY_F1;
        case SDLK_F2:
            return KEY_F2;
        case SDLK_F3:
            return KEY_F3;
        case SDLK_F4:
            return KEY_F4;
        case SDLK_F5:
            return KEY_F5;
        case SDLK_F6:
            return KEY_F6;
        case SDLK_F7:
            return KEY_F7;
        case SDLK_F8:
            return KEY_F8;
        case SDLK_F9:
            return KEY_F9;
        case SDLK_F10:
            return KEY_F10;
        case SDLK_F11:
            return KEY_F11;
        case SDLK_F12:
            return KEY_F12;

        case SDLK_KP_0:
            return KEY_NUMPAD_0;
        case SDLK_KP_1:
            return KEY_NUMPAD_1;
        case SDLK_KP_2:
            return KEY_NUMPAD_2;
        case SDLK_KP_3:
            return KEY_NUMPAD_3;
        case SDLK_KP_4:
            return KEY_NUMPAD_4;
        case SDLK_KP_5:
            return KEY_NUMPAD_5;
        case SDLK_KP_6:
            return KEY_NUMPAD_6;
        case SDLK_KP_7:
            return KEY_NUMPAD_7;
        case SDLK_KP_8:
            return KEY_NUMPAD_8;
        case SDLK_KP_9:
            return KEY_NUMPAD_9;
        case SDLK_KP_PERIOD:
            return KEY_NUMPAD_DECIMAL;
        case SDLK_KP_DIVIDE:
            return KEY_NUMPAD_DIVIDE;
        case SDLK_KP_MULTIPLY:
            return KEY_NUMPAD_MULTIPLY;
        case SDLK_KP_MINUS:
            return KEY_NUMPAD_SUBTRACT;
        case SDLK_KP_PLUS:
            return KEY_NUMPAD_ADD;
        case SDLK_KP_ENTER:
            return KEY_NUMPAD_ENTER;
        case SDLK_KP_EQUALS:
            return KEY_NUMPAD_EQUAL;

        case SDLK_ESCAPE:
            return KEY_ESCAPE;
        case SDLK_RETURN:
            return KEY_ENTER;
        case SDLK_TAB:
            return KEY_TAB;
        case SDLK_BACKSPACE:
            return KEY_BACKSPACE;
        case SDLK_INSERT:
            return KEY_INSERT;
        case SDLK_DELETE:
            return KEY_DELETE;
        case SDLK_RIGHT:
            return KEY_RIGHT;
        case SDLK_LEFT:
            return KEY_LEFT;
        case SDLK_DOWN:
            return KEY_DOWN;
        case SDLK_UP:
            return KEY_UP;
        case SDLK_PAGEUP:
            return KEY_PAGE_UP;
        case SDLK_PAGEDOWN:
            return KEY_PAGE_DOWN;
        case SDLK_HOME:
            return KEY_HOME;
        case SDLK_END:
            return KEY_END;
        case SDLK_CAPSLOCK:
            return KEY_CAPS_LOCK;
        case SDLK_SCROLLLOCK:
            return KEY_SCROLL_LOCK;
        case SDLK_NUMLOCKCLEAR:
            return KEY_NUM_LOCK;
        case SDLK_PRINTSCREEN:
            return KEY_PRINT_SCREEN;
        case SDLK_PAUSE:
            return KEY_PAUSE;

        case SDLK_LSHIFT:
            return KEY_LEFT_SHIFT;
        case SDLK_LCTRL:
            return KEY_LEFT_CONTROL;
        case SDLK_LALT:
            return KEY_LEFT_ALT;
        case SDLK_LGUI:
            return KEY_LEFT_SUPER;
        case SDLK_RSHIFT:
            return KEY_RIGHT_SHIFT;
        case SDLK_RCTRL:
            return KEY_RIGHT_CONTROL;
        case SDLK_RALT:
            return KEY_RIGHT_ALT;
        case SDLK_RGUI:
            return KEY_RIGHT_SUPER;

        case SDLK_APOSTROPHE:
            return KEY_APOSTROPHE;
        case SDLK_COMMA:
            return KEY_COMMA;
        case SDLK_MINUS:
            return KEY_MINUS;
        case SDLK_PERIOD:
            return KEY_PERIOD;
        case SDLK_SLASH:
            return KEY_SLASH;
        case SDLK_SEMICOLON:
            return KEY_SEMICOLON;
        case SDLK_EQUALS:
            return KEY_EQUAL;
        case SDLK_LEFTBRACKET:
            return KEY_LBRACKET;
        case SDLK_BACKSLASH:
            return KEY_BACKSLASH;
        case SDLK_RIGHTBRACKET:
            return KEY_RBRACKET;
        case SDLK_GRAVE:
            return KEY_GRAVE;
        case SDLK_SPACE:
            return KEY_SPACE;
        case SDLK_APPLICATION:
            return KEY_MENU;

        default:
            return KEY_UNKNOWN;
    }
}

static MouseButton sdl_to_mouse(const u8 button) {
    switch (button) {
        case SDL_BUTTON_LEFT:
            return MOUSE_BUTTON_LEFT;
        case SDL_BUTTON_RIGHT:
            return MOUSE_BUTTON_RIGHT;
        case SDL_BUTTON_MIDDLE:
            return MOUSE_BUTTON_MIDDLE;
        default:
            return -1;
    }
}

static SDL_SystemCursor cursor_type_to_sdl(const CursorType cursor) {
    switch (cursor) {
        case CURSOR_NORMAL:
            return SDL_SYSTEM_CURSOR_DEFAULT;
        case CURSOR_HAND:
            return SDL_SYSTEM_CURSOR_POINTER;
        case CURSOR_HORIZONTAL_RESIZE:
            return SDL_SYSTEM_CURSOR_EW_RESIZE;
        case CURSOR_VERTICAL_RESIZE:
            return SDL_SYSTEM_CURSOR_NS_RESIZE;
        case CURSOR_BEAM:
            return SDL_SYSTEM_CURSOR_TEXT;
        case CURSOR_CROSSHAIR:
            return SDL_SYSTEM_CURSOR_CROSSHAIR;
        default:
            return SDL_SYSTEM_CURSOR_DEFAULT;
    }
}

static VaraWindow* window_from_sdl(SDL_Window* window) {
    if (!window) {
        return NULL;
    }

    return SDL_GetPointerProperty(SDL_GetWindowProperties(window), VARA_WINDOW_PROPERTY, NULL);
}

static void window_update_size(VaraWindow* window) {
    SDL_Window* handle = window->platform_state->window;
    SDL_GetWindowSize(handle, &window->width, &window->height);
    SDL_GetWindowSizeInPixels(handle, &window->framebuffer_width, &window->framebuffer_height);
    window->pixel_density = SDL_GetWindowPixelDensity(handle);
}

static void handle_window_event(const SDL_Event* event) {
    SDL_Window* handle = SDL_GetWindowFromID(event->window.windowID);
    VaraWindow* window = window_from_sdl(handle);
    if (!window) {
        return;
    }

    switch (event->type) {
        case SDL_EVENT_WINDOW_RESIZED: {
            window_update_size(window);

            EventData data = {0};
            data.i32[0] = window->width;
            data.i32[1] = window->height;
            event_fire(EVENT_WINDOW_RESIZE, window, &data);
            break;
        }
        case SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
            window_update_size(window);
            break;
        case SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:
            window_update_size(window);
            break;
        case SDL_EVENT_WINDOW_MOVED:
            window->x = event->window.data1;
            window->y = event->window.data2;
            break;
        case SDL_EVENT_WINDOW_CLOSE_REQUESTED: {
            window->platform_state->should_close = true;

            EventData data = {0};
            event_fire(EVENT_WINDOW_CLOSE, window, &data);
            break;
        }
        default:
            break;
    }
}

// SHould only have one window, but for safety, and for later when I add support for multiple.
static void handle_quit_event(void) {
    int count = 0;
    SDL_Window** windows = SDL_GetWindows(&count);
    for (int i = 0; i < count; i++) {
        VaraWindow* window = window_from_sdl(windows[i]);
        if (window) {
            window->platform_state->should_close = true;
        }
    }

    SDL_free(windows);
}

b8 platform_poll_events(void) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        switch (event.type) {
            case SDL_EVENT_KEY_DOWN: {
                const Key key = sdl_to_keycode(event.key.key);
                if (key != KEY_UNKNOWN) {
                    input_system_process_key(key, event.key.down);
                }
                break;
            }
            case SDL_EVENT_KEY_UP: {
                const Key key = sdl_to_keycode(event.key.key);
                if (key != KEY_UNKNOWN) {
                    input_system_process_key(key, event.key.down);
                }
                break;
            }

            case SDL_EVENT_MOUSE_BUTTON_DOWN: {
                const MouseButton button = sdl_to_mouse(event.button.button);
                if (button != MOUSE_BUTTON_MAX) {
                    input_system_process_mouse(button, event.button.down);
                }
                break;
            }
            case SDL_EVENT_MOUSE_BUTTON_UP: {
                const MouseButton button = sdl_to_mouse(event.button.button);
                if (button != MOUSE_BUTTON_MAX) {
                    input_system_process_mouse(button, event.button.down);
                }
                break;
            }

            case SDL_EVENT_MOUSE_MOTION:
                input_system_process_mouse_move(event.motion.x, event.motion.y);
                break;
            case SDL_EVENT_QUIT:
                handle_quit_event();
                break;
            default:
                if (event.type >= SDL_EVENT_WINDOW_FIRST && event.type <= SDL_EVENT_WINDOW_LAST) {
                    handle_window_event(&event);
                }
                break;
        }
    }

    return true;
}

VaraWindow* platform_window_create(const VaraWindowConfig* config) {
    if (!config) {
        ERROR("platform_window_create: config was NULL");
        return NULL;
    }

    DEBUG("Creating VaraWindow named('%s')", config->name);
    VaraWindow* window = vara_allocate(sizeof(VaraWindow));
    if (!window) {
        ERROR("Failed to allocate VaraWindow");
        return NULL;
    }

    window->platform_state = vara_allocate(sizeof(VaraWindowState));
    if (!window->platform_state) {
        ERROR("Failed to allocate VaraWindowState");
        vara_free(window, sizeof(VaraWindow));
        return NULL;
    }

    SDL_WindowFlags flags = SDL_WINDOW_HIDDEN | SDL_WINDOW_RESIZABLE;

    switch (config->renderer_type) {
        case RENDERER_TYPE_OPENGL:
            flags |= SDL_WINDOW_OPENGL;
#if defined(VARA_PLATFORM_APPLE)
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 4);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG);
#else
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 3);
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 3);
#endif
            SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE);
            break;
        case RENDERER_TYPE_VULKAN:
            flags |= SDL_WINDOW_VULKAN;
#if defined(VARA_PLATFORM_APPLE)
            SDL_SetHint(
                SDL_HINT_VULKAN_LIBRARY, "@executable_path/../Frameworks/libvulkan.1.dylib"
            );
#endif
            break;
        default:
            break;
    }

    SDL_Window* sdl_window = SDL_CreateWindow(config->title, config->width, config->height, flags);
    if (!sdl_window) {
        ERROR("Failed to create SDL3 window: %s", SDL_GetError());
        platform_window_destroy(window);
        return NULL;
    }

    window->platform_state->window = sdl_window;

    SDL_SetPointerProperty(
        SDL_GetWindowProperties(window->platform_state->window), VARA_WINDOW_PROPERTY, window
    );
    SDL_SetWindowPosition(window->platform_state->window, config->x, config->y);
    SDL_GetWindowPosition(window->platform_state->window, &window->x, &window->y);
    window_update_size(window);

    window->title = config->title;
    window->name = config->name;
    window->renderer_type = config->renderer_type;

    return window;
}

void platform_window_destroy(VaraWindow* window) {
    if (!window || !window->platform_state) {
        return;
    }

    DEBUG("Destroying VaraWindow named('%s')", window->name);
    // Possibly add support for multiple windows later
    if (window->platform_state->window) {
        SDL_DestroyWindow(window->platform_state->window);
        window->platform_state->window = NULL;
    }

    vara_free(window->platform_state, sizeof(VaraWindowState));
    window->platform_state = NULL;
    vara_free(window, sizeof(VaraWindow));
}

void platform_window_set_title(VaraWindow* window, const char* title) {
    SDL_SetWindowTitle(window->platform_state->window, title);
}

void platform_window_set_size(VaraWindow* window, const u32 width, const u32 height) {
    SDL_SetWindowSize(window->platform_state->window, (i32)width, (i32)height);
}

void platform_window_set_position(VaraWindow* window, const i32 x, const i32 y) {
    SDL_SetWindowPosition(window->platform_state->window, x, y);
}

void platform_window_set_cursor(VaraWindow* window, const CursorType cursor) {
    SDL_Cursor* handle = window->platform_state->cursors[cursor];
    if (!handle) {
        handle = SDL_CreateSystemCursor(cursor_type_to_sdl(cursor));
    }
    SDL_SetCursor(handle);
}

Vector2i platform_window_get_size(VaraWindow* window) {
    return (Vector2i){
        window->width,
        window->height,
    };
}

Vector2i platform_window_get_framebuffer_size(VaraWindow* window) {
    return (Vector2i){
        window->framebuffer_width,
        window->framebuffer_height,
    };
}

void* platform_window_get_native_handle(const VaraWindow* window) {
    if (!window) {
        return NULL;
    }

    return window->platform_state->window;
}

void* platform_window_get_proc_address(const char* name) {
    if (!name) {
        return NULL;
    }

    return SDL_GL_GetProcAddress(name);
}

void platform_window_set_visible(VaraWindow* window, const b8 visible) {
    if (visible) {
        SDL_ShowWindow(window->platform_state->window);
    } else {
        SDL_HideWindow(window->platform_state->window);
    }
}

b8 platform_window_should_close(VaraWindow* window) {
    return window->platform_state->should_close;
}
