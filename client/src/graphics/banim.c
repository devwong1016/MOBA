#include "graphics/banim.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PATHS 256
#define MAX_PATH_LEN 512

Banim* banim_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;
    Banim* banim = malloc(sizeof(Banim));
    if (!banim) { fclose(f); return NULL; }
    banim->eanim_paths = malloc(sizeof(char*) * MAX_PATHS);
    banim->num_paths = 0;
    char line[MAX_PATH_LEN];
    while (fgets(line, sizeof(line), f) && banim->num_paths < MAX_PATHS) {
        size_t len = strlen(line);
        while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r')) line[--len] = '\0';
        if (len == 0) continue;
        banim->eanim_paths[banim->num_paths] = malloc(len + 1);
        strcpy(banim->eanim_paths[banim->num_paths], line);
        banim->num_paths++;
    }
    fclose(f);
    return banim;
}

void banim_free(Banim* banim) {
    if (banim) {
        for (int i = 0; i < banim->num_paths; ++i) free(banim->eanim_paths[i]);
        free(banim->eanim_paths);
        free(banim);
    }
}

Bimg* bimg_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;
    Bimg* bimg = malloc(sizeof(Bimg));
    if (!bimg) { fclose(f); return NULL; }
    bimg->eimg_paths = malloc(sizeof(char*) * MAX_PATHS);
    bimg->num_paths = 0;
    char line[MAX_PATH_LEN];
    while (fgets(line, sizeof(line), f) && bimg->num_paths < MAX_PATHS) {
        size_t len = strlen(line);
        while (len > 0 && (line[len-1] == '\n' || line[len-1] == '\r')) line[--len] = '\0';
        if (len == 0) continue;
        bimg->eimg_paths[bimg->num_paths] = malloc(len + 1);
        strcpy(bimg->eimg_paths[bimg->num_paths], line);
        bimg->num_paths++;
    }
    fclose(f);
    return bimg;
}

void bimg_free(Bimg* bimg) {
    if (bimg) {
        for (int i = 0; i < bimg->num_paths; ++i) free(bimg->eimg_paths[i]);
        free(bimg->eimg_paths);
        free(bimg);
    }
} 