#ifndef ASSET_LOADER_H
#define ASSET_LOADER_H

#include "graphics/texture.h"
// Forward declare Animation and GameMap
typedef struct Animation Animation;
typedef struct GameMap GameMap;

#define MAX_ASSETS 1024

typedef struct AssetRegistry {
    Texture* textures[MAX_ASSETS];
    char* texture_paths[MAX_ASSETS];
    int num_textures;
    Animation* animations[MAX_ASSETS];
    char* animation_paths[MAX_ASSETS];
    int num_animations;
    GameMap* maps[MAX_ASSETS];
    char* map_paths[MAX_ASSETS];
    int num_maps;
} AssetRegistry;

AssetRegistry* asset_loader_init(const char* asset_root);
void asset_loader_free(AssetRegistry* registry);

// Loader stubs (to be implemented elsewhere)
Texture* texture_load(const char* path);
Animation* animation_load(const char* path);
GameMap* map_load(const char* path);

// Getters
int asset_registry_num_textures(const AssetRegistry* reg);
Texture* asset_registry_get_texture(const AssetRegistry* reg, int idx);
const char* asset_registry_get_texture_path(const AssetRegistry* reg, int idx);
// (Similar for animations and maps)

#endif // ASSET_LOADER_H 