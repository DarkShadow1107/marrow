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
