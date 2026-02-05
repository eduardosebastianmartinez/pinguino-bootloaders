#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <bcm_host.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

typedef struct {
    EGLDisplay display;
    EGLSurface surface;
    EGLContext context;
    uint32_t screen_width;
    uint32_t screen_height;
    EGL_DISPMANX_WINDOW_T native_window;
    DISPMANX_DISPLAY_HANDLE_T dispman_display;
    DISPMANX_ELEMENT_HANDLE_T dispman_element;
    DISPMANX_UPDATE_HANDLE_T dispman_update;
} gl_state_t;

static const char *vertex_shader_src =
    "attribute vec2 a_position;\n"
    "void main() {\n"
    "  gl_Position = vec4(a_position, 0.0, 1.0);\n"
    "}\n";

static const char *fragment_shader_src =
    "precision mediump float;\n"
    "void main() {\n"
    "  gl_FragColor = vec4(1.0, 0.0, 0.0, 1.0);\n"
    "}\n";

static void die(const char *message) {
    fprintf(stderr, "%s\n", message);
    exit(EXIT_FAILURE);
}

static GLuint compile_shader(GLenum type, const char *source) {
    GLuint shader = glCreateShader(type);
    GLint compiled = 0;

    glShaderSource(shader, 1, &source, NULL);
    glCompileShader(shader);
    glGetShaderiv(shader, GL_COMPILE_STATUS, &compiled);

    if (!compiled) {
        char log[512];
        GLsizei length = 0;
        glGetShaderInfoLog(shader, sizeof(log), &length, log);
        fprintf(stderr, "Shader compile error: %s\n", log);
        glDeleteShader(shader);
        return 0;
    }

    return shader;
}

static GLuint create_program(void) {
    GLuint vertex_shader = compile_shader(GL_VERTEX_SHADER, vertex_shader_src);
    GLuint fragment_shader = compile_shader(GL_FRAGMENT_SHADER, fragment_shader_src);

    if (!vertex_shader || !fragment_shader) {
        die("Failed to compile shaders");
    }

    GLuint program = glCreateProgram();
    glAttachShader(program, vertex_shader);
    glAttachShader(program, fragment_shader);
    glBindAttribLocation(program, 0, "a_position");
    glLinkProgram(program);

    GLint linked = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &linked);
    if (!linked) {
        char log[512];
        GLsizei length = 0;
        glGetProgramInfoLog(program, sizeof(log), &length, log);
        fprintf(stderr, "Program link error: %s\n", log);
        glDeleteProgram(program);
        die("Failed to link shader program");
    }

    glDeleteShader(vertex_shader);
    glDeleteShader(fragment_shader);

    return program;
}

static void init_egl(gl_state_t *state) {
    bcm_host_init();

    if (graphics_get_display_size(0, &state->screen_width, &state->screen_height) != 0) {
        die("Unable to get display size");
    }

    EGLDisplay display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
    if (display == EGL_NO_DISPLAY) {
        die("Unable to get EGL display");
    }

    if (!eglInitialize(display, NULL, NULL)) {
        die("Unable to initialize EGL");
    }

    static const EGLint config_attributes[] = {
        EGL_RED_SIZE, 8,
        EGL_GREEN_SIZE, 8,
        EGL_BLUE_SIZE, 8,
        EGL_ALPHA_SIZE, 8,
        EGL_DEPTH_SIZE, 16,
        EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
        EGL_RENDERABLE_TYPE, EGL_OPENGL_ES2_BIT,
        EGL_NONE
    };

    EGLConfig config;
    EGLint num_config;
    if (!eglChooseConfig(display, config_attributes, &config, 1, &num_config) || num_config < 1) {
        die("Unable to choose EGL config");
    }

    static const EGLint context_attributes[] = {
        EGL_CONTEXT_CLIENT_VERSION, 2,
        EGL_NONE
    };

    EGLContext context = eglCreateContext(display, config, EGL_NO_CONTEXT, context_attributes);
    if (context == EGL_NO_CONTEXT) {
        die("Unable to create EGL context");
    }

    VC_RECT_T dst_rect = {0, 0, (int32_t)state->screen_width, (int32_t)state->screen_height};
    VC_RECT_T src_rect = {0, 0, (int32_t)state->screen_width << 16, (int32_t)state->screen_height << 16};

    state->dispman_display = vc_dispmanx_display_open(0);
    state->dispman_update = vc_dispmanx_update_start(0);
    state->dispman_element = vc_dispmanx_element_add(
        state->dispman_update,
        state->dispman_display,
        0,
        &dst_rect,
        0,
        &src_rect,
        DISPMANX_PROTECTION_NONE,
        NULL,
        NULL,
        DISPMANX_NO_ROTATE);

    state->native_window.element = state->dispman_element;
    state->native_window.width = state->screen_width;
    state->native_window.height = state->screen_height;

    vc_dispmanx_update_submit_sync(state->dispman_update);

    EGLSurface surface = eglCreateWindowSurface(display, config, &state->native_window, NULL);
    if (surface == EGL_NO_SURFACE) {
        die("Unable to create EGL window surface");
    }

    if (!eglMakeCurrent(display, surface, surface, context)) {
        die("Unable to make EGL context current");
    }

    state->display = display;
    state->surface = surface;
    state->context = context;
}

static void render_square(gl_state_t *state) {
    static const GLfloat vertices[] = {
        -0.5f, -0.5f,
         0.5f, -0.5f,
        -0.5f,  0.5f,
         0.5f,  0.5f
    };

    GLuint program = create_program();
    glViewport(0, 0, (GLsizei)state->screen_width, (GLsizei)state->screen_height);
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(program);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 0, vertices);
    glEnableVertexAttribArray(0);
    glDrawArrays(GL_TRIANGLE_STRIP, 0, 4);
    glDisableVertexAttribArray(0);
    glUseProgram(0);

    eglSwapBuffers(state->display, state->surface);
    glDeleteProgram(program);
}

static void shutdown_egl(gl_state_t *state) {
    eglMakeCurrent(state->display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
    if (state->surface != EGL_NO_SURFACE) {
        eglDestroySurface(state->display, state->surface);
    }
    if (state->context != EGL_NO_CONTEXT) {
        eglDestroyContext(state->display, state->context);
    }
    eglTerminate(state->display);

    vc_dispmanx_element_remove(state->dispman_update, state->dispman_element);
    vc_dispmanx_update_submit_sync(state->dispman_update);
    vc_dispmanx_display_close(state->dispman_display);
}

int main(void) {
    gl_state_t state = {0};

    init_egl(&state);
    render_square(&state);
    sleep(5);
    shutdown_egl(&state);

    return 0;
}
