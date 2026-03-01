// main.c - Oregon Trail C64 - Entry point
// oscar64 cross-compiler
// Ported from the 1978 Creative Computing BASIC version by
// Don Rawitsch, Bill Heinemann, Paul Dillenberger

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <c64/vic.h>
#include <c64/cia.h>

#include "game.h"
#include "gfx.h"

// ============================================================
// Global game state
// ============================================================
GameState game;

// ============================================================
// Landmark table
// The original BASIC had landmarks at fixed mile intervals.
// This table gives them names and features for the graphical version.
// ============================================================
const Landmark landmarks[] = {
    // name                     miles  fort   river
    { "INDEPENDENCE, MO",         0,  true,  false },
    { "KANSAS RIVER",            102,  false, true  },
    { "BIG BLUE RIVER",          220,  false, true  },
    { "FORT KEARNEY",            340,  true,  false },
    { "CHIMNEY ROCK",            554,  false, false },
    { "FORT LARAMIE",            640,  true,  false },
    { "INDEPENDENCE ROCK",       830,  false, false },
    { "SOUTH PASS",              932,  false, false },
    { "FORT BRIDGER",           1020,  true,  false },
    { "GREEN RIVER",            1063,  false, true  },
    { "SODA SPRINGS",           1170,  false, false },
    { "FORT HALL",              1220,  true,  false },
    { "SNAKE RIVER",            1330,  false, true  },
    { "FORT BOISE",             1430,  true,  false },
    { "BLUE MOUNTAINS",         1630,  false, false },
    { "THE DALLES",             1830,  false, true  },
    { "WILLAMETTE VALLEY",      2040,  false, false },
};

// ============================================================
// Initialize a new game
// ============================================================
void game_init(void)
{
    memset(&game, 0, sizeof(GameState));

    game.cash          = 700;  // starting cash (original: $700)
    game.oxen          = 0;
    game.food          = 0;
    game.ammo          = 0;
    game.clothing      = 0;
    game.misc_supplies = 0;

    game.mileage       = 0;
    game.turn_number   = 0;
    game.date_month    = 3;    // March
    game.date_day      = 1;

    game.party_health  = 100;
    game.injuries      = 0;
    game.sick          = false;

    game.shoot_skill   = SHOOT_FAIR;  // default
    game.eat_level     = EAT_MODERATELY;

    game.at_fort       = false;
    game.game_over     = false;
    game.won           = false;
    game.phase         = PHASE_TITLE;

    // All party members alive
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        game.party_alive[i] = true;
    }

    game.south_pass_visited   = false;
    game.chose_blue_mountains = false;
    game.blizzard_counter     = 0;
    game.illness_counter      = 0;
    game.has_doctor            = false;
}

// ============================================================
// Main game loop
// ============================================================
int main(void)
{
    // Initialize screen
    screen_init();
    gfx_init();

    // Game loop - can restart
    while (true) {
        game_init();

        // Title screen
        title_show();

        // Instructions
        instructions_show();

        // Shooting skill selection
        screen_clear();
        screen_println("HOW GOOD A SHOT ARE YOU?");
        screen_println("");
        screen_println("  1 - ACE MARKSMAN");
        screen_println("  2 - GOOD SHOT");
        screen_println("  3 - FAIR SHOT");
        screen_println("  4 - POOR SHOT");
        screen_println("  5 - SHAKY HANDS");
        screen_println("");
        screen_print("YOUR CHOICE: ");
        game.shoot_skill = screen_get_number();
        if (game.shoot_skill < 1) game.shoot_skill = 1;
        if (game.shoot_skill > 5) game.shoot_skill = 5;

        // Initial shopping at Independence
        shop_initial();

        // Main travel loop
        game.phase = PHASE_TRAVELING;
        while (!game.game_over && !game.won) {
            travel_turn();
        }

        // End game
        if (game.won) {
            win_show();
        } else {
            death_final();
        }

        // Ask to play again
        screen_println("");
        screen_println("PLAY AGAIN? (Y/N)");
        char c = screen_get_key();
        if (c != 'y' && c != 'Y') {
            break;
        }
    }

    screen_clear();
    screen_println("THANKS FOR PLAYING!");
    screen_println("OREGON TRAIL FOR C64");
    return 0;
}