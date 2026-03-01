#include <stdio.h>
#include <string.h>
#include "game.h"
#include "gfx.h"

// ============================================================
// Title screen
// ============================================================
void title_show(void)
{
    screen_clear();
    screen_set_color(0, 0, 1);

    screen_println("");
    screen_println("    *** THE OREGON TRAIL ***");
    screen_println("");
    screen_println("       FOR COMMODORE 64");
    screen_println("");
    screen_println("  BASED ON THE 1978 BASIC VERSION");
    screen_println("  BY DON RAWITSCH, BILL HEINEMANN,");
    screen_println("  AND PAUL DILLENBERGER");
    screen_println("");
    screen_println("  WITH FEATURES INSPIRED BY");
    screen_println("  OREGON TRAIL II (MECC, 1995)");
    screen_println("");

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

    if (c != 'Y') {
        return;
    }

    screen_clear();
    screen_println("THIS PROGRAM SIMULATES A TRIP OVER");
    screen_println("THE OREGON TRAIL FROM INDEPENDENCE,");
    screen_println("MISSOURI TO OREGON CITY IN 1848.");
    screen_println("");
    screen_println("YOUR FAMILY OF FIVE WILL COVER THE");
    screen_println("2000 MILE TRAIL IN 5-6 MONTHS ---");
    screen_println("IF YOU MAKE IT ALIVE.");
    screen_println("");
    screen_println("YOU HAVE $800 TO SPEND ON SUPPLIES.");
    screen_println("YOU WILL NEED:");
    screen_println("  - OXEN (TO PULL YOUR WAGON)");
    screen_println("  - FOOD (YOU EAT ON THE WAY)");
    screen_println("  - AMMUNITION (FOR HUNTING)");
    screen_println("  - CLOTHING (FOR COLD WEATHER)");
    screen_println("  - SPARE PARTS (WAGON REPAIRS)");
    screen_wait_key();

    screen_clear();
    screen_println("ON THE TRAIL YOU CAN:");
    screen_println("  1. CONTINUE ON THE TRAIL");
    screen_println("  2. CHECK SUPPLIES");
    screen_println("  3. LOOK AT MAP");
    screen_println("  4. CHANGE PACE");
    screen_println("  5. CHANGE FOOD RATIONS");
    screen_println("  6. STOP TO REST");
    screen_println("  7. ATTEMPT TO TRADE");
    screen_println("  8. TALK TO PEOPLE");
    screen_println("");
    screen_println("AT FORTS: HUNT & BUY SUPPLIES");
    screen_println("AT RIVERS: FORD, FLOAT, OR WAIT");
    screen_println("");
    screen_println("SET YOUR PACE: STEADY IS SAFEST.");
    screen_println("GRUELING IS FAST BUT DANGEROUS.");
    screen_wait_key();
}

// ============================================================
// Name your party members
// ============================================================
void party_name_setup(void)
{
    screen_clear();
    screen_println("NAME YOUR PARTY MEMBERS:");
    screen_println("(UP TO 9 LETTERS EACH)");
    screen_println("");

    screen_print("WAGON LEADER: ");
    screen_get_string(game.party[0].name, MAX_NAME_LEN);
    if (game.party[0].name[0] == 0)
        strcpy(game.party[0].name, "LEADER");

    screen_print("SECOND MEMBER: ");
    screen_get_string(game.party[1].name, MAX_NAME_LEN);
    if (game.party[1].name[0] == 0)
        strcpy(game.party[1].name, "SARAH");

    screen_print("THIRD MEMBER: ");
    screen_get_string(game.party[2].name, MAX_NAME_LEN);
    if (game.party[2].name[0] == 0)
        strcpy(game.party[2].name, "JAMES");

    screen_print("FOURTH MEMBER: ");
    screen_get_string(game.party[3].name, MAX_NAME_LEN);
    if (game.party[3].name[0] == 0)
        strcpy(game.party[3].name, "EMILY");

    screen_print("FIFTH MEMBER: ");
    screen_get_string(game.party[4].name, MAX_NAME_LEN);
    if (game.party[4].name[0] == 0)
        strcpy(game.party[4].name, "WILLIAM");

    screen_println("");
    screen_println("YOUR PARTY:");
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        printf("  %d. %s\n", i + 1, game.party[i].name);
    }
    screen_wait_key();
}