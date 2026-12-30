#include <stdint.h>
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#ifdef _WIN32
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <GL/gl.h>
#else
#include <GL/gl.h>
#endif

void marrow_gl_set_fog(float r, float g, float b, float density) {
    GLfloat color[4] = { r, g, b, 1.0f };
    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogf(GL_FOG_DENSITY, density);
    glFogfv(GL_FOG_COLOR, color);
}

void marrow_gl_draw_crosshair(int32_t w, int32_t h) {
    if (w <= 0 || h <= 0) {
        return;
    }
    glDisable(GL_FOG);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, (double)w, (double)h, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    float cx = (float)w * 0.5f;
    float cy = (float)h * 0.5f;
    float arm = 9.0f;
    float thick = 1.5f;

    glColor3f(0.95f, 0.96f, 0.98f);
    glBegin(GL_QUADS);
    // Horizontal bar
    glVertex2f(cx - arm, cy - thick);
    glVertex2f(cx + arm, cy - thick);
    glVertex2f(cx + arm, cy + thick);
    glVertex2f(cx - arm, cy + thick);
    // Vertical bar
    glVertex2f(cx - thick, cy - arm);
    glVertex2f(cx + thick, cy - arm);
    glVertex2f(cx + thick, cy + arm);
    glVertex2f(cx - thick, cy + arm);
    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_FOG);
}

static void write_u16_le(uint8_t* p, uint16_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
}

static void write_u32_le(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xFFu);
    p[1] = (uint8_t)((v >> 8) & 0xFFu);
    p[2] = (uint8_t)((v >> 16) & 0xFFu);
    p[3] = (uint8_t)((v >> 24) & 0xFFu);
}

int32_t marrow_gl_save_bmp(int32_t w, int32_t h, const uint8_t* path, size_t path_len) {
    if (w <= 0 || h <= 0 || path == NULL || path_len == 0) {
        return -1;
    }
    char* pbuf = (char*)malloc(path_len + 1);
    if (pbuf == NULL) {
        return -2;
    }
    memcpy(pbuf, path, path_len);
    pbuf[path_len] = '\0';

    int32_t row_bytes = (w * 3 + 3) & ~3;
    uint32_t img_size = (uint32_t)row_bytes * (uint32_t)h;
    uint8_t* pixels = (uint8_t*)malloc(img_size);
    if (pixels == NULL) {
        free(pbuf);
        return -3;
    }

    glPixelStorei(GL_PACK_ALIGNMENT, 4);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, pixels);

    // Swap R and B in place to BGR for BMP
    for (int32_t y = 0; y < h; y++) {
        uint8_t* row = pixels + (size_t)y * (size_t)row_bytes;
        for (int32_t x = 0; x < w; x++) {
            uint8_t tmp = row[x * 3 + 0];
            row[x * 3 + 0] = row[x * 3 + 2];
            row[x * 3 + 2] = tmp;
        }
    }

    FILE* fp = fopen(pbuf, "wb");
    free(pbuf);
    if (fp == NULL) {
        free(pixels);
        return -4;
    }

    uint8_t header[54];
    memset(header, 0, sizeof(header));
    header[0] = 'B';
    header[1] = 'M';
    write_u32_le(header + 2, 54u + img_size);
    write_u32_le(header + 10, 54u);
    write_u32_le(header + 14, 40u);
    write_u32_le(header + 18, (uint32_t)w);
    write_u32_le(header + 22, (uint32_t)h);
    write_u16_le(header + 26, 1u);
    write_u16_le(header + 28, 24u);
    write_u32_le(header + 34, img_size);

    size_t wrote_h = fwrite(header, 1, sizeof(header), fp);
    size_t wrote_p = fwrite(pixels, 1, img_size, fp);
    fclose(fp);
    free(pixels);

    return (wrote_h == sizeof(header) && wrote_p == img_size) ? 0 : -5;
}

static void marrow_glyph_5x7(char c, uint8_t out[7]) {
    static const uint8_t g_space[7] = {0,0,0,0,0,0,0};
    if (c >= 'a' && c <= 'z') {
        c = (char)(c - 'a' + 'A');
    }
    switch (c) {
        case 'A': { static const uint8_t g[7]={0x0E,0x11,0x11,0x1F,0x11,0x11,0x11}; memcpy(out,g,7); return; }
        case 'B': { static const uint8_t g[7]={0x1E,0x11,0x11,0x1E,0x11,0x11,0x1E}; memcpy(out,g,7); return; }
        case 'C': { static const uint8_t g[7]={0x0E,0x11,0x10,0x10,0x10,0x11,0x0E}; memcpy(out,g,7); return; }
        case 'D': { static const uint8_t g[7]={0x1E,0x11,0x11,0x11,0x11,0x11,0x1E}; memcpy(out,g,7); return; }
        case 'E': { static const uint8_t g[7]={0x1F,0x10,0x10,0x1E,0x10,0x10,0x1F}; memcpy(out,g,7); return; }
        case 'F': { static const uint8_t g[7]={0x1F,0x10,0x10,0x1E,0x10,0x10,0x10}; memcpy(out,g,7); return; }
        case 'G': { static const uint8_t g[7]={0x0E,0x11,0x10,0x17,0x11,0x11,0x0F}; memcpy(out,g,7); return; }
        case 'H': { static const uint8_t g[7]={0x11,0x11,0x11,0x1F,0x11,0x11,0x11}; memcpy(out,g,7); return; }
        case 'I': { static const uint8_t g[7]={0x0E,0x04,0x04,0x04,0x04,0x04,0x0E}; memcpy(out,g,7); return; }
        case 'J': { static const uint8_t g[7]={0x07,0x02,0x02,0x02,0x12,0x12,0x0C}; memcpy(out,g,7); return; }
        case 'K': { static const uint8_t g[7]={0x11,0x12,0x14,0x18,0x14,0x12,0x11}; memcpy(out,g,7); return; }
        case 'L': { static const uint8_t g[7]={0x10,0x10,0x10,0x10,0x10,0x10,0x1F}; memcpy(out,g,7); return; }
        case 'M': { static const uint8_t g[7]={0x11,0x1B,0x15,0x15,0x11,0x11,0x11}; memcpy(out,g,7); return; }
        case 'N': { static const uint8_t g[7]={0x11,0x19,0x15,0x13,0x11,0x11,0x11}; memcpy(out,g,7); return; }
        case 'O': { static const uint8_t g[7]={0x0E,0x11,0x11,0x11,0x11,0x11,0x0E}; memcpy(out,g,7); return; }
        case 'P': { static const uint8_t g[7]={0x1E,0x11,0x11,0x1E,0x10,0x10,0x10}; memcpy(out,g,7); return; }
        case 'Q': { static const uint8_t g[7]={0x0E,0x11,0x11,0x11,0x15,0x12,0x0D}; memcpy(out,g,7); return; }
        case 'R': { static const uint8_t g[7]={0x1E,0x11,0x11,0x1E,0x14,0x12,0x11}; memcpy(out,g,7); return; }
        case 'S': { static const uint8_t g[7]={0x0F,0x10,0x10,0x0E,0x01,0x01,0x1E}; memcpy(out,g,7); return; }
        case 'T': { static const uint8_t g[7]={0x1F,0x04,0x04,0x04,0x04,0x04,0x04}; memcpy(out,g,7); return; }
        case 'U': { static const uint8_t g[7]={0x11,0x11,0x11,0x11,0x11,0x11,0x0E}; memcpy(out,g,7); return; }
        case 'V': { static const uint8_t g[7]={0x11,0x11,0x11,0x11,0x11,0x0A,0x04}; memcpy(out,g,7); return; }
        case 'W': { static const uint8_t g[7]={0x11,0x11,0x11,0x15,0x15,0x1B,0x11}; memcpy(out,g,7); return; }
        case 'X': { static const uint8_t g[7]={0x11,0x11,0x0A,0x04,0x0A,0x11,0x11}; memcpy(out,g,7); return; }
        case 'Y': { static const uint8_t g[7]={0x11,0x11,0x0A,0x04,0x04,0x04,0x04}; memcpy(out,g,7); return; }
        case 'Z': { static const uint8_t g[7]={0x1F,0x01,0x02,0x04,0x08,0x10,0x1F}; memcpy(out,g,7); return; }
        case '0': { static const uint8_t g[7]={0x0E,0x11,0x13,0x15,0x19,0x11,0x0E}; memcpy(out,g,7); return; }
        case '1': { static const uint8_t g[7]={0x04,0x0C,0x04,0x04,0x04,0x04,0x0E}; memcpy(out,g,7); return; }
        case '2': { static const uint8_t g[7]={0x0E,0x11,0x01,0x06,0x08,0x10,0x1F}; memcpy(out,g,7); return; }
        case '3': { static const uint8_t g[7]={0x1E,0x01,0x01,0x0E,0x01,0x01,0x1E}; memcpy(out,g,7); return; }
        case '4': { static const uint8_t g[7]={0x02,0x06,0x0A,0x12,0x1F,0x02,0x02}; memcpy(out,g,7); return; }
        case '5': { static const uint8_t g[7]={0x1F,0x10,0x1E,0x01,0x01,0x11,0x0E}; memcpy(out,g,7); return; }
        case '6': { static const uint8_t g[7]={0x06,0x08,0x10,0x1E,0x11,0x11,0x0E}; memcpy(out,g,7); return; }
        case '7': { static const uint8_t g[7]={0x1F,0x01,0x02,0x04,0x08,0x08,0x08}; memcpy(out,g,7); return; }
        case '8': { static const uint8_t g[7]={0x0E,0x11,0x11,0x0E,0x11,0x11,0x0E}; memcpy(out,g,7); return; }
        case '9': { static const uint8_t g[7]={0x0E,0x11,0x11,0x0F,0x01,0x02,0x0C}; memcpy(out,g,7); return; }
        case '%': { static const uint8_t g[7]={0x19,0x19,0x02,0x04,0x08,0x13,0x13}; memcpy(out,g,7); return; }
        case ':': { static const uint8_t g[7]={0x00,0x04,0x04,0x00,0x04,0x04,0x00}; memcpy(out,g,7); return; }
        case '.': { static const uint8_t g[7]={0x00,0x00,0x00,0x00,0x00,0x06,0x06}; memcpy(out,g,7); return; }
        case '-': { static const uint8_t g[7]={0x00,0x00,0x00,0x1F,0x00,0x00,0x00}; memcpy(out,g,7); return; }
        case '+': { static const uint8_t g[7]={0x00,0x04,0x04,0x1F,0x04,0x04,0x00}; memcpy(out,g,7); return; }
        case '/': { static const uint8_t g[7]={0x01,0x01,0x02,0x04,0x08,0x10,0x10}; memcpy(out,g,7); return; }
        case '|': { static const uint8_t g[7]={0x04,0x04,0x04,0x04,0x04,0x04,0x04}; memcpy(out,g,7); return; }
        case '(': { static const uint8_t g[7]={0x02,0x04,0x08,0x08,0x08,0x04,0x02}; memcpy(out,g,7); return; }
        case ')': { static const uint8_t g[7]={0x08,0x04,0x02,0x02,0x02,0x04,0x08}; memcpy(out,g,7); return; }
        case '[': { static const uint8_t g[7]={0x0E,0x08,0x08,0x08,0x08,0x08,0x0E}; memcpy(out,g,7); return; }
        case ']': { static const uint8_t g[7]={0x0E,0x02,0x02,0x02,0x02,0x02,0x0E}; memcpy(out,g,7); return; }
        default: memcpy(out, g_space, 7); return;
    }
}

void marrow_gl_draw_text_2d(
    int32_t w, int32_t h,
    float x, float y, float scale,
    float r, float g, float b,
    const uint8_t* text, size_t len
) {
    if (w <= 0 || h <= 0 || text == NULL || len == 0 || scale <= 0.0f) {
        return;
    }
    GLboolean was_depth = glIsEnabled(GL_DEPTH_TEST);
    GLboolean was_cull = glIsEnabled(GL_CULL_FACE);
    GLboolean was_fog = glIsEnabled(GL_FOG);

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_FOG);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    glOrtho(0.0, (double)w, (double)h, 0.0, -1.0, 1.0);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glColor3f(r, g, b);
    glBegin(GL_QUADS);
    float cx = x;
    for (size_t i = 0; i < len; i++) {
        uint8_t glyph[7];
        marrow_glyph_5x7((char)text[i], glyph);
        for (int row = 0; row < 7; row++) {
            uint8_t bits = glyph[row];
            for (int col = 0; col < 5; col++) {
                if ((bits & (1u << (4 - col))) != 0u) {
                    float px = cx + (float)col * scale;
                    float py = y + (float)row * scale;
                    glVertex2f(px, py);
                    glVertex2f(px + scale, py);
                    glVertex2f(px + scale, py + scale);
                    glVertex2f(px, py + scale);
                }
            }
        }
        cx += 6.0f * scale;
    }
    glEnd();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    if (was_depth) glEnable(GL_DEPTH_TEST);
    if (was_cull) glEnable(GL_CULL_FACE);
    if (was_fog) glEnable(GL_FOG);
}

/* --- Phase 9A: Dynamic OpenGL 3.3+ Core Loader, Shaders & VBOs --- */

#ifndef GL_VERTEX_SHADER
#define GL_VERTEX_SHADER 0x8B31
#endif
#ifndef GL_FRAGMENT_SHADER
#define GL_FRAGMENT_SHADER 0x8B30
#endif
#ifndef GL_COMPILE_STATUS
#define GL_COMPILE_STATUS 0x8B81
#endif
#ifndef GL_LINK_STATUS
#define GL_LINK_STATUS 0x8B82
#endif
#ifndef GL_ARRAY_BUFFER
#define GL_ARRAY_BUFFER 0x8892
#endif
#ifndef GL_STATIC_DRAW
#define GL_STATIC_DRAW 0x88E4
#endif

typedef char GLchar;
typedef ptrdiff_t GLsizeiptr;

#ifdef _WIN32
#define MARROW_APIENTRY APIENTRY
#else
#define MARROW_APIENTRY
#endif

typedef GLuint (MARROW_APIENTRY *PFN_glCreateShader)(GLenum);
typedef void (MARROW_APIENTRY *PFN_glShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
typedef void (MARROW_APIENTRY *PFN_glCompileShader)(GLuint);
typedef void (MARROW_APIENTRY *PFN_glGetShaderiv)(GLuint, GLenum, GLint*);
typedef void (MARROW_APIENTRY *PFN_glDeleteShader)(GLuint);
typedef GLuint (MARROW_APIENTRY *PFN_glCreateProgram)(void);
typedef void (MARROW_APIENTRY *PFN_glAttachShader)(GLuint, GLuint);
typedef void (MARROW_APIENTRY *PFN_glLinkProgram)(GLuint);
typedef void (MARROW_APIENTRY *PFN_glGetProgramiv)(GLuint, GLenum, GLint*);
typedef void (MARROW_APIENTRY *PFN_glUseProgram)(GLuint);
typedef void (MARROW_APIENTRY *PFN_glDeleteProgram)(GLuint);
typedef void (MARROW_APIENTRY *PFN_glGenBuffers)(GLsizei, GLuint*);
typedef void (MARROW_APIENTRY *PFN_glBindBuffer)(GLenum, GLuint);
typedef void (MARROW_APIENTRY *PFN_glBufferData)(GLenum, GLsizeiptr, const void*, GLenum);
typedef void (MARROW_APIENTRY *PFN_glDeleteBuffers)(GLsizei, const GLuint*);
typedef GLint (MARROW_APIENTRY *PFN_glGetUniformLocation)(GLuint, const GLchar*);
typedef void (MARROW_APIENTRY *PFN_glUniform1f)(GLint, GLfloat);

static int g_gl3_loaded = 0;
static PFN_glCreateShader p_glCreateShader = NULL;
static PFN_glShaderSource p_glShaderSource = NULL;
static PFN_glCompileShader p_glCompileShader = NULL;
static PFN_glGetShaderiv p_glGetShaderiv = NULL;
static PFN_glDeleteShader p_glDeleteShader = NULL;
static PFN_glCreateProgram p_glCreateProgram = NULL;
static PFN_glAttachShader p_glAttachShader = NULL;
static PFN_glLinkProgram p_glLinkProgram = NULL;
static PFN_glGetProgramiv p_glGetProgramiv = NULL;
static PFN_glUseProgram p_glUseProgram = NULL;
static PFN_glDeleteProgram p_glDeleteProgram = NULL;
static PFN_glGenBuffers p_glGenBuffers = NULL;
static PFN_glBindBuffer p_glBindBuffer = NULL;
static PFN_glBufferData p_glBufferData = NULL;
static PFN_glDeleteBuffers p_glDeleteBuffers = NULL;
static PFN_glGetUniformLocation p_glGetUniformLocation = NULL;
static PFN_glUniform1f p_glUniform1f = NULL;

int32_t marrow_gl3_init(void) {
#ifdef _WIN32
    p_glCreateShader = (PFN_glCreateShader)wglGetProcAddress("glCreateShader");
    p_glShaderSource = (PFN_glShaderSource)wglGetProcAddress("glShaderSource");
    p_glCompileShader = (PFN_glCompileShader)wglGetProcAddress("glCompileShader");
    p_glGetShaderiv = (PFN_glGetShaderiv)wglGetProcAddress("glGetShaderiv");
    p_glDeleteShader = (PFN_glDeleteShader)wglGetProcAddress("glDeleteShader");
    p_glCreateProgram = (PFN_glCreateProgram)wglGetProcAddress("glCreateProgram");
    p_glAttachShader = (PFN_glAttachShader)wglGetProcAddress("glAttachShader");
    p_glLinkProgram = (PFN_glLinkProgram)wglGetProcAddress("glLinkProgram");
    p_glGetProgramiv = (PFN_glGetProgramiv)wglGetProcAddress("glGetProgramiv");
    p_glUseProgram = (PFN_glUseProgram)wglGetProcAddress("glUseProgram");
    p_glDeleteProgram = (PFN_glDeleteProgram)wglGetProcAddress("glDeleteProgram");
    p_glGenBuffers = (PFN_glGenBuffers)wglGetProcAddress("glGenBuffers");
    p_glBindBuffer = (PFN_glBindBuffer)wglGetProcAddress("glBindBuffer");
    p_glBufferData = (PFN_glBufferData)wglGetProcAddress("glBufferData");
    p_glDeleteBuffers = (PFN_glDeleteBuffers)wglGetProcAddress("glDeleteBuffers");
    p_glGetUniformLocation = (PFN_glGetUniformLocation)wglGetProcAddress("glGetUniformLocation");
    p_glUniform1f = (PFN_glUniform1f)wglGetProcAddress("glUniform1f");
    if (p_glCreateShader && p_glCreateProgram && p_glGenBuffers && p_glUseProgram) {
        g_gl3_loaded = 1;
        return 1;
    }
    return 0;
#else
    return 0;
#endif
}

static GLuint marrow_compile_one(GLenum kind, const uint8_t* src, size_t len) {
    if (!g_gl3_loaded || src == NULL || len == 0) return 0u;
    char* buf = (char*)malloc(len + 1);
    if (buf == NULL) return 0u;
    memcpy(buf, src, len);
    buf[len] = '\0';
    GLuint sh = p_glCreateShader(kind);
    if (sh == 0u) {
        free(buf);
        return 0u;
    }
    const GLchar* cstr = buf;
    p_glShaderSource(sh, 1, &cstr, NULL);
    p_glCompileShader(sh);
    free(buf);
    GLint ok = 0;
    p_glGetShaderiv(sh, GL_COMPILE_STATUS, &ok);
    if (!ok) {
        p_glDeleteShader(sh);
        return 0u;
    }
    return sh;
}

uint32_t marrow_gl3_compile_program(
    const uint8_t* vs_src, size_t vs_len,
    const uint8_t* fs_src, size_t fs_len
) {
    if (!g_gl3_loaded && !marrow_gl3_init()) return 0u;
    GLuint vs = marrow_compile_one(GL_VERTEX_SHADER, vs_src, vs_len);
    if (vs == 0u) return 0u;
    GLuint fs = marrow_compile_one(GL_FRAGMENT_SHADER, fs_src, fs_len);
    if (fs == 0u) {
        p_glDeleteShader(vs);
        return 0u;
    }
    GLuint prog = p_glCreateProgram();
    if (prog == 0u) {
        p_glDeleteShader(vs);
        p_glDeleteShader(fs);
        return 0u;
    }
    p_glAttachShader(prog, vs);
    p_glAttachShader(prog, fs);
    p_glLinkProgram(prog);
    p_glDeleteShader(vs);
    p_glDeleteShader(fs);
    GLint linked = 0;
    p_glGetProgramiv(prog, GL_LINK_STATUS, &linked);
    if (!linked) {
        p_glDeleteProgram(prog);
        return 0u;
    }
    return (uint32_t)prog;
}

void marrow_gl3_use_program(uint32_t prog) {
    if (g_gl3_loaded && p_glUseProgram) {
        p_glUseProgram((GLuint)prog);
    }
}

void marrow_gl3_delete_program(uint32_t prog) {
    if (g_gl3_loaded && p_glDeleteProgram && prog != 0u) {
        p_glDeleteProgram((GLuint)prog);
    }
}

uint32_t marrow_gl3_create_vbo(const float* data, size_t float_count) {
    if (!g_gl3_loaded || data == NULL || float_count == 0) return 0u;
    GLuint vbo = 0u;
    p_glGenBuffers(1, &vbo);
    if (vbo == 0u) return 0u;
    p_glBindBuffer(GL_ARRAY_BUFFER, vbo);
    p_glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)(float_count * sizeof(float)), data, GL_STATIC_DRAW);
    p_glBindBuffer(GL_ARRAY_BUFFER, 0u);
    return (uint32_t)vbo;
}

void marrow_gl3_delete_vbo(uint32_t vbo) {
    if (g_gl3_loaded && p_glDeleteBuffers && vbo != 0u) {
        GLuint id = (GLuint)vbo;
        p_glDeleteBuffers(1, &id);
    }
}

void marrow_gl3_set_uniform_1f(uint32_t prog, const uint8_t* name, size_t len, float val) {
    if (!g_gl3_loaded || !p_glGetUniformLocation || !p_glUniform1f || prog == 0u || name == NULL || len == 0) {
        return;
    }
    char nbuf[128];
    if (len >= sizeof(nbuf)) len = sizeof(nbuf) - 1;
    memcpy(nbuf, name, len);
    nbuf[len] = '\0';
    GLint loc = p_glGetUniformLocation((GLuint)prog, nbuf);
    if (loc >= 0) {
        p_glUniform1f(loc, val);
    }
}
