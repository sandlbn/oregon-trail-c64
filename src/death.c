#include <stdio.h>
#include "game.h"
#include "gfx.h"

// Causes of death for the epitaph
static const char * const death_causes[] = {
    "STARVATION",
    "TYPHOID FEVER",
    "CHOLERA",
    "MEASLES",
    "DYSENTERY",
    "A SNAKE BITE",
    "A BROKEN LEG",
    "DROWNING",
    "EXHAUSTION",
    "FROSTBITE",
    "BANDIT ATTACK"
};
#define NUM_DEATH_CAUSES 11

// ============================================================
// Check if anyone dies this turn
// ============================================================
void death_check(void)
{
    if (game.party_health > 100) game.party_health = 100;

    // Check individual party member health
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (!game.party[i].alive) continue;

        if (game.party[i].health == 0) {
            death_member(i);
            return;
        }

        // Very sick + low health = might die
        if (game.party[i].sick_days > 0 && game.party[i].health < 15) {
            if (rand_percent(40)) {
                death_member(i);
                return;
            }
        }
    }

    // Group health very low = someone might die
    if (game.party_health < 15) {
        if (rand_percent(25)) {
            // Search backwards for a non-leader member to kill
            uint8_t i = MAX_PARTY_MEMBERS - 1;
            while (i >= 1) {
                if (game.party[i].alive) {
                    death_member(i);
                    return;
                }
                if (i == 1) break;
                i--;
            }
            // Only leader left
            if (game.party_health < 5) {
                death_member(0);
            }
        }
    }

    if (game.party_health == 0) {
        death_member(0);
    }
}

// ============================================================
// Kill a specific party member
// ============================================================
void death_member(uint8_t member_index)
{
    if (member_index >= MAX_PARTY_MEMBERS) return;
    if (!game.party[member_index].alive) return;

    game.party[member_index].alive = false;
    game.party[member_index].health = 0;

    screen_println("");
    screen_println("***************************");
    printf("%s HAS DIED!\n", game.party[member_index].name);
    screen_println("***************************");

    // Recover some group health (fewer people)
    game.party_health += 10;
    if (game.party_health > 100) game.party_health = 100;

    if (member_index == 0) {
        game.game_over = true;
    }

    bool anyone_alive = false;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) {
            anyone_alive = true;
            break;
        }
    }
    if (!anyone_alive) {
        game.game_over = true;
    }
}

// ============================================================
// Final death / game over screen
// ============================================================
void death_final(void)
{
    screen_clear();
    screen_set_color(0, 0, 1);

    gfx_petscii_tombstone();

    screen_println("");
    screen_println("YOUR JOURNEY HAS ENDED.");
    screen_println("");

    bool any_survivors = false;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) {
            printf("  %s SURVIVED.\n", game.party[i].name);
            any_survivors = true;
        }
    }

    if (!any_survivors) {
        screen_println("NO ONE SURVIVED THE JOURNEY.");
    }

    screen_println("");
    printf("MILES TRAVELED: %u OF %u\n",
           game.mileage, TOTAL_TRAIL_MILES);

    screen_println("");
    death_epitaph();
    screen_wait_key();
}

// ============================================================
// Write an epitaph
// ============================================================
void death_epitaph(void)
{
    uint8_t cause = rand_range(0, NUM_DEATH_CAUSES - 1);

    if (game.food <= 0) cause = 0;
    if (game.sick) cause = rand_range(1, 4);

    screen_println("  +------------------+");
    screen_println("  | HERE LIES THE    |");
    printf("  | %-16s |\n", game.party[0].name);
    screen_println("  | WAGON PARTY.     |");
    screen_println("  |                  |");
    printf("  | %-16s |\n", death_causes[cause]);
    screen_println("  |                  |");
    printf("  | MILE %-4u        |\n", game.mileage);
    screen_println("  +------------------+");
}