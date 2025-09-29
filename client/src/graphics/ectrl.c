#include "graphics/ectrl.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>

// Helper: trim whitespace in-place
static void trim(char* s) {
    size_t len = strlen(s);
    while (len > 0 && (s[len-1] == '\n' || s[len-1] == '\r' || isspace(s[len-1]))) s[--len] = '\0';
    char* start = s;
    while (*start && isspace(*start)) ++start;
    if (start != s) memmove(s, start, strlen(start)+1);
}

// Helper: grow array
#define GROW_ARRAY(type, arr, count, cap) \
    do { \
        if ((count) >= (cap)) { \
            (cap) = (cap) ? (cap)*2 : 8; \
            (arr) = realloc((arr), sizeof(type)*(cap)); \
        } \
    } while(0)

// Helper: verify read operation
static int verify_read(FILE* f) {
    return !ferror(f) && !feof(f);
}

// Helper: read line with verification
static int read_line(FILE* f, char* buffer, size_t size) {
    if (!fgets(buffer, size, f)) return 0;
    trim(buffer);
    return verify_read(f);
}

// Helper: skip to next '{' and newline
static int skip_to_block_start(FILE* f) {
    int c;
    while ((c = fgetc(f)) != EOF && c != '{');
    if (c == '{') {
        while ((c = fgetc(f)) != EOF && c != '\n');
        return verify_read(f);
    }
    return 0;
}

// Helper: skip to next '}'
static int skip_to_block_end(FILE* f) {
    int c;
    while ((c = fgetc(f)) != EOF && c != '}');
    return verify_read(f);
}

// Helper: read parameter type and name
static int read_parameter_info(FILE* f, char* type, char* name) {
    char buffer[512];
    if (!read_line(f, buffer, sizeof(buffer))) return 0;
    
    char* space = strchr(buffer, ' ');
    if (!space) return 0;
    *space = '\0';
    strncpy(type, buffer, 8);
    strncpy(name, space + 1, ECTRL_MAX_PARAM_NAME);
    trim(name);
    return 1;
}

// Helper: read parameter value based on type
static int read_parameter_value(FILE* f, const char* type, float* value) {
    if (strcmp(type, "int") == 0) {
        int int_val;
        if (fscanf(f, "%d", &int_val) != 1) return 0;
        *value = (float)int_val;
    } else if (strcmp(type, "float") == 0) {
        if (fscanf(f, "%f", value) != 1) return 0;
    } else if (strcmp(type, "bool") == 0) {
        int bool_val;
        if (fscanf(f, "%d", &bool_val) != 1) return 0;
        *value = (float)bool_val;
    } else if (strcmp(type, "trigger") == 0) {
        int trigger_val;
        if (fscanf(f, "%d", &trigger_val) != 1) return 0;
        *value = (float)trigger_val;
    } else {
        return 0;
    }
    
    // Skip to end of line
    int c;
    while ((c = fgetc(f)) != EOF && c != '\n');
    return verify_read(f);
}

// Load state enum for parsing state machine
typedef enum {
    LOAD_STATE_CONTROLLER_PARAMETERS,
    LOAD_STATE_ANIMATION_STATES,
    LOAD_STATE_BLEND_STATES,
    LOAD_STATE_STATE_TRANSITIONS,
    LOAD_STATE_FINISHED
} LoadState;

// Main loading function with structured approach
Ectrl* ectrl_load(const char* path) {
    FILE* f = fopen(path, "r");
    if (!f) return NULL;
    
    Ectrl* e = calloc(1, sizeof(Ectrl));
    if (!e) { 
        fclose(f); 
        return NULL; 
    }
    
    // Initialize with default values
    memset(e->bimg_path, 0, sizeof(e->bimg_path));
    memset(e->banim_path, 0, sizeof(e->banim_path));
    memset(e->initial_state, 0, sizeof(e->initial_state));
    memset(e->config, 0, sizeof(e->config));
    e->num_params = 0;
    e->params_capacity = 0;
    e->params = NULL;
    e->num_blend_states = 0;
    e->blend_states_capacity = 0;
    e->blend_states = NULL;
    e->num_transitions = 0;
    e->transitions_capacity = 0;
    e->transitions = NULL;
    
    char line[512];
    
    // Read header information
    if (!read_line(f, e->bimg_path, sizeof(e->bimg_path))) {
        ectrl_free(e);
        fclose(f);
        return NULL;
    }
    
    if (!read_line(f, e->banim_path, sizeof(e->banim_path))) {
        ectrl_free(e);
        fclose(f);
        return NULL;
    }
    
    if (!read_line(f, e->initial_state, sizeof(e->initial_state))) {
        ectrl_free(e);
        fclose(f);
        return NULL;
    }
    
    // Read configuration line
    if (!read_line(f, line, sizeof(line))) {
        ectrl_free(e);
        fclose(f);
        return NULL;
    }
    
    if (sscanf(line, "%d %d %d %d %d %d", 
               &e->config[0], &e->config[1], &e->config[2], 
               &e->config[3], &e->config[4], &e->config[5]) != 6) {
        ectrl_free(e);
        fclose(f);
        return NULL;
    }
    
    // Parse sections using state machine approach
    LoadState load_state = LOAD_STATE_CONTROLLER_PARAMETERS;
    int default_float_name_hash = 0;
    int first_float_name_hash_saved = 0;
    
    while (!feof(f) && load_state != LOAD_STATE_FINISHED) {
        if (!skip_to_block_start(f)) {
            ectrl_free(e);
            fclose(f);
            return NULL;
        }
        
        switch (load_state) {
            case LOAD_STATE_CONTROLLER_PARAMETERS: {
                // Parse controller parameters
                while (1) {
                    int c = fgetc(f);
                    if (c == '}') break;
                    if (c == EOF) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                    ungetc(c, f);
                    
                    char type[8], name[ECTRL_MAX_PARAM_NAME];
                    if (!read_parameter_info(f, type, name)) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                    
                    float default_value = 0.0f;
                    if (!read_parameter_value(f, type, &default_value)) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                    
                    GROW_ARRAY(EctrlParameter, e->params, e->num_params, e->params_capacity);
                    EctrlParameter* p = &e->params[e->num_params++];
                    strncpy(p->type, type, sizeof(p->type));
                    strncpy(p->name, name, sizeof(p->name));
                    p->default_value = default_value;
                    
                    // Save first float parameter hash for blend state defaults
                    if (strcmp(type, "float") == 0 && !first_float_name_hash_saved) {
                        first_float_name_hash_saved = 1;
                        default_float_name_hash = e->num_params - 1; // Simple hash for now
                    }
                }
                load_state = LOAD_STATE_ANIMATION_STATES;
                break;
            }
            
            case LOAD_STATE_ANIMATION_STATES: {
                // Skip animation states for now (as in original)
                while (1) {
                    int c = fgetc(f);
                    if (c == '}') break;
                    if (c == EOF) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                }
                load_state = LOAD_STATE_BLEND_STATES;
                break;
            }
            
            case LOAD_STATE_BLEND_STATES: {
                // Parse blend states
                while (1) {
                    int c = fgetc(f);
                    if (c == '}') break;
                    if (c == EOF) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                    if (c == '{') {
                        GROW_ARRAY(EctrlBlendState, e->blend_states, e->num_blend_states, e->blend_states_capacity);
                        EctrlBlendState* bs = &e->blend_states[e->num_blend_states++];
                        memset(bs, 0, sizeof(*bs));
                        
                        // Read state header
                        if (!read_line(f, line, sizeof(line))) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        if (sscanf(line, "%31s %d %d", bs->state_name, &bs->num_entries, &bs->num_params) != 3) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        // Read parameter names
                        if (!read_line(f, line, sizeof(line))) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        bs->param_names = NULL;
                        bs->num_params = 0;
                        char* tok = strtok(line, " \n\r");
                        while (tok) {
                            bs->param_names = realloc(bs->param_names, sizeof(char*) * (bs->num_params + 1));
                            bs->param_names[bs->num_params] = malloc(strlen(tok) + 1);
                            strcpy(bs->param_names[bs->num_params], tok);
                            bs->num_params++;
                            tok = strtok(NULL, " \n\r");
                        }
                        
                        // Read blend entries
                        bs->entries = NULL;
                        bs->entries_capacity = 0;
                        bs->num_entries = 0;
                        
                        for (int i = 0; i < bs->num_entries; ++i) {
                            if (!read_line(f, line, sizeof(line))) {
                                ectrl_free(e);
                                fclose(f);
                                return NULL;
                            }
                            
                            GROW_ARRAY(EctrlBlendEntry, bs->entries, bs->num_entries, bs->entries_capacity);
                            char path[ECTRL_MAX_PATH];
                            float x, y;
                            if (sscanf(line, "%255s %f %f", path, &x, &y) == 3) {
                                strncpy(bs->entries[bs->num_entries].eanim_path, path, ECTRL_MAX_PATH);
                                bs->entries[bs->num_entries].x = x;
                                bs->entries[bs->num_entries].y = y;
                                bs->num_entries++;
                            }
                        }
                        
                        // Skip to end of blend state
                        if (!skip_to_block_end(f)) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                    }
                }
                load_state = LOAD_STATE_STATE_TRANSITIONS;
                break;
            }
            
            case LOAD_STATE_STATE_TRANSITIONS: {
                // Parse state transitions
                while (1) {
                    int c = fgetc(f);
                    if (c == '}') break;
                    if (c == EOF) {
                        ectrl_free(e);
                        fclose(f);
                        return NULL;
                    }
                    if (c == '{') {
                        GROW_ARRAY(EctrlTransition, e->transitions, e->num_transitions, e->transitions_capacity);
                        EctrlTransition* t = &e->transitions[e->num_transitions++];
                        memset(t, 0, sizeof(*t));
                        
                        // Read transition header
                        if (!read_line(f, line, sizeof(line))) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        if (sscanf(line, "%31s %31s %31s", t->name, t->from, t->to) != 3) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        // Read transition condition
                        if (!read_line(f, line, sizeof(line))) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        if (sscanf(line, "%7s %31s %15s %f", t->param_type, t->param_name, t->op, &t->value) != 4) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                        
                        // Skip to end of transition
                        if (!skip_to_block_end(f)) {
                            ectrl_free(e);
                            fclose(f);
                            return NULL;
                        }
                    }
                }
                load_state = LOAD_STATE_FINISHED;
                break;
            }
            
            default:
                break;
        }
    }
    
    fclose(f);
    return e;
}

void ectrl_free(Ectrl* e) {
    if (!e) return;
    
    if (e->params) free(e->params);
    
    if (e->blend_states) {
        for (int i = 0; i < e->num_blend_states; ++i) {
            EctrlBlendState* bs = &e->blend_states[i];
            if (bs->entries) free(bs->entries);
            if (bs->param_names) {
                for (int j = 0; j < bs->num_params; ++j) {
                    free(bs->param_names[j]);
                }
                free(bs->param_names);
            }
        }
        free(e->blend_states);
    }
    
    if (e->transitions) free(e->transitions);
    free(e);
} 