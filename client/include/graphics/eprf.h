#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define EPRF_MAX_STR 256

typedef struct {
    char prefabShortName[EPRF_MAX_STR];      // Short name for the prefab/entity
    char spriteFilename[EPRF_MAX_STR];      // Path to .eimg file (may be empty)
    int initialSpriteFrame;                 // Subframe index to start on
    char animationController[EPRF_MAX_STR]; // Path to .ectrl file (may be empty)
    float renderBlockSize[3];               // 3 floats: block size
    float renderImageOffset[2];             // 2 floats: image offset
    int playerSelectable;                   // 1 if selectable, 0 otherwise
    int isStatic;                           // 1 if static, 0 otherwise
    float localBounds[4];                   // 4 floats: collision bounds
    int colliderOffset[2];                  // 2 ints: collider offset
    float movementSpeed;                    // Movement speed
    int collisionActive;                    // 1 if collision is active, 0 otherwise
} Eprf;

Eprf* eprf_load(const char* path);
void eprf_free(Eprf* eprf);

#ifdef __cplusplus
}
#endif 