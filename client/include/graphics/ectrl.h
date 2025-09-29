#pragma once

#ifdef __cplusplus
extern "C" {
#endif

#define ECTRL_MAX_PARAM_NAME 32
#define ECTRL_MAX_STATE_NAME 32
#define ECTRL_MAX_PATH 256

// Controller parameter (e.g., float xSpeed 0)
typedef struct {
    char name[ECTRL_MAX_PARAM_NAME];
    char type[8]; // e.g., "float"
    float default_value;
} EctrlParameter;

// Blend entry: one eanim and its blend vector
typedef struct {
    char eanim_path[ECTRL_MAX_PATH];
    float x, y;
} EctrlBlendEntry;

// Blend state: a state with multiple blend entries and parameter names
typedef struct {
    char state_name[ECTRL_MAX_STATE_NAME];
    int num_entries;
    int entries_capacity;
    EctrlBlendEntry* entries;
    int num_params;
    char** param_names; // Array of parameter name strings
} EctrlBlendState;

// State transition: from, to, condition
typedef struct {
    char name[ECTRL_MAX_STATE_NAME];
    char from[ECTRL_MAX_STATE_NAME];
    char to[ECTRL_MAX_STATE_NAME];
    char param_type[8];
    char param_name[ECTRL_MAX_PARAM_NAME];
    char op[16];
    float value;
} EctrlTransition;

// Main controller struct
typedef struct {
    char bimg_path[ECTRL_MAX_PATH];
    char banim_path[ECTRL_MAX_PATH];
    char initial_state[ECTRL_MAX_STATE_NAME];
    int config[6];
    int num_params;
    int params_capacity;
    EctrlParameter* params;
    int num_blend_states;
    int blend_states_capacity;
    EctrlBlendState* blend_states;
    int num_transitions;
    int transitions_capacity;
    EctrlTransition* transitions;
} Ectrl;

Ectrl* ectrl_load(const char* path);
void ectrl_free(Ectrl* ectrl);

#ifdef __cplusplus
}
#endif 