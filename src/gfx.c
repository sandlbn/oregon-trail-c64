#include <stdio.h>
#include <string.h>
#include <c64/vic.h>
#include "game.h"
#include "gfx.h"

SpriteActor actors[8];

void gfx_init(void)
{
    memset(actors, 0, sizeof(actors));
}

// ============================================================
// Sprite stubs
// ============================================================
void gfx_sprite_enable(uint8_t sprite_id, bool enable)
{
    volatile uint8_t *spr_en = (volatile uint8_t *)VIC_SPRITE_EN;
    if (enable) *spr_en |= (1 << sprite_id);
    else *spr_en &= ~(1 << sprite_id);
}

void gfx_sprite_pos(uint8_t sprite_id, int16_t x, int16_t y)
{
    volatile uint8_t *base = (volatile uint8_t *)VIC_BASE;
    uint8_t reg = sprite_id * 2;
    base[reg + 1] = (uint8_t)y;
    base[reg] = (uint8_t)(x & 0xFF);
    volatile uint8_t *xmsb = (volatile uint8_t *)VIC_SPRITE_XH;
    if (x > 255) *xmsb |= (1 << sprite_id);
    else *xmsb &= ~(1 << sprite_id);
}

void gfx_sprite_color(uint8_t sprite_id, uint8_t color)
{
    volatile uint8_t *base = (volatile uint8_t *)(VIC_BASE + 0x27);
    base[sprite_id] = color;
}

void gfx_sprite_data(uint8_t sprite_id, const uint8_t *data)
{
    uint8_t *dest = (uint8_t *)(SPRITE_DATA_ADDR + (sprite_id * 64));
    for (uint8_t i = 0; i < 63; i++) dest[i] = data[i];
    volatile uint8_t *ptr = (volatile uint8_t *)(SPRITE_PTR_BASE + sprite_id);
    *ptr = SPRITE_PTR_VAL + sprite_id;
}

void gfx_sprite_multicolor(uint8_t sprite_id, bool mc)
{
    volatile uint8_t *reg = (volatile uint8_t *)VIC_SPRITE_MC;
    if (mc) *reg |= (1 << sprite_id);
    else *reg &= ~(1 << sprite_id);
}

void gfx_sprites_update(void)
{
    for (uint8_t i = 0; i < 8; i++) {
        if (actors[i].active) gfx_sprite_pos(i, actors[i].x, actors[i].y);
    }
}

bool gfx_sprite_collision(uint8_t spr_a, uint8_t spr_b)
{
    volatile uint8_t *col = (volatile uint8_t *)0xD01E;
    uint8_t mask = (1 << spr_a) | (1 << spr_b);
    return (*col & mask) == mask;
}

uint8_t gfx_sprite_bg_collision(void)
{
    return *(volatile uint8_t *)0xD01F;
}

void gfx_draw_scene(uint8_t scene_id)
{
    switch (scene_id) {
        case SCENE_WAGON:     gfx_petscii_wagon();     break;
        case SCENE_RIVER:     gfx_petscii_river();     break;
        case SCENE_TOMBSTONE: gfx_petscii_tombstone(); break;
        case SCENE_MOUNTAINS: gfx_petscii_mountains(); break;
        default: break;
    }
}

void gfx_load_charset(const uint8_t *charset_data) { (void)charset_data; }

void gfx_hunt_init(void) {}
void gfx_hunt_spawn_animal(uint8_t slot, uint8_t animal_type)
{
    if (slot >= 8) return;
    actors[slot].active = true;
    actors[slot].type = animal_type;
    actors[slot].x = 330;
    actors[slot].y = 80 + (slot * 30);
    actors[slot].dx = -(int8_t)rand_range(1, 4);
    actors[slot].dy = 0;
    actors[slot].frame = 0;
}

void gfx_hunt_move_animals(void)
{
    for (uint8_t i = 1; i < 7; i++) {
        if (actors[i].active) {
            actors[i].x += actors[i].dx;
            actors[i].y += actors[i].dy;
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
// PETSCII Art - terrain-based scenes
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

// ============================================================
// Terrain-based scene drawing
// ============================================================
void gfx_petscii_terrain(uint8_t terrain)
{
    switch (terrain) {
        case TERRAIN_PRAIRIE:
        case TERRAIN_PLAINS:
            screen_println("____  ____  ____  ____  ____");
            screen_println("    \\/    \\/    \\/    \\/");
            screen_println("  ~  OPEN PRAIRIE  ~");
            break;

        case TERRAIN_HILLS:
            screen_println("   __    __    __");
            screen_println("  /  \\  /  \\  /  \\");
            screen_println(" /    \\/    \\/    \\___");
            break;

        case TERRAIN_MOUNTAINS:
            screen_println("      /\\    /\\");
            screen_println("     /  \\  /  \\   /\\");
            screen_println("  /\\/    \\/    \\ /  \\");
            screen_println(" /              \\/    \\");
            break;

        case TERRAIN_DESERT:
            screen_println("................................");
            screen_println("...  ARID DESERT  ..  .  .  ...");
            screen_println("................................");
            break;

        case TERRAIN_FOREST:
            screen_println("  ^  ^  ^  ^  ^  ^  ^");
            screen_println(" /|\\/|\\/|\\/|\\/|\\/|\\/|\\");
            screen_println("  |  |  |  |  |  |  |");
            break;

        case TERRAIN_RIVER_VALLEY:
            screen_println("\\       ~~~~~~       /");
            screen_println(" \\     ~~~~~~~~     /");
            screen_println("  \\   ~~~~~~~~~~   /");
            break;

        default:
            screen_println("---  ON THE TRAIL  ---");
            break;
    }
}