// win.c - Oregon Trail C64 - Win condition and scoring
// Based on the original 1978 BASIC scoring system

#include <stdio.h>
#include "game.h"
#include "gfx.h"

// ============================================================
// Check if the player has reached Oregon
// ============================================================
void win_check(void)
{
    if (game.mileage >= TOTAL_TRAIL_MILES) {
        game.won = true;
        game.game_over = false;
    }
}

// ============================================================
// Victory screen
// ============================================================
void win_show(void)
{
    screen_clear();
    screen_set_color(0, 0, 1);

    // Future: gfx_draw_scene(SCENE_FINISH);

    screen_println("");
    screen_println("*********************************");
    screen_println("*                               *");
    screen_println("*  YOU MADE IT TO OREGON CITY!  *");
    screen_println("*                               *");
    screen_println("*   CONGRATULATIONS!!           *");
    screen_println("*                               *");
    screen_println("*********************************");
    screen_println("");

    // Future: gfx_draw_scene(SCENE_MOUNTAINS);
    gfx_petscii_mountains();

    screen_println("");

    // Show survivors
    uint8_t survivors = 0;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party_alive[i]) survivors++;
    }
    printf("PARTY MEMBERS SURVIVING: %d OF %d\n",
           survivors, MAX_PARTY_MEMBERS);

    // Show remaining supplies
    screen_println("");
    screen_println("SUPPLIES REMAINING:");
    printf("  CASH: $%d\n", game.cash);
    printf("  FOOD: %d LBS\n", game.food);
    printf("  AMMO: %d ROUNDS\n", game.ammo);
    printf("  CLOTHING: %d SETS\n", game.clothing);
    printf("  MISC: %d\n", game.misc_supplies);

    screen_println("");
    win_score();
    screen_wait_key();
}

// ============================================================
// Calculate and display final score
// Based on the original 1978 scoring:
//   Points for survivors, remaining supplies, health
//   Bonus for arriving early (before November)
// ============================================================
void win_score(void)
{
    uint16_t score = 0;

    // Points per survivor
    uint8_t survivors = 0;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party_alive[i]) survivors++;
    }
    score += survivors * 200;

    // Points for remaining supplies
    score += (uint16_t)(game.cash / 5);
    score += (uint16_t)(game.food / 2);
    score += (uint16_t)(game.ammo / 10);
    score += (uint16_t)(game.clothing);
    score += (uint16_t)(game.misc_supplies);

    // Bonus for arriving early
    if (game.date_month <= 8) {
        score += 500;
        screen_println("EARLY ARRIVAL BONUS: 500 PTS!");
    } else if (game.date_month <= 10) {
        score += 250;
        screen_println("ON-TIME BONUS: 250 PTS!");
    }

    // Health bonus
    score += game.party_health * 2;

    // Shooting skill bonus (harder = more points)
    score += game.shoot_skill * 50;

    screen_println("");
    printf("*** FINAL SCORE: %u ***\n", score);
    screen_println("");

    // Rating
    if (score >= 2500) {
        screen_println("RATING: TRAIL LEGEND!");
    } else if (score >= 2000) {
        screen_println("RATING: ADVENTURER!");
    } else if (score >= 1500) {
        screen_println("RATING: GREENHORN NO MORE!");
    } else if (score >= 1000) {
        screen_println("RATING: SURVIVED, BARELY.");
    } else {
        screen_println("RATING: LUCKY TO BE ALIVE!");
    }
}