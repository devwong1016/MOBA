#include "graphics/texture.h"
#include "graphics/eimg.h"
#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"
#include <GL/gl.h>
#include <stdlib.h>
#include <stdio.h> // For error printing
#include <string.h>

#ifndef GL_CLAMP_TO_EDGE
#define GL_CLAMP_TO_EDGE 0x812F
#endif

Texture* texture_load(const char* path) {
    if (!path) {
        fprintf(stderr, "[texture_load] Invalid path (null)\n");
        return NULL;
    }
    printf("[texture_load] Loading image: %s\n", path);
    // Check for .eimg extension
    size_t len = strlen(path);
    if (len > 5 && strcmp(path + len - 5, ".eimg") == 0) {
        // Load .eimg metadata
        Eimg* eimg = eimg_load(path);
        if (!eimg) {
            fprintf(stderr, "[texture_load] Failed to load .eimg: %s\n", path);
            return NULL;
        }
        // Load the referenced PNG
        Texture* tex = texture_load(eimg->image_path);
        if (!tex) {
            fprintf(stderr, "[texture_load] Failed to load PNG for .eimg: %s\n", eimg->image_path);
            eimg_free(eimg);
            return NULL;
        }
        // Copy frame data into Texture struct
        tex->num_frames = eimg->num_frames;
        tex->frames = malloc(sizeof(EimgFrame) * eimg->num_frames);
        if (tex->frames) {
            memcpy(tex->frames, eimg->frames, sizeof(EimgFrame) * eimg->num_frames);
        }
        else {
            tex->num_frames = 0;
        }
        eimg_free(eimg);
        return tex;
    }
    // Standard image loading
    int w, h, channels;
    stbi_set_flip_vertically_on_load(1); // Flip image vertically for OpenGL
    unsigned char* data = stbi_load(path, &w, &h, &channels, 4);
    if (!data) {
        fprintf(stderr, "[texture_load] Failed to load image: %s\nReason: %s\n", path, stbi_failure_reason());
        return NULL;
    }
    Texture* tex = malloc(sizeof(Texture));
    if (!tex) {
        fprintf(stderr, "[texture_load] Failed to allocate Texture struct.\n");
        stbi_image_free(data);
        return NULL;
    }
    glGenTextures(1, &tex->id);
    if (tex->id == 0) {
        fprintf(stderr, "[texture_load] Failed to generate OpenGL texture for: %s\n", path);
        free(tex);
        stbi_image_free(data);
        return NULL;
    }
    glBindTexture(GL_TEXTURE_2D, tex->id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    GLenum err = glGetError();
    if (err != GL_NO_ERROR) {
        fprintf(stderr, "[texture_load] OpenGL error after texture creation: 0x%X\n", err);
    }
    stbi_image_free(data);
    tex->width = w; tex->height = h;
    tex->num_frames = 0;
    tex->frames = NULL;
    return tex;
}

void texture_free(Texture* tex) {
    if (tex) {
        glDeleteTextures(1, &tex->id);
        if (tex->frames) free(tex->frames);
        free(tex);
    }
} 