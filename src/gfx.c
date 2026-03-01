// gfx.c - Oregon Trail C64 - Graphics layer
//
// This module provides:
//   1. PETSCII art for the text-mode version (works now)
//   2. Stub functions for sprite/bitmap graphics (implement later)
//
// When you're ready to add real graphics:
//   - Fill in the sprite data arrays
//   - Implement gfx_hunt_* for joystick hunting
//   - Create bitmap screens or custom charsets for scenes
//   - oscar64 provides <c64/vic.h> and <c64/sprites.h>

#include <stdio.h>
#include <string.h>
#include <c64/vic.h>
#include "game.h"
#include "gfx.h"

// ============================================================
// Sprite actors (global)
// ============================================================
SpriteActor actors[8];

// ============================================================
// Graphics initialization
// ============================================================
void gfx_init(void)
{
    // Clear all actors
    memset(actors, 0, sizeof(actors));

    // For now, just stay in text mode
    // Future: set up VIC bank, sprite pointers, etc.
}

// ============================================================
// Sprite stubs (to be implemented for graphics version)
// ============================================================
void gfx_sprite_enable(uint8_t sprite_id, bool enable)
{
    volatile uint8_t *spr_en = (volatile uint8_t *)VIC_SPRITE_EN;
    if (enable) {
        *spr_en |= (1 << sprite_id);
    } else {
        *spr_en &= ~(1 << sprite_id);
    }
}

void gfx_sprite_pos(uint8_t sprite_id, int16_t x, int16_t y)
{
    // VIC sprite position registers
    volatile uint8_t *base = (volatile uint8_t *)VIC_BASE;
    uint8_t reg = sprite_id * 2;

    // Set Y
    base[reg + 1] = (uint8_t)y;

    // Set X (with MSB for X > 255)
    base[reg] = (uint8_t)(x & 0xFF);
    volatile uint8_t *xmsb = (volatile uint8_t *)VIC_SPRITE_XH;
    if (x > 255) {
        *xmsb |= (1 << sprite_id);
    } else {
        *xmsb &= ~(1 << sprite_id);
    }
}

void gfx_sprite_color(uint8_t sprite_id, uint8_t color)
{
    volatile uint8_t *base = (volatile uint8_t *)(VIC_BASE + 0x27);
    base[sprite_id] = color;
}

void gfx_sprite_data(uint8_t sprite_id, const uint8_t *data)
{
    // Copy 63 bytes of sprite data to sprite memory area
    uint8_t *dest = (uint8_t *)(SPRITE_DATA_ADDR + (sprite_id * 64));
    for (uint8_t i = 0; i < 63; i++) {
        dest[i] = data[i];
    }
    // Set sprite pointer
    volatile uint8_t *ptr = (volatile uint8_t *)(SPRITE_PTR_BASE + sprite_id);
    *ptr = SPRITE_PTR_VAL + sprite_id;
}

void gfx_sprite_multicolor(uint8_t sprite_id, bool mc)
{
    volatile uint8_t *reg = (volatile uint8_t *)VIC_SPRITE_MC;
    if (mc) {
        *reg |= (1 << sprite_id);
    } else {
        *reg &= ~(1 << sprite_id);
    }
}

void gfx_sprites_update(void)
{
    // Push all active actor positions to hardware
    for (uint8_t i = 0; i < 8; i++) {
        if (actors[i].active) {
            gfx_sprite_pos(i, actors[i].x, actors[i].y);
        }
    }
}

// Collision using VIC-II hardware registers
bool gfx_sprite_collision(uint8_t spr_a, uint8_t spr_b)
{
    // Read sprite-sprite collision register $D01E
    volatile uint8_t *col = (volatile uint8_t *)0xD01E;
    uint8_t mask = (1 << spr_a) | (1 << spr_b);
    return (*col & mask) == mask;
}

uint8_t gfx_sprite_bg_collision(void)
{
    // Read sprite-background collision register $D01F
    return *(volatile uint8_t *)0xD01F;
}

// ============================================================
// Scene drawing stubs
// ============================================================
void gfx_draw_scene(uint8_t scene_id)
{
    // TODO: Load and display bitmap or custom charset scene
    // For now, call PETSCII art version
    switch (scene_id) {
        case SCENE_WAGON:     gfx_petscii_wagon();     break;
        case SCENE_RIVER:     gfx_petscii_river();     break;
        case SCENE_TOMBSTONE: gfx_petscii_tombstone(); break;
        case SCENE_MOUNTAINS: gfx_petscii_mountains(); break;
        default: break;
    }
}

void gfx_load_charset(const uint8_t *charset_data)
{
    // TODO: Copy custom charset to VIC-visible RAM
    // and point VIC-II to it via $D018
    (void)charset_data;
}

// ============================================================
// Hunting graphics stubs
// ============================================================
void gfx_hunt_init(void)
{
    // TODO: Set up hunting scene
    // - Draw background (prairie/forest)
    // - Enable crosshair sprite
    // - Prepare animal sprite slots
}

void gfx_hunt_spawn_animal(uint8_t slot, uint8_t animal_type)
{
    if (slot >= 8) return;
    actors[slot].active = true;
    actors[slot].type = animal_type;
    actors[slot].x = 330;  // start off-screen right
    actors[slot].y = 80 + (slot * 30);
    actors[slot].dx = -(int8_t)rand_range(1, 4);  // move left
    actors[slot].dy = 0;
    actors[slot].frame = 0;
    // TODO: gfx_sprite_data(slot, animal_sprite_data[animal_type]);
    // TODO: gfx_sprite_enable(slot, true);
}

void gfx_hunt_move_animals(void)
{
    for (uint8_t i = 1; i < 7; i++) {
        if (actors[i].active) {
            actors[i].x += actors[i].dx;
            actors[i].y += actors[i].dy;

            // Remove if off-screen
            if (actors[i].x < 10 || actors[i].x > 340) {
                actors[i].active = false;
                gfx_sprite_enable(i, false);
            }
        }
    }
}

void gfx_hunt_update_crosshair(int16_t x, int16_t y)
{
    actors[SPR_CROSSHAIR].x = x;
    actors[SPR_CROSSHAIR].y = y;
    gfx_sprite_pos(SPR_CROSSHAIR, x, y);
}

// ============================================================
// PETSCII Art - Simple ASCII/PETSCII drawings
// These work in text mode and will be replaced by bitmap
// graphics in the final version.
// ============================================================

void gfx_petscii_wagon(void)
{
    screen_println("        _.--._");
    screen_println("      .'      `.");
    screen_println("     /  OREGON  \\");
    screen_println("    |   TRAIL   |");
    screen_println("   _|___________|_");
    screen_println("  |_______________| ");
    screen_println("    O           O");
}

void gfx_petscii_tombstone(void)
{
    screen_println("      .-----.");
    screen_println("     /       \\");
    screen_println("    |  R.I.P. |");
    screen_println("    |         |");
    screen_println("    |  HERE   |");
    screen_println("    |  LIES   |");
    screen_println("    |         |");
    screen_println("    |_________|");
    screen_println("   /___________\\");
}

void gfx_petscii_river(void)
{
    screen_println("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    screen_println("  ~   ~   ~   ~   ~   ~   ~");
    screen_println("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
    screen_println("//////  RIVER CROSSING //////");
    screen_println("~~~~~~~~~~~~~~~~~~~~~~~~~~~~~");
}

void gfx_petscii_mountains(void)
{
    screen_println("          /\\");
    screen_println("         /  \\     /\\");
    screen_println("   /\\   /    \\   /  \\");
    screen_println("  /  \\ /  **  \\ /    \\");
    screen_println(" /    \\/      \\/      \\");
    screen_println("/______\\______/________\\");
    screen_println("    WILLAMETTE VALLEY");
}