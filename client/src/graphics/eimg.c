#include "graphics/eimg.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Eimg* eimg_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;

    Eimg* eimg = malloc(sizeof(Eimg));
    if (!eimg) { fclose(f); return NULL; }

    // Read image path
    if (!fgets(eimg->image_path, sizeof(eimg->image_path), f)) { free(eimg); fclose(f); return NULL; }
    // Remove newline
    size_t len = strlen(eimg->image_path);
    if (len > 0 && eimg->image_path[len-1] == '\n') eimg->image_path[len-1] = '\0';

    // Read start_frame and num_frames
    if (fscanf(f, "%d %d\n", &eimg->start_frame, &eimg->num_frames) != 2) { free(eimg); fclose(f); return NULL; }

    // Allocate frames
    eimg->frames = malloc(sizeof(EimgFrame) * eimg->num_frames);
    if (!eimg->frames) { free(eimg); fclose(f); return NULL; }

    // Read each frame
    for (int i = 0; i < eimg->num_frames; ++i) {
        int x, y, w, h;
        if (fscanf(f, "%d %d %d %d", &x, &y, &w, &h) != 4) break;
        eimg->frames[i] = (EimgFrame){x, y, w, h};
        // Skip to end of line (ignore comments)
        int c;
        while ((c = fgetc(f)) != '\n' && c != EOF);
    }

    fclose(f);
    return eimg;
}

void eimg_free(Eimg* eimg) {
    if (eimg) {
        free(eimg->frames);
        free(eimg);
    }
} 