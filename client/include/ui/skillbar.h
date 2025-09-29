#pragma once
#include "ui/ui_element.h"
#include "graphics/texture.h"

typedef struct {
    Texture** skills;
    int num_skills;
    int* cooldowns;
    int* max_cooldowns;
} UISkillBar;

#ifdef __cplusplus
extern "C" {
#endif

UIElement* ui_skillbar_create(float x, float y, float w, float h, Texture** skills, int num_skills);
void ui_skillbar_set_cooldown(UIElement* elem, int skill_idx, int cooldown, int max_cooldown);

#ifdef __cplusplus
}
#endif 