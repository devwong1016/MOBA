#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <GLFW/glfw3.h>
#include "graphics/renderer_2d.h"
#include "graphics/texture.h"
#include "graphics/font.h"
#include "game_map.h" // Use modular API
#include "ui/ui_manager.h"
#include "ui/ui_element.h"
#include "ui/button.h"
#include "ui/joystick.h"
#include "ui/healthbar.h"
#include "ui/skillbar.h"
#include "ui/minimap.h"
#include "ui/tooltip.h"
#include "ui/particle.h"
#include "ui/theme.h"
#include "game/hero.h"
#include "game/enemy.h"
#include "core/assets.h"
#include "input/input.h"

#define MAX_HEROES 8
GameMap map;
Hero heroes[MAX_HEROES];
int num_heroes = 2;
int show_iso_grid = 1;

Enemy enemies[ENEMY_MAX];
int num_enemies = 1;

extern int use_isometric;
extern int show_iso_grid;
extern int hero_can_move_to(float x, float y, float w, float h);
extern void screen_to_iso_world(double mx, double my, float* wx, float* wy);

void tooltip_drawer(UIElement* e, void* userdata) {
    TooltipContext* ctx = (TooltipContext*)userdata;
    if (e && e->tooltip && ctx->mx >= e->x && ctx->mx <= e->x + e->width &&
        ctx->my >= e->y && ctx->my <= e->y + e->height) {
        renderer2d_draw_tooltip(e->tooltip, (float)ctx->mx + 16, (float)ctx->my + 16, ctx->font);
    }
}

// Dummy callback for button
void on_skill_press() { printf("Skill button pressed!\n"); ui_particle_spawn(1200, 650, 1,1,0,1); }

BitmapFont* font = NULL; // Global font pointer for game_map UI

#define HERO_MAX_STATES 5
#define HERO_MAX_FRAMES 8
Texture* hero_frames[HERO_MAX_STATES][HERO_MAX_FRAMES];

int main() {
    if (!glfwInit()) return -1;
    GLFWwindow* win = glfwCreateWindow(1280, 720, "Legends of the Arena", NULL, NULL);
    if (!win) return -1;
    glfwMakeContextCurrent(win);

    renderer2d_init(1280, 720);
    // ui_manager_init(); // Not needed for new system

    // Load font for game_map UI
    font = font_load("client/assets/ui/fonts/font_bitmap.png", 16, 16);

    game_map_init(&map);
    // Load hero animation frames for each state (idle, walk, attack, hurt, die)
    const char* state_names[] = {"idle", "walk", "attack", "hurt", "die"};
    for (int s = 0; s < HERO_MAX_STATES; ++s) {
        int frames_loaded = 0;
        for (int f = 0; f < 4; ++f) {
            char path[128];
            if (f == 0) {
                snprintf(path, sizeof(path), "client/assets/arena/character-soldier_%s.png", state_names[s]);
            } else {
                snprintf(path, sizeof(path), "client/assets/arena/character-soldier_%s%d.png", state_names[s], f+1);
            }
            Texture* tex = texture_load(path);
            if (!tex && f > 0) tex = hero_frames[s][0]; // fallback to first frame of state
            if (!tex && f == 0) tex = texture_load("client/assets/arena/character-soldier.png"); // fallback to default
            hero_frames[s][f] = tex;
            if (tex) ++frames_loaded;
        }
        // Assign to hero 0
        for (int f = 0; f < HERO_MAX_FRAMES; ++f) {
            heroes[0].frames[s][f] = hero_frames[s][f];
        }
        heroes[0].num_frames[s] = frames_loaded > 0 ? frames_loaded : 1;
    }
    // Example: initialize hero 0
    heroes[0].x = 200;
    heroes[0].y = 200;
    heroes[0].vx = 0; heroes[0].vy = 0;
    heroes[0].tile_x = (int)(heroes[0].x / TILE_SIZE);
    heroes[0].tile_y = (int)(heroes[0].y / TILE_SIZE);
    heroes[0].health = 1.0f;
    heroes[0].respawn_timer = 0;
    heroes[0].sprite_id = 0;
    heroes[0].has_shadow = true;
    // Animation
    for (int s = 0; s < HERO_MAX_STATES; ++s) {
        heroes[0].num_frames[s] = heroes[0].num_frames[s];
        for (int f = 0; f < HERO_MAX_FRAMES; ++f) {
            heroes[0].frames[s][f] = hero_frames[s][f];
        }
    }
    heroes[0].animation_state = HERO_ANIM_IDLE;
    heroes[0].current_frame = 0;
    heroes[0].frame_timer = 0;
    heroes[0].frame_duration = 0.15f;
    // QWER abilities: Dash, Heal, Attack, Ultimate
    heroes[0].abilities[0] = (HeroAbility){1, 0, 2.0f, 0}; // Q: Dash
    heroes[0].abilities[1] = (HeroAbility){2, 0, 4.0f, 0}; // W: Heal
    heroes[0].abilities[2] = (HeroAbility){3, 0, 1.0f, 0}; // E: Attack
    heroes[0].abilities[3] = (HeroAbility){4, 0, 8.0f, 0}; // R: Ultimate
    // Optionally, add name/team if you add those fields
    // strcpy(heroes[0].name, "Player");
    // heroes[0].team = 1;
    // Example: initialize heroes
    for (int i = 0; i < num_heroes; ++i) {
        heroes[i].x = 100 + i * 100;
        heroes[i].y = 100 + i * 100;
        heroes[i].vx = 0; heroes[i].vy = 0;
        heroes[i].tile_x = (int)(heroes[i].x / TILE_SIZE);
        heroes[i].tile_y = (int)(heroes[i].y / TILE_SIZE);
        heroes[i].has_shadow = true;
        heroes[i].sprite_id = 0;
        // Animation: copy all states/frames from hero 0
        for (int s = 0; s < HERO_MAX_STATES; ++s) {
            heroes[i].num_frames[s] = heroes[0].num_frames[s];
            for (int f = 0; f < HERO_MAX_FRAMES; ++f) {
                heroes[i].frames[s][f] = heroes[0].frames[s][f];
            }
        }
        heroes[i].current_frame = 0;
        heroes[i].frame_timer = 0;
        heroes[i].frame_duration = 0.15f;
        heroes[i].animation_state = HERO_ANIM_IDLE;
        // Health
        heroes[i].health = 1.0f;
        heroes[i].respawn_timer = 0;
    }

    // Initialize one enemy
    enemy_init(&enemies[0], 400, 400);
    enemies[0].frames[0] = texture_load("client/assets/arena/character-soldier_enemy.png");
    enemies[0].num_frames = 1;

    // Load map background texture
    Texture* map_bg = texture_load("client/assets/arena/main_map_bg.png");
    game_map_set_bg_texture(map_bg);

    // --- UI Elements ---
    ui_manager_init();
    ui_manager_set_state(UI_STATE_INGAME);
    // Minimap
    UIElement* minimap_elem = ui_minimap_create(20, 20, 160, 160, map_bg);
    ui_manager_add(minimap_elem);
    // Joystick
    Texture* joy_base = texture_load("client/assets/ui/buttons/joystick_base.png");
    Texture* joy_knob = texture_load("client/assets/ui/buttons/joystick_knob.png");
    UIElement* joystick_elem = ui_joystick_create(100, 600, 64, joy_base, joy_knob);
    ui_manager_add(joystick_elem);
    // Healthbar
    UIElement* healthbar_elem = ui_healthbar_create(500, 20, 300, 24, 1.0f, 0.2f, 0.8f, 0.2f);
    ui_manager_add(healthbar_elem);
    // Skillbar
    Texture* skill_icons[3] = {
        texture_load("client/assets/ui/skillbar/skill1.png"),
        texture_load("client/assets/ui/skillbar/skill2.png"),
        texture_load("client/assets/ui/skillbar/skill3.png")
    };
    UIElement* skillbar_elem = ui_skillbar_create(400, 650, 320, 48, skill_icons, 3);
    ui_manager_add(skillbar_elem);
    // Attack button
    Texture* atk_normal = texture_load("client/assets/ui/buttons/attack_normal.png");
    Texture* atk_pressed = texture_load("client/assets/ui/buttons/attack_pressed.png");
    UIElement* attack_btn = ui_button_create(1150, 600, 64, 64, atk_normal, atk_pressed, on_skill_press);
    ui_manager_add(attack_btn);

    // Main loop
    double last_time = glfwGetTime();
    assets_init();
    input_init(win);
    while (!glfwWindowShouldClose(win)) {
        double now = glfwGetTime();
        float dt = (float)(now - last_time);
        last_time = now;

        input_update();

        // Keyboard movement for hero 0
        heroes[0].vx = 0; heroes[0].vy = 0;
        float speed = 140.0f;
        if (glfwGetKey(win, GLFW_KEY_UP) == GLFW_PRESS) heroes[0].vy -= speed;
        if (glfwGetKey(win, GLFW_KEY_DOWN) == GLFW_PRESS) heroes[0].vy += speed;
        if (glfwGetKey(win, GLFW_KEY_LEFT) == GLFW_PRESS) heroes[0].vx -= speed;
        if (glfwGetKey(win, GLFW_KEY_RIGHT) == GLFW_PRESS) heroes[0].vx += speed;
        hero_update(&heroes[0], &map, dt);

        // Remove hero 1 movement and input logic
        // (No code for heroes[1] movement or ability input)

        // QWER ability casting for hero 0
        static int q_down = 0, w_down = 0, e_down = 0, r_down = 0;
        if (glfwGetKey(win, GLFW_KEY_Q) == GLFW_PRESS) {
            if (!q_down) { hero_trigger_ability(&heroes[0], 0); q_down = 1; }
        } else { q_down = 0; }
        if (glfwGetKey(win, GLFW_KEY_W) == GLFW_PRESS) {
            if (!w_down) { hero_trigger_ability(&heroes[0], 1); w_down = 1; }
        } else { w_down = 0; }
        if (glfwGetKey(win, GLFW_KEY_E) == GLFW_PRESS) {
            if (!e_down) { hero_trigger_ability(&heroes[0], 2); e_down = 1; }
        } else { e_down = 0; }
        if (glfwGetKey(win, GLFW_KEY_R) == GLFW_PRESS) {
            if (!r_down) { hero_trigger_ability(&heroes[0], 3); r_down = 1; }
        } else { r_down = 0; }

        // Modular update: update all game logic (heroes, enemies, camera, etc.)
        game_map_update(&map, heroes, num_heroes, enemies, num_enemies, dt);
        
        renderer2d_begin();
        // Modular render: render map, heroes, enemies, UI, etc.
        game_map_render(&map, heroes, num_heroes, enemies, num_enemies, show_iso_grid);
        // --- UI on top ---
        ui_manager_draw();
        // Optionally, draw any custom UI elements not managed by the UI manager here:
        // e.g. skillbar_draw(), minimap_draw(), healthbar_draw(), scoreboard_draw(), notification_draw(), chatbox_draw(), joystick_draw(), etc.
        // (Assuming you have created and stored pointers to these UI elements, call their draw functions if needed)
        // Example:
        // if (skillbar_elem && skillbar_elem->draw) skillbar_elem->draw(skillbar_elem);
        // if (minimap_elem && minimap_elem->draw) minimap_elem->draw(minimap_elem);
        // ... repeat for other UI elements ...
        renderer2d_end();
        glfwSwapBuffers(win);
        glfwPollEvents();
    }
    assets_shutdown();
    renderer2d_shutdown();
    glfwDestroyWindow(win);
    glfwTerminate();
    return 0;
}
