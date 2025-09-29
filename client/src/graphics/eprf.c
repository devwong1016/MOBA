#include "graphics/eprf.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// Helper function to trim whitespace from strings
static void trim(char* s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || isspace(s[len-1]))) s[--len] = '\0';
    char* start = s;
    while (*start && isspace(*start)) ++start;
    if (start != s) memmove(s, start, strlen(start)+1);
}

// Helper function to get string value with default
static const char* get_string_value(const char* key, const char* value, const char* default_val) {
    return (value && strlen(value) > 0) ? value : default_val;
}

// Helper function to get integer value with default
static int get_int_value(const char* value, int default_val) {
    if (!value || strlen(value) == 0) return default_val;
    return atoi(value);
}

// Helper function to get float value with default
static float get_float_value(const char* value, float default_val) {
    if (!value || strlen(value) == 0) return default_val;
    return atof(value);
}

// Helper function to get boolean value with default
static int get_bool_value(const char* value, int default_val) {
    if (!value || strlen(value) == 0) return default_val;
    return atoi(value);
}

// Helper function to parse Vec2 (2 floats)
static int parse_vec2(const char* value, float* result, float default_x, float default_y) {
    if (!value || strlen(value) == 0) {
        result[0] = default_x;
        result[1] = default_y;
        return 0;
    }
    return sscanf(value, "%f %f", &result[0], &result[1]);
}

// Helper function to parse Vec3 (3 floats)
static int parse_vec3(const char* value, float* result, float default_x, float default_y, float default_z) {
    if (!value || strlen(value) == 0) {
        result[0] = default_x;
        result[1] = default_y;
        result[2] = default_z;
        return 0;
    }
    return sscanf(value, "%f %f %f", &result[0], &result[1], &result[2]);
}

// Helper function to parse Vec4 (4 floats)
static int parse_vec4(const char* value, float* result, float default_x, float default_y, float default_z, float default_w) {
    if (!value || strlen(value) == 0) {
        result[0] = default_x;
        result[1] = default_y;
        result[2] = default_z;
        result[3] = default_w;
        return 0;
    }
    return sscanf(value, "%f %f %f %f", &result[0], &result[1], &result[2], &result[3]);
}

// Helper function to parse Vec2Int (2 integers)
static int parse_vec2int(const char* value, int* result, int default_x, int default_y) {
    if (!value || strlen(value) == 0) {
        result[0] = default_x;
        result[1] = default_y;
        return 0;
    }
    return sscanf(value, "%d %d", &result[0], &result[1]);
}

// Main loading function with structured approach
Eprf* eprf_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;
    
    Eprf* e = calloc(1, sizeof(Eprf));
    if (!e) { 
        fclose(f); 
        return NULL; 
    }
    
    // Initialize with default values
    strcpy(e->prefabShortName, "");
    strcpy(e->spriteFilename, "");
    e->initialSpriteFrame = 0;
    strcpy(e->animationController, "");
    e->renderBlockSize[0] = e->renderBlockSize[1] = e->renderBlockSize[2] = 0.0f;
    e->renderImageOffset[0] = e->renderImageOffset[1] = 0.0f;
    e->playerSelectable = 0;
    e->isStatic = 1;
    e->localBounds[0] = e->localBounds[1] = 1.0f;
    e->localBounds[2] = e->localBounds[3] = 0.0f;
    e->colliderOffset[0] = e->colliderOffset[1] = 0;
    e->movementSpeed = 0.0f;
    e->collisionActive = 0;
    
    char line[512];
    while (fgets(line, sizeof(line), f)) {
        trim(line);
        if (line[0] == '\0' || line[0] == '#') continue;
        
        char* colon = strchr(line, ':');
        if (!colon) continue;
        *colon = '\0';
        char* key = line;
        char* value = colon + 1;
        trim(key); 
        trim(value);
        
        // Parse using structured approach similar to spawnArgs pattern
        if (strcmp(key, "prefabShortName") == 0) {
            strncpy(e->prefabShortName, get_string_value(key, value, ""), EPRF_MAX_STR);
        } else if (strcmp(key, "spriteFilename") == 0) {
            strncpy(e->spriteFilename, get_string_value(key, value, ""), EPRF_MAX_STR);
        } else if (strcmp(key, "initialSpriteFrame") == 0) {
            e->initialSpriteFrame = get_int_value(value, 0);
        } else if (strcmp(key, "animationController") == 0) {
            strncpy(e->animationController, get_string_value(key, value, ""), EPRF_MAX_STR);
        } else if (strcmp(key, "renderBlockSize") == 0) {
            parse_vec3(value, e->renderBlockSize, 0.0f, 0.0f, 0.0f);
        } else if (strcmp(key, "renderImageOffset") == 0) {
            parse_vec2(value, e->renderImageOffset, 0.0f, 0.0f);
        } else if (strcmp(key, "playerSelectable") == 0) {
            e->playerSelectable = get_bool_value(value, 0);
        } else if (strcmp(key, "isStatic") == 0) {
            e->isStatic = get_bool_value(value, 1);
        } else if (strcmp(key, "localBounds") == 0) {
            parse_vec4(value, e->localBounds, 1.0f, 1.0f, 0.0f, 0.0f);
        } else if (strcmp(key, "colliderOffset") == 0) {
            parse_vec2int(value, e->colliderOffset, 0, 0);
        } else if (strcmp(key, "movementSpeed") == 0) {
            e->movementSpeed = get_float_value(value, 0.0f);
        } else if (strcmp(key, "collisionActive") == 0) {
            e->collisionActive = get_bool_value(value, 0);
        }
    }
    
    fclose(f);
    return e;
}

void eprf_free(Eprf* e) {
    if (e) free(e);
} 