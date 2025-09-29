#include "ui/skillbar.h"
#include "graphics/renderer_2d.h"
#include <stdlib.h>

static void skillbar_draw(UIElement* elem) {
    UISkillBar* bar = (UISkillBar*)elem->data;
    float spacing = 10.0f;
    float icon_w = (elem->width - (bar->num_skills - 1) * spacing) / bar->num_skills;
    float x = elem->x;
    float y = elem->y;
    for (int i = 0; i < bar->num_skills; ++i) {
        renderer2d_draw_texture(x, y, icon_w, elem->height, bar->skills[i], 1.0f);
        if (bar->cooldowns && bar->cooldowns[i] > 0 && bar->max_cooldowns && bar->max_cooldowns[i] > 0) {
            float ratio = (float)bar->cooldowns[i] / bar->max_cooldowns[i];
            renderer2d_draw_quad(x, y, icon_w, elem->height * ratio, 0, 0, 0, 0.5f);
        }
        x += icon_w + spacing;
        y -= spacing*6;
    }
}

UIElement* ui_skillbar_create(float x, float y, float w, float h, Texture** skills, int num_skills) {
    UIElement* elem = malloc(sizeof(UIElement));
    UISkillBar* bar = malloc(sizeof(UISkillBar));
    bar->skills = skills;
    bar->num_skills = num_skills;
    bar->cooldowns = calloc(num_skills, sizeof(int));
    bar->max_cooldowns = calloc(num_skills, sizeof(int));
    elem->type = UI_SKILLBAR;
    elem->x = x; elem->y = y; elem->width = w; elem->height = h;
    elem->visible = 1;
    elem->draw = skillbar_draw;
    elem->handle_input = NULL;
    elem->data = bar;
    elem->next = NULL;
    return elem;
}

void ui_skillbar_set_cooldown(UIElement* elem, int skill_idx, int cooldown, int max_cooldown) {
    if (!elem || elem->type != UI_SKILLBAR) return;
    UISkillBar* bar = (UISkillBar*)elem->data;
    if (skill_idx < 0 || skill_idx >= bar->num_skills) return;
    bar->cooldowns[skill_idx] = cooldown;
    bar->max_cooldowns[skill_idx] = max_cooldown;
} 