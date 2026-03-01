#include <stdio.h>
#include "game.h"
#include "gfx.h"

void win_check(void)
{
    if (game.mileage >= TOTAL_TRAIL_MILES) {
        game.won = true;
        game.game_over = false;
    }
}

void win_show(void)
{
    screen_clear();
    screen_set_color(0, 0, 1);

    screen_println("");
    screen_println("*********************************");
    screen_println("*                               *");
    screen_println("*  YOU MADE IT TO OREGON CITY!  *");
    screen_println("*                               *");
    screen_println("*   CONGRATULATIONS!!           *");
    screen_println("*                               *");
    screen_println("*********************************");
    screen_println("");

    gfx_petscii_mountains();

    screen_println("");

    // Show named survivors
    uint8_t survivors = 0;
    screen_println("SURVIVORS:");
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) {
            printf("  %s - MADE IT!\n", game.party[i].name);
            survivors++;
        } else {
            printf("  %s - DIED ON THE TRAIL\n", game.party[i].name);
        }
    }

    screen_println("");
    printf("ARRIVED: %s %d, 1848\n",
        (game.date_month >= 3 && game.date_month <= 12) ?
        "MONTH" : "LATE", game.date_day);
    printf("TOTAL DAYS: %u\n", game.total_days);

    screen_println("");
    screen_println("SUPPLIES REMAINING:");
    printf("  CASH: $%d\n", game.cash);
    printf("  FOOD: %d LBS\n", game.food);
    printf("  AMMO: %d ROUNDS\n", game.ammo);

    screen_println("");
    win_score();
    screen_wait_key();
}

void win_score(void)
{
    uint16_t score = 0;

    uint8_t survivors = 0;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) survivors++;
    }
    score += survivors * 200;

    score += (uint16_t)(game.cash / 5);
    score += (uint16_t)(game.food / 2);
    score += (uint16_t)(game.ammo / 10);
    score += (uint16_t)(game.clothing);
    score += (uint16_t)(game.misc_supplies);

    if (game.date_month <= 7) {
        score += 500;
        screen_println("EARLY ARRIVAL BONUS: 500 PTS!");
    } else if (game.date_month <= 9) {
        score += 300;
        screen_println("GOOD TIME BONUS: 300 PTS!");
    } else if (game.date_month <= 10) {
        score += 100;
        screen_println("ON-TIME BONUS: 100 PTS!");
    }

    score += game.party_health * 2;
    score += game.shoot_skill * 50;

    screen_println("");
    printf("*** FINAL SCORE: %u ***\n", score);
    screen_println("");

    if (score >= 2500) screen_println("RATING: TRAIL LEGEND!");
    else if (score >= 2000) screen_println("RATING: ADVENTURER!");
    else if (score >= 1500) screen_println("RATING: GREENHORN NO MORE!");
    else if (score >= 1000) screen_println("RATING: SURVIVED, BARELY.");
    else screen_println("RATING: LUCKY TO BE ALIVE!");
}