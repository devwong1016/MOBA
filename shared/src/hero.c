#include "g_protocol.h"

HeroStats hero_definitions[MAX_HEROES];

void init_hero_definitions() {
    // Example: Warrior
    hero_definitions[HERO_WARRIOR].base_hp = 200;
    hero_definitions[HERO_WARRIOR].base_attack = 30;
    hero_definitions[HERO_WARRIOR].base_defense = 10;
    hero_definitions[HERO_WARRIOR].base_speed = 5;
    
    // Warrior abilities
    hero_definitions[HERO_WARRIOR].abilities[ABILITY_ULTRA] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 100,
        .last_used = 0,
        .value = 100,
        .effect = {EFFECT_DAMAGE, 100, 0, 0.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_WARRIOR].abilities[ABILITY_BASIC1] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 20,
        .last_used = 0,
        .value = 30,
        .effect = {EFFECT_DAMAGE, 30, 0, 0.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_WARRIOR].abilities[ABILITY_BASIC2] = (HeroAbility){
        .type = ABILITY_HEAL,
        .cooldown = 40,
        .last_used = 0,
        .value = 20,
        .effect = {EFFECT_HEAL, 20, 0, 0.0f, 2, 0},
        .level = 1
    };
    hero_definitions[HERO_WARRIOR].abilities[ABILITY_PASSIVE] = (HeroAbility){
        .type = ABILITY_SPECIAL,
        .cooldown = 0,
        .last_used = 0,
        .value = 5,
        .effect = {EFFECT_BUFF, 5, 0, 0.0f, 2, 0},
        .level = 1
    };

    // Example: Mage
    hero_definitions[HERO_MAGE].base_hp = 120;
    hero_definitions[HERO_MAGE].base_attack = 50;
    hero_definitions[HERO_MAGE].base_defense = 3;
    hero_definitions[HERO_MAGE].base_speed = 6;
    
    // Mage abilities
    hero_definitions[HERO_MAGE].abilities[ABILITY_ULTRA] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 120,
        .last_used = 0,
        .value = 150,
        .effect = {EFFECT_AOE, 150, 0, 8.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_MAGE].abilities[ABILITY_BASIC1] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 15,
        .last_used = 0,
        .value = 40,
        .effect = {EFFECT_DAMAGE, 40, 0, 0.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_MAGE].abilities[ABILITY_BASIC2] = (HeroAbility){
        .type = ABILITY_HEAL,
        .cooldown = 50,
        .last_used = 0,
        .value = 30,
        .effect = {EFFECT_HEAL, 30, 0, 0.0f, 2, 0},
        .level = 1
    };
    hero_definitions[HERO_MAGE].abilities[ABILITY_PASSIVE] = (HeroAbility){
        .type = ABILITY_SPECIAL,
        .cooldown = 0,
        .last_used = 0,
        .value = 10,
        .effect = {EFFECT_BUFF, 10, 0, 0.0f, 2, 0},
        .level = 1
    };

    // Example: Archer
    hero_definitions[HERO_ARCHER].base_hp = 140;
    hero_definitions[HERO_ARCHER].base_attack = 35;
    hero_definitions[HERO_ARCHER].base_defense = 5;
    hero_definitions[HERO_ARCHER].base_speed = 8;
    
    // Archer abilities
    hero_definitions[HERO_ARCHER].abilities[ABILITY_ULTRA] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 90,
        .last_used = 0,
        .value = 120,
        .effect = {EFFECT_PROJECTILE, 120, 0, 0.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_ARCHER].abilities[ABILITY_BASIC1] = (HeroAbility){
        .type = ABILITY_ATTACK,
        .cooldown = 10,
        .last_used = 0,
        .value = 25,
        .effect = {EFFECT_DAMAGE, 25, 0, 0.0f, 0, 0},
        .level = 1
    };
    hero_definitions[HERO_ARCHER].abilities[ABILITY_BASIC2] = (HeroAbility){
        .type = ABILITY_DASH,
        .cooldown = 30,
        .last_used = 0,
        .value = 1,
        .effect = {EFFECT_BUFF, 1, 0, 0.0f, 2, 0},
        .level = 1
    };
    hero_definitions[HERO_ARCHER].abilities[ABILITY_PASSIVE] = (HeroAbility){
        .type = ABILITY_SPECIAL,
        .cooldown = 0,
        .last_used = 0,
        .value = 3,
        .effect = {EFFECT_BUFF, 3, 0, 0.0f, 2, 0},
        .level = 1
    };
    
    // Add more heroes as needed
} 