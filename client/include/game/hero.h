#ifndef HERO_H
#define HERO_H

#include <stdbool.h>
#include "graphics/texture.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HERO_MAX_STATES 5
#define HERO_MAX_FRAMES 8
#define HERO_MAX_ABILITIES 4

typedef enum {
    HERO_ANIM_IDLE,
    HERO_ANIM_WALK,
    HERO_ANIM_ATTACK,
    HERO_ANIM_HURT,
    HERO_ANIM_DIE,
    HERO_ANIM_MAX
} HeroAnimState;

typedef struct {
    int type;
    float cooldown;
    float cooldown_max;
    int active;
} HeroAbility;

typedef struct {
    float x, y;
    float vx, vy;
    int tile_x, tile_y;
    float health;
    float respawn_timer;
    int sprite_id;
    bool has_shadow;
    void* frames[HERO_MAX_STATES][HERO_MAX_FRAMES];
    int num_frames[HERO_MAX_STATES];
    int animation_state;
    int current_frame;
    float frame_timer;
    float frame_duration;
    HeroAbility abilities[HERO_MAX_ABILITIES];
} Hero;

void hero_init(Hero* hero, float x, float y);
void hero_update(Hero* hero, const void* map, float dt);
void hero_update_animation(Hero* hero, float dt);
void hero_take_damage(Hero* hero, float amount);
void hero_heal(Hero* hero, float amount);
void hero_trigger_ability(Hero* hero, int slot);

#ifdef __cplusplus
}
#endif

#endif // HERO_H 