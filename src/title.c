// title.c - Oregon Trail C64 - Title screen and instructions
// Based on the original 1978 BASIC version intro text

#include <stdio.h>
#include "game.h"
#include "gfx.h"

// ============================================================
// Title screen
// ============================================================
void title_show(void)
{
    screen_clear();
    screen_set_color(0, 0, 1); // black bg, black border, white text

    screen_println("");
    screen_println("    *** THE OREGON TRAIL ***");
    screen_println("");
    screen_println("       FOR COMMODORE 64");
    screen_println("");
    screen_println("  BASED ON THE 1978 BASIC VERSION");
    screen_println("  BY DON RAWITSCH, BILL HEINEMANN,");
    screen_println("  AND PAUL DILLENBERGER");
    screen_println("");
    screen_println("  PUBLISHED BY MECC (MINNESOTA");
    screen_println("  EDUCATIONAL COMPUTING CONSORTIUM)");
    screen_println("");

    // Future: gfx_draw_scene(SCENE_TITLE);
    // For now, simple PETSCII wagon art
    gfx_petscii_wagon();

    screen_println("");
    screen_wait_key();
}

// ============================================================
// Instructions
// ============================================================
void instructions_show(void)
{
    screen_clear();
    screen_print("DO YOU NEED INSTRUCTIONS? (Y/N) ");
    char c = screen_get_key();
    printf("%c\n", c);

    if (c != 'y' && c != 'Y') {
        return;
    }

    screen_clear();
    screen_println("THIS PROGRAM SIMULATES A TRIP OVER");
    screen_println("THE OREGON TRAIL FROM INDEPENDENCE,");
    screen_println("MISSOURI TO OREGON CITY, OREGON IN");
    screen_println("1848. YOUR FAMILY OF FIVE WILL");
    screen_println("COVER THE 2000 MILE OREGON TRAIL");
    screen_println("IN 5-6 MONTHS --- IF YOU MAKE IT");
    screen_println("ALIVE.");
    screen_println("");
    screen_println("YOU HAVE $700 TO SPEND ON SUPPLIES.");
    screen_println("YOU WILL NEED:");
    screen_println("  - OXEN (TO PULL YOUR WAGON)");
    screen_println("  - FOOD (YOU'LL EAT ON THE WAY)");
    screen_println("  - AMMUNITION (FOR HUNTING)");
    screen_println("  - CLOTHING (FOR COLD WEATHER)");
    screen_println("  - MISC SUPPLIES (SPARE PARTS)");
    screen_wait_key();

    screen_clear();
    screen_println("EACH TURN YOU CAN:");
    screen_println("  1. CONTINUE ON THE TRAIL");
    screen_println("  2. STOP TO HUNT FOR FOOD");
    screen_println("  3. STOP AT A FORT (IF NEARBY)");
    screen_println("");
    screen_println("DANGERS INCLUDE BAD WEATHER,");
    screen_println("ILLNESS, BROKEN WAGON PARTS,");
    screen_println("BANDITS, AND WILD ANIMALS.");
    screen_println("");
    screen_println("IF YOUR FOOD RUNS OUT, YOU'LL");
    screen_println("STARVE. IF YOUR OXEN DIE, YOU'RE");
    screen_println("STUCK. WATCH YOUR SUPPLIES!");
    screen_println("");
    screen_println("HUNTING: WHEN YOU HUNT, TYPE A");
    screen_println("WORD AS FAST AS YOU CAN. THE");
    screen_println("FASTER YOU TYPE, THE BETTER THE");
    screen_println("SHOT. (JOYSTICK VERSION COMING!)");
    screen_wait_key();
}