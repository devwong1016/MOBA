#pragma once

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    int num_paths;
    char** eanim_paths; // Array of .eanim file paths
} Banim;

Banim* banim_load(const char* path);
void banim_free(Banim* banim);

typedef struct {
    int num_paths;
    char** eimg_paths; // Array of .eimg file paths
} Bimg;

Bimg* bimg_load(const char* path);
void bimg_free(Bimg* bimg);

#ifdef __cplusplus
}
#endif 