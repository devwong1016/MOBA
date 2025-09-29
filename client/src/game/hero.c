#include "game/hero.h"
#include <string.h>

void hero_init(Hero* hero, float x, float y) {
    memset(hero, 0, sizeof(Hero));
    hero->x = x;
    hero->y = y;
    hero->health = 1.0f;
    hero->frame_duration = 0.15f;
    hero->has_shadow = true;
}

void hero_update(Hero* hero, const void* map, float dt) {
    // Basic movement
    hero->x += hero->vx * dt;
    hero->y += hero->vy * dt;
    // Clamp health
    if (hero->health < 0) hero->health = 0;
    if (hero->health > 1) hero->health = 1;
    // Animation
    hero_update_animation(hero, dt);
    // TODO: Add collision, ability cooldowns, respawn, etc.
}

void hero_update_animation(Hero* hero, float dt) {
    int state = hero->animation_state;
    int frames = hero->num_frames[state];
    if (frames <= 0) return;
    hero->frame_timer += dt;
    if (hero->frame_timer >= hero->frame_duration) {
        hero->frame_timer = 0;
        hero->current_frame = (hero->current_frame + 1) % frames;
    }
}

void hero_take_damage(Hero* hero, float amount) {
    hero->health -= amount;
    if (hero->health < 0) hero->health = 0;
}

void hero_heal(Hero* hero, float amount) {
    hero->health += amount;
    if (hero->health > 1) hero->health = 1;
}

void hero_trigger_ability(Hero* hero, int slot) {
    if (slot < 0 || slot >= HERO_MAX_ABILITIES) return;
    HeroAbility* ab = &hero->abilities[slot];
    if (ab->cooldown <= 0) {
        ab->active = 1;
        ab->cooldown = ab->cooldown_max;
        // TODO: Implement ability logic (dash, heal, attack, etc.)
    }
} 