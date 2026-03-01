// hunting.c - Oregon Trail C64 - Hunting minigame
//
// TEXT VERSION: Uses the original "type BANG/BLAM quickly" mechanic.
// The faster you type the word, the better your shot.
//
// GRAPHICS VERSION (TODO): Will use sprites with joystick control.
// The gfx.h interface is ready for this - see gfx_hunt_* functions.
//
// Original BASIC used a timing mechanism at ~line 1700

#include <stdio.h>
#include <string.h>
#include <conio.h>
#include "game.h"
#include "gfx.h"

// Words the player must type quickly
static const char * const hunt_words[] = {
    "BANG",
    "BLAM",
    "POW",
    "WHAM",
    "BOOM"
};
#define NUM_HUNT_WORDS 5

// ============================================================
// Begin hunting
// ============================================================
void hunt_begin(void)
{
    uint8_t  food_gained;

    screen_clear();
    screen_println("*** HUNTING ***");
    screen_println("");

    // Future: gfx_hunt_init();
    // For now, text-based hunting

    screen_println("YOU SEE ANIMALS IN THE DISTANCE!");
    screen_println("TYPE THE WORD AS FAST AS YOU CAN");
    screen_println("TO TAKE A GOOD SHOT.");
    screen_println("");

    // Use 10 rounds per hunt attempt
    if (game.ammo < 10) {
        screen_println("YOU ONLY HAVE A FEW ROUNDS.");
        screen_println("YOU FIRE WHAT YOU HAVE...");
        game.ammo = 0;
    } else {
        game.ammo -= 10;
    }

    food_gained = hunt_shoot();
    hunt_result(food_gained);
}

// ============================================================
// Shooting mechanic (text version)
// Player types a word; speed determines result
// Returns pounds of food gained
// ============================================================
uint8_t hunt_shoot(void)
{
    char    input[16];
    uint8_t word_idx;
    uint16_t time_count;
    uint8_t  i;
    uint8_t  skill_bonus;

    // Pick a random word
    word_idx = rand_range(0, NUM_HUNT_WORDS - 1);
    const char *target = hunt_words[word_idx];

    screen_println("");
    printf("TYPE: %s\n", target);
    screen_println("READY...");

    // Small delay before "GO"
    for (volatile uint16_t d = 0; d < 10000; d++) {}

    screen_println(">>> GO! <<<");

    // Measure typing speed with a simple polling counter
    // Do NOT touch CIA1 Timer A - it drives the keyboard IRQ!
    time_count = 0;

    // Read player input
    i = 0;
    memset(input, 0, sizeof(input));

    while (i < strlen(target)) {
        // Poll keyboard, counting iterations as time
        while (!kbhit()) {
            time_count++;
            if (time_count >= 60000u) break;
        }
        if (time_count >= 60000u) break;

        char c = getch();
        // Convert to uppercase
        if (c >= 'a' && c <= 'z') c -= 32;
        printf("%c", c);
        input[i] = c;
        i++;
    }
    printf("\n");

    // Check if typed correctly
    if (strcmp(input, target) != 0) {
        screen_println("YOU MISSED! BAD AIM.");
        return 0;
    }

    // Skill bonus from shooting expertise
    skill_bonus = 0;
    switch (game.shoot_skill) {
        case SHOOT_ACE:      skill_bonus = 40; break;
        case SHOOT_GOOD:     skill_bonus = 25; break;
        case SHOOT_FAIR:     skill_bonus = 10; break;
        case SHOOT_POOR:     skill_bonus = 0;  break;
        case SHOOT_GREENHORN: skill_bonus = 0; break;
    }

    // Determine result based on speed
    // Lower time_count = faster typing = better result
    // Thresholds tuned for ~1MHz 6510 polling loop
    if (time_count < 2000) {
        // Very fast shot
        return 52 + skill_bonus;
    } else if (time_count < 8000) {
        // Good shot
        return 34 + (skill_bonus / 2);
    } else if (time_count < 20000) {
        // Fair shot
        return 16 + (skill_bonus / 4);
    } else {
        // Slow shot
        if (rand_percent(50)) {
            return 6;
        }
        screen_println("TOO SLOW! THE ANIMAL ESCAPED.");
        return 0;
    }
}

// ============================================================
// Report hunting results
// ============================================================
void hunt_result(uint8_t food_gained)
{
    screen_println("");

    if (food_gained == 0) {
        screen_println("YOU GOT NOTHING. BETTER LUCK");
        screen_println("NEXT TIME.");
    } else if (food_gained < 15) {
        printf("SLIM PICKINGS: %d LBS OF MEAT.\n", food_gained);
        screen_println("YOU SHOT A RABBIT.");
    } else if (food_gained < 35) {
        printf("FAIR HUNT: %d LBS OF MEAT.\n", food_gained);
        screen_println("YOU SHOT A DEER!");
    } else if (food_gained < 60) {
        printf("GOOD HUNT: %d LBS OF MEAT!\n", food_gained);
        screen_println("YOU GOT A BIG DEER!");
    } else {
        printf("GREAT HUNT: %d LBS OF MEAT!\n", food_gained);
        screen_println("YOU SHOT A BUFFALO!!");
    }

    game.food += food_gained;

    // Can only carry so much
    // Original game had a carrying limit from hunt
    if (food_gained > 100) {
        screen_println("YOU CAN'T CARRY ALL THAT MEAT.");
        screen_println("YOU HAD TO LEAVE SOME BEHIND.");
        game.food -= (food_gained - 100);
    }

    printf("TOTAL FOOD: %d LBS\n", game.food);
    screen_wait_key();
}

// ============================================================
// FUTURE: Joystick/sprite-based hunting
// This will replace hunt_shoot() with a real-time minigame:
//
// void hunt_sprite_version(void) {
//     gfx_hunt_init();
//     // Set up crosshair sprite (SPR_CROSSHAIR)
//     // Spawn 3-5 animal sprites moving across screen
//     // Read joystick for crosshair movement
//     // Fire button checks collision with animal sprites
//     // VIC-II hardware collision registers make this easy!
//     //
//     // Loop:
//     //   joy = read_joystick();
//     //   crosshair_x += joy_dx;
//     //   crosshair_y += joy_dy;
//     //   gfx_hunt_update_crosshair(crosshair_x, crosshair_y);
//     //   gfx_hunt_move_animals();
//     //   if (fire_pressed) {
//     //       if (gfx_sprite_collision(SPR_CROSSHAIR, SPR_ANIMAL_x))
//     //           // hit!
//     //   }
//     //   gfx_sprites_update();
//     //   vsync();
// }
// ============================================================