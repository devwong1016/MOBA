#pragma once
#include "eimg.h"

#ifdef __cplusplus
extern "C" {
#endif



typedef struct {
    unsigned int id;
    int width, height;
    // .eimg support
    int num_frames;         // Number of frames (0 if not .eimg)
    EimgFrame* frames;      // Frame data (NULL if not .eimg)
} Texture;

Texture* texture_load(const char* path);
void texture_free(Texture* tex);

#ifdef __cplusplus
}
#endif 