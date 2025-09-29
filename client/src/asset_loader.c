#include "core/asset_loader.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dirent.h>
#include <sys/stat.h>
#endif

// --- Loader stubs (replace with real implementations) ---
#ifndef HAVE_TEXTURE_LOAD
Texture* texture_load(const char* path) {
    printf("[STUB] Loading texture: %s\n", path);
    return NULL;
}
#endif
#ifndef HAVE_ANIMATION_LOAD
Animation* animation_load(const char* path) {
    printf("[STUB] Loading animation: %s\n", path);
    return NULL;
}
#endif
#ifndef HAVE_MAP_LOAD
GameMap* map_load(const char* path) {
    printf("[STUB] Loading map: %s\n", path);
    return NULL;
}
#endif

// --- AssetRegistry struct ---
// (Already defined in header)

static AssetRegistry* g_registry = NULL;

static int has_extension(const char* filename, const char* ext) {
    size_t len = strlen(filename);
    size_t extlen = strlen(ext);
    if (len < extlen) return 0;
#ifdef _WIN32
    return _stricmp(filename + len - extlen, ext) == 0;
#else
    return strcasecmp(filename + len - extlen, ext) == 0;
#endif
}

static void load_asset(const char* path) {
    if (!g_registry) return;
    if ((has_extension(path, ".png") || has_extension(path, ".eimg")) && g_registry->num_textures < MAX_ASSETS) {
        Texture* tex = texture_load(path);
        g_registry->textures[g_registry->num_textures] = tex;
        g_registry->texture_paths[g_registry->num_textures] = strdup(path);
        g_registry->num_textures++;
    } else if ((has_extension(path, ".eanim") || has_extension(path, ".ectrl") || has_extension(path, ".banim") || has_extension(path, ".bimg")) && g_registry->num_animations < MAX_ASSETS) {
        Animation* anim = animation_load(path);
        g_registry->animations[g_registry->num_animations] = anim;
        g_registry->animation_paths[g_registry->num_animations] = strdup(path);
        g_registry->num_animations++;
    } else if ((has_extension(path, ".emap") || has_extension(path, ".etls")) && g_registry->num_maps < MAX_ASSETS) {
        GameMap* map = map_load(path);
        g_registry->maps[g_registry->num_maps] = map;
        g_registry->map_paths[g_registry->num_maps] = strdup(path);
        g_registry->num_maps++;
    }
}

#ifdef _WIN32
static void scan_dir(const char* dir) {
    char search_path[MAX_PATH];
    snprintf(search_path, sizeof(search_path), "%s/*", dir);
    WIN32_FIND_DATAA fd;
    HANDLE hFind = FindFirstFileA(search_path, &fd);
    if (hFind == INVALID_HANDLE_VALUE) return;
    do {
        if (strcmp(fd.cFileName, ".") == 0 || strcmp(fd.cFileName, "..") == 0) continue;
        char path[MAX_PATH];
        snprintf(path, sizeof(path), "%s/%s", dir, fd.cFileName);
        if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
            scan_dir(path);
        } else {
            load_asset(path);
        }
    } while (FindNextFileA(hFind, &fd));
    FindClose(hFind);
}
#else
static void scan_dir(const char* dir) {
    DIR* d = opendir(dir);
    if (!d) return;
    struct dirent* entry;
    while ((entry = readdir(d)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) continue;
        char path[1024];
        snprintf(path, sizeof(path), "%s/%s", dir, entry->d_name);
        struct stat st;
        if (stat(path, &st) == 0 && S_ISDIR(st.st_mode)) {
            scan_dir(path);
        } else {
            load_asset(path);
        }
    }
    closedir(d);
}
#endif

AssetRegistry* asset_loader_init(const char* asset_root) {
    AssetRegistry* reg = calloc(1, sizeof(AssetRegistry));
    g_registry = reg;
    scan_dir(asset_root);
    g_registry = NULL;
    return reg;
}

void asset_loader_free(AssetRegistry* reg) {
    if (!reg) return;
    for (int i = 0; i < reg->num_textures; ++i) {
        free(reg->texture_paths[i]);
        // TODO: free Texture* if needed
    }
    for (int i = 0; i < reg->num_animations; ++i) {
        free(reg->animation_paths[i]);
        // TODO: free Animation* if needed
    }
    for (int i = 0; i < reg->num_maps; ++i) {
        free(reg->map_paths[i]);
        // TODO: free GameMap* if needed
    }
    free(reg);
}

// --- Getters ---
int asset_registry_num_textures(const AssetRegistry* reg) { return reg ? reg->num_textures : 0; }
Texture* asset_registry_get_texture(const AssetRegistry* reg, int idx) { return reg && idx >= 0 && idx < reg->num_textures ? reg->textures[idx] : NULL; }
const char* asset_registry_get_texture_path(const AssetRegistry* reg, int idx) { return reg && idx >= 0 && idx < reg->num_textures ? reg->texture_paths[idx] : NULL; }
// (Similar for animations and maps) 