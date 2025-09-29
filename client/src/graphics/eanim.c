#include "graphics/eanim.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Eanim* eanim_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;

    Eanim* anim = malloc(sizeof(Eanim));
    if (!anim) { fclose(f); return NULL; }

    // Read header
    if (fscanf(f, "%d %d %d", &anim->num_frames, &anim->fps, &anim->loop) != 3) {
        free(anim); fclose(f); return NULL;
    }
    // Skip to end of line
    int c; while ((c = fgetc(f)) != '\n' && c != EOF);

    // Read eimg path
    if (!fgets(anim->eimg_path, sizeof(anim->eimg_path), f)) { free(anim); fclose(f); return NULL; }
    // Find '{' and terminate string there
    char* brace = strchr(anim->eimg_path, '{');
    if (brace) *brace = '\0';
    // Remove trailing whitespace/newline
    size_t len = strlen(anim->eimg_path);
    while (len > 0 && (anim->eimg_path[len-1] == '\n' || anim->eimg_path[len-1] == ' ' || anim->eimg_path[len-1] == '\t'))
        anim->eimg_path[--len] = '\0';

    // Allocate frames
    anim->frames = malloc(sizeof(EanimFrame) * anim->num_frames);
    if (!anim->frames) { free(anim); fclose(f); return NULL; }

    // Read frames
    for (int i = 0; i < anim->num_frames; ++i) {
        int subframe;
        float norm_time;
        if (fscanf(f, "%d %f", &subframe, &norm_time) != 2) break;
        anim->frames[i].subframe_index = subframe;
        anim->frames[i].normalized_time = norm_time;
        // Skip to end of line
        while ((c = fgetc(f)) != '\n' && c != EOF);
    }

    fclose(f);
    return anim;
}

void eanim_free(Eanim* anim) {
    if (anim) {
        free(anim->frames);
        free(anim);
    }
} 