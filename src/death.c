// death.c - Oregon Trail C64 - Death and game-over logic
// Handles party member deaths, final death screen, and epitaph

#include <stdio.h>
#include "game.h"
#include "gfx.h"

// Party member names
static const char * const party_names[] = {
    "YOU (THE LEADER)",
    "YOUR WIFE",
    "YOUR SON",
    "YOUR DAUGHTER",
    "YOUR YOUNGEST"
};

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
// Based on party_health and random chance
// ============================================================
void death_check(void)
{
    // Party health boundaries
    if (game.party_health > 100) game.party_health = 100;
    if (game.party_health < 0) game.party_health = 0;

    // Very low health = someone might die
    if (game.party_health < 20) {
        if (rand_percent(30)) {
            // Find a living party member (not leader first)
            for (uint8_t i = MAX_PARTY_MEMBERS - 1; i >= 1; i--) {
                if (game.party_alive[i]) {
                    death_member(i);
                    return;
                }
            }
            // Only leader left
            if (game.party_health < 10) {
                death_member(0);
            }
        }
    }

    // Critically low = leader dies
    if (game.party_health <= 0) {
        death_member(0);
    }
}

// ============================================================
// Kill a specific party member
// ============================================================
void death_member(uint8_t member_index)
{
    if (member_index >= MAX_PARTY_MEMBERS) return;
    if (!game.party_alive[member_index]) return;

    game.party_alive[member_index] = false;

    screen_println("");
    screen_println("***************************");
    printf("%s HAS DIED!\n", party_names[member_index]);
    screen_println("***************************");

    // Recover some health when a member dies
    // (fewer mouths to feed, original game mechanic)
    game.party_health += 10;
    if (game.party_health > 100) game.party_health = 100;

    // If leader dies, game over
    if (member_index == 0) {
        game.game_over = true;
    }

    // Check if everyone is dead
    bool anyone_alive = false;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party_alive[i]) {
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

    // Future: gfx_draw_scene(SCENE_TOMBSTONE);
    gfx_petscii_tombstone();

    screen_println("");
    screen_println("YOUR JOURNEY HAS ENDED.");
    screen_println("");

    // Show who survived
    bool any_survivors = false;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party_alive[i]) {
            printf("  %s SURVIVED.\n", party_names[i]);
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
// Write an epitaph on a tombstone
// ============================================================
void death_epitaph(void)
{
    uint8_t cause = rand_range(0, NUM_DEATH_CAUSES - 1);

    // Pick cause based on game state
    if (game.food <= 0) cause = 0;  // starvation
    if (game.sick) cause = rand_range(1, 4);  // disease

    screen_println("  +------------------+");
    screen_println("  | HERE LIES THE    |");
    screen_println("  | WAGON PARTY.     |");
    screen_println("  |                  |");
    printf("  | CAUSE: %-10s|\n", death_causes[cause]);
    screen_println("  |                  |");
    printf("  | MILES: %-4u       |\n", game.mileage);
    screen_println("  +------------------+");
}