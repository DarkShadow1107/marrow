#include <GLFW/glfw3.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

uint32_t marrow_glfw_version_major(void) {
    return (uint32_t)GLFW_VERSION_MAJOR;
}

uint32_t marrow_glfw_version_minor(void) {
    return (uint32_t)GLFW_VERSION_MINOR;
}

uint32_t marrow_glfw_version_rev(void) {
    return (uint32_t)GLFW_VERSION_REVISION;
}

int32_t marrow_glfw_init(void) {
    return (int32_t)glfwInit();
}

void marrow_glfw_terminate(void) {
    glfwTerminate();
}

void marrow_glfw_window_hint(int32_t hint, int32_t value) {
    glfwWindowHint(hint, value);
}

uint64_t marrow_glfw_create_window(int32_t w, int32_t h, const uint8_t* title, size_t title_len) {
    char stack_buf[256];
    char* buf = stack_buf;
    if (title_len + 1 > sizeof(stack_buf)) {
        buf = (char*)malloc(title_len + 1);
        if (buf == NULL) {
            return 0;
        }
    }
    if (title != NULL && title_len > 0) {
        memcpy(buf, title, title_len);
    }
    buf[title_len] = '\0';

    GLFWwindow* win = glfwCreateWindow(w, h, buf, NULL, NULL);
    if (buf != stack_buf) {
        free(buf);
    }
    return (uint64_t)(uintptr_t)win;
}

void marrow_glfw_destroy_window(uint64_t win) {
    if (win != 0) {
        glfwDestroyWindow((GLFWwindow*)(uintptr_t)win);
    }
}

int32_t marrow_glfw_window_should_close(uint64_t win) {
    if (win == 0) {
        return 1;
    }
    return (int32_t)glfwWindowShouldClose((GLFWwindow*)(uintptr_t)win);
}

void marrow_glfw_set_window_should_close(uint64_t win, int32_t value) {
    if (win != 0) {
        glfwSetWindowShouldClose((GLFWwindow*)(uintptr_t)win, value);
    }
}

void marrow_glfw_make_context_current(uint64_t win) {
    glfwMakeContextCurrent((GLFWwindow*)(uintptr_t)win);
}

void marrow_glfw_swap_buffers(uint64_t win) {
    if (win != 0) {
        glfwSwapBuffers((GLFWwindow*)(uintptr_t)win);
    }
}

void marrow_glfw_swap_interval(int32_t interval) {
    glfwSwapInterval(interval);
}

void marrow_glfw_poll_events(void) {
    glfwPollEvents();
}

int32_t marrow_glfw_get_framebuffer_width(uint64_t win) {
    int w = 0;
    int h = 0;
    if (win != 0) {
        glfwGetFramebufferSize((GLFWwindow*)(uintptr_t)win, &w, &h);
    }
    return (int32_t)w;
}

int32_t marrow_glfw_get_framebuffer_height(uint64_t win) {
    int w = 0;
    int h = 0;
    if (win != 0) {
        glfwGetFramebufferSize((GLFWwindow*)(uintptr_t)win, &w, &h);
    }
    return (int32_t)h;
}

double marrow_glfw_get_time(void) {
    return glfwGetTime();
}

int32_t marrow_glfw_get_key(uint64_t win, int32_t key) {
    if (win == 0) {
        return 0;
    }
    return (int32_t)glfwGetKey((GLFWwindow*)(uintptr_t)win, key);
}

void marrow_glfw_set_cursor_locked(uint64_t win, int32_t locked) {
    if (win != 0) {
        glfwSetInputMode((GLFWwindow*)(uintptr_t)win, GLFW_CURSOR, locked ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    }
}

double marrow_glfw_get_cursor_x(uint64_t win) {
    double x = 0.0;
    double y = 0.0;
    if (win != 0) {
        glfwGetCursorPos((GLFWwindow*)(uintptr_t)win, &x, &y);
    }
    return x;
}

double marrow_glfw_get_cursor_y(uint64_t win) {
    double x = 0.0;
    double y = 0.0;
    if (win != 0) {
        glfwGetCursorPos((GLFWwindow*)(uintptr_t)win, &x, &y);
    }
    return y;
}

int32_t marrow_glfw_get_mouse_button(uint64_t win, int32_t button) {
    if (win == 0) {
        return 0;
    }
    return (int32_t)glfwGetMouseButton((GLFWwindow*)(uintptr_t)win, button);
}
