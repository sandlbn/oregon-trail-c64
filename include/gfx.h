    // gfx.h - Oregon Trail C64 - Graphics abstraction layer
// This module will handle VIC-II sprites, custom charsets, and bitmap screens
// For now it provides stubs; the text-mode game works without it.

#ifndef GFX_H
#define GFX_H

#include <stdint.h>
#include <stdbool.h>

// ============================================================
// VIC-II Constants
// ============================================================
#define VIC_BASE        0xD000
#define VIC_SPRITE_EN   0xD015
#define VIC_SPRITE_MC   0xD01C
#define VIC_SPRITE_XH   0xD010  // MSB of X coords
#define VIC_BG_COLOR    0xD021
#define VIC_BORDER      0xD020

// Sprite pointer base (default screen at $0400)
#define SPRITE_PTR_BASE 0x07F8

// Sprite data area - we'll put sprites at $3000 (safe area)
#define SPRITE_DATA_ADDR 0x3000
#define SPRITE_PTR_VAL   (SPRITE_DATA_ADDR / 64)

// C64 colors
#define COL_BLACK       0
#define COL_WHITE       1
#define COL_RED         2
#define COL_CYAN        3
#define COL_PURPLE      4
#define COL_GREEN       5
#define COL_BLUE        6
#define COL_YELLOW      7
#define COL_ORANGE      8
#define COL_BROWN       9
#define COL_LIGHT_RED  10
#define COL_DARK_GREY  11
#define COL_GREY       12
#define COL_LIGHT_GREEN 13
#define COL_LIGHT_BLUE 14
#define COL_LIGHT_GREY 15

// ============================================================
// Sprite IDs for hunting minigame
// ============================================================
#define SPR_CROSSHAIR   0
#define SPR_ANIMAL_0    1
#define SPR_ANIMAL_1    2
#define SPR_ANIMAL_2    3
#define SPR_ANIMAL_3    4
#define SPR_ANIMAL_4    5
#define SPR_BULLET      6
// sprite 7 reserved

// ============================================================
// Scene IDs (for future bitmap/charset screens)
// ============================================================
#define SCENE_TITLE       0
#define SCENE_WAGON       1
#define SCENE_RIVER       2
#define SCENE_FORT        3
#define SCENE_HUNT_BG     4
#define SCENE_TOMBSTONE   5
#define SCENE_MOUNTAINS   6
#define SCENE_PRAIRIE     7
#define SCENE_FINISH      8

// ============================================================
// Sprite data structure
// ============================================================
typedef struct {
    int16_t  x;
    int16_t  y;
    int8_t   dx;     // velocity x
    int8_t   dy;     // velocity y
    uint8_t  frame;  // animation frame
    uint8_t  type;   // animal type etc.
    bool     active;
} SpriteActor;

// ============================================================
// Graphics function prototypes
// ============================================================

// Initialization
void gfx_init(void);

// Sprites
void gfx_sprite_enable(uint8_t sprite_id, bool enable);
void gfx_sprite_pos(uint8_t sprite_id, int16_t x, int16_t y);
void gfx_sprite_color(uint8_t sprite_id, uint8_t color);
void gfx_sprite_data(uint8_t sprite_id, const uint8_t *data);
void gfx_sprite_multicolor(uint8_t sprite_id, bool mc);
void gfx_sprites_update(void);  // push all actor positions to hardware

// Scene drawing (future - custom charset or bitmap)
void gfx_draw_scene(uint8_t scene_id);

// Custom character set
void gfx_load_charset(const uint8_t *charset_data);

// Collision
bool gfx_sprite_collision(uint8_t spr_a, uint8_t spr_b);
uint8_t gfx_sprite_bg_collision(void);

// Hunting-specific
void gfx_hunt_init(void);       // set up hunting screen
void gfx_hunt_spawn_animal(uint8_t slot, uint8_t animal_type);
void gfx_hunt_move_animals(void);
void gfx_hunt_update_crosshair(int16_t x, int16_t y);

// Simple PETSCII art (bridge until real graphics)
void gfx_petscii_wagon(void);
void gfx_petscii_tombstone(void);
void gfx_petscii_river(void);
void gfx_petscii_mountains(void);

// Global sprite actors
extern SpriteActor actors[8];

#endif // GFX_H