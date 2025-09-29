#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int x, y, w, h;
} EimgFrame;

typedef struct {
    char image_path[256];
    int start_frame;
    int num_frames;
    EimgFrame* frames;
} Eimg;

Eimg* eimg_load(const char* path);
void eimg_free(Eimg* eimg);

#ifdef __cplusplus
}
#endif 