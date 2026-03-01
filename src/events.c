// events.c - Oregon Trail C64 - Random events
// Based on the event system from the 1978 BASIC version
// Lines 1200+ in original

#include <stdio.h>
#include "game.h"

// ============================================================
// Generate a random event (or none)
// Returns EVT_* constant
// ============================================================
uint8_t event_generate(void)
{
    uint8_t roll;

    // ~40% chance of something happening each turn
    if (!rand_percent(40)) {
        return EVT_NONE;
    }

    roll = rand_range(1, 16);

    // Weight certain events based on conditions
    if (game.date_month >= 10 && roll < 5) {
        return EVT_COLD_WEATHER;  // more likely in late season
    }

    switch (roll) {
        case 1:  return EVT_WAGON_BREAK;
        case 2:  return EVT_ILLNESS;
        case 3:  return EVT_BAD_WEATHER;
        case 4:  return EVT_BANDITS;
        case 5:  return EVT_WILD_ANIMALS;
        case 6:  return EVT_LOST_TRAIL;
        case 7:  return EVT_HEAVY_FOG;
        case 8:  return EVT_POISONED_WATER;
        case 9:  return EVT_ROUGH_TRAIL;
        case 10: return EVT_HAIL_STORM;
        case 11: return EVT_OX_INJURY;
        case 12: return EVT_FIRE;
        case 13: return EVT_THIEF;
        case 14: return EVT_COLD_WEATHER;
        case 15: return EVT_FIND_WAGON;
        case 16: return EVT_ILLNESS;
        default: return EVT_NONE;
    }
}

// ============================================================
// Execute an event
// ============================================================
void event_execute(uint8_t event_type)
{
    screen_println("");
    screen_println("*** EVENT ***");

    switch (event_type) {
        case EVT_WAGON_BREAK:
            event_wagon_break();
            break;

        case EVT_ILLNESS:
            event_illness();
            break;

        case EVT_BAD_WEATHER:
            event_bad_weather();
            break;

        case EVT_BANDITS:
            event_bandits();
            break;

        case EVT_WILD_ANIMALS:
            screen_println("WILD ANIMALS ATTACK!");
            if (game.ammo >= 20) {
                screen_println("YOU FIRE AT THEM AND DRIVE");
                screen_println("THEM OFF!");
                game.ammo -= 20;
            } else {
                screen_println("YOU DON'T HAVE ENOUGH AMMO!");
                screen_println("THEY DAMAGE YOUR SUPPLIES.");
                game.food -= rand_range(10, 30);
                if (game.food < 0) game.food = 0;
                game.party_health -= 8;
            }
            break;

        case EVT_LOST_TRAIL:
            screen_println("YOU'VE LOST THE TRAIL!");
            screen_println("YOU WANDER FOR DAYS...");
            game.food -= rand_range(5, 15);
            if (game.food < 0) game.food = 0;
            // Lost time = fewer miles (handled by not adding)
            break;

        case EVT_HEAVY_FOG:
            screen_println("HEAVY FOG --- LOSS OF TIME.");
            break;

        case EVT_POISONED_WATER:
            screen_println("BAD WATER! THE WATER SOURCE");
            screen_println("WAS CONTAMINATED.");
            game.party_health -= rand_range(5, 15);
            game.sick = true;
            break;

        case EVT_ROUGH_TRAIL:
            screen_println("VERY ROUGH TRAIL AHEAD!");
            screen_println("THE WAGON TAKES A BEATING.");
            game.misc_supplies -= rand_range(3, 10);
            if (game.misc_supplies < 0) game.misc_supplies = 0;
            break;

        case EVT_HAIL_STORM:
            screen_println("A HAIL STORM DAMAGES");
            screen_println("YOUR SUPPLIES AND WAGON!");
            game.food -= rand_range(5, 15);
            game.misc_supplies -= rand_range(2, 8);
            if (game.food < 0) game.food = 0;
            if (game.misc_supplies < 0) game.misc_supplies = 0;
            break;

        case EVT_FIRE:
            screen_println("FIRE IN THE CAMP! YOU LOSE");
            screen_println("SOME FOOD AND SUPPLIES!");
            game.food -= rand_range(20, 50);
            game.misc_supplies -= rand_range(5, 15);
            if (game.food < 0) game.food = 0;
            if (game.misc_supplies < 0) game.misc_supplies = 0;
            break;

        case EVT_OX_INJURY:
            screen_println("ONE OF YOUR OXEN IS INJURED!");
            game.oxen -= rand_range(10, 30);
            if (game.oxen < 0) game.oxen = 0;
            break;

        case EVT_THIEF:
            screen_println("A THIEF SNEAKS INTO CAMP!");
            {
                uint8_t what = rand_range(1, 4);
                if (what == 1) {
                    int16_t stolen = rand_range(10, 40);
                    if (stolen > game.cash) stolen = game.cash;
                    printf("HE STOLE $%d!\n", stolen);
                    game.cash -= stolen;
                } else if (what == 2) {
                    int16_t stolen = rand_range(10, 30);
                    printf("HE STOLE %d LBS OF FOOD!\n", stolen);
                    game.food -= stolen;
                    if (game.food < 0) game.food = 0;
                } else if (what == 3) {
                    int16_t stolen = rand_range(20, 80);
                    printf("HE STOLE %d ROUNDS!\n", stolen);
                    game.ammo -= stolen;
                    if (game.ammo < 0) game.ammo = 0;
                } else {
                    screen_println("HE STOLE SOME CLOTHING!");
                    game.clothing -= rand_range(5, 20);
                    if (game.clothing < 0) game.clothing = 0;
                }
            }
            break;

        case EVT_COLD_WEATHER:
            screen_println("BITTERLY COLD WEATHER!");
            if (game.clothing >= 40) {
                screen_println("YOUR WARM CLOTHING HELPS.");
            } else {
                screen_println("YOU DON'T HAVE ENOUGH WARM");
                screen_println("CLOTHING. PEOPLE ARE");
                screen_println("GETTING FROSTBITE!");
                game.party_health -= 10;
                game.sick = true;
            }
            break;

        case EVT_FIND_WAGON:
            screen_println("YOU FIND AN ABANDONED WAGON!");
            screen_println("YOU SALVAGE SOME SUPPLIES.");
            game.food += rand_range(10, 30);
            game.misc_supplies += rand_range(5, 15);
            break;

        default:
            break;
    }
}

// ============================================================
// Riders encounter (from original BASIC ~line 1400)
// ============================================================
void event_riders(void)
{
    screen_println("");
    screen_println("RIDERS AHEAD! THEY DON'T LOOK");
    screen_println("FRIENDLY...");
    screen_println("");
    screen_println("WHAT DO YOU DO?");
    screen_println("  1. ATTEMPT TO RUN");
    screen_println("  2. ATTACK");
    screen_println("  3. CONTINUE AND HOPE FOR");
    screen_println("     THE BEST");
    screen_println("  4. CIRCLE THE WAGONS");
    screen_print("CHOICE: ");
    char c = screen_get_key();
    printf("%c\n", c);

    // Are they actually hostile?
    bool hostile = rand_percent(50);

    if (!hostile) {
        screen_println("");
        screen_println("THEY WERE FRIENDLY TRAVELERS!");
        if (c == '2') {
            screen_println("BUT YOU ATTACKED THEM!");
            screen_println("THEY FIGHT BACK.");
            game.ammo -= rand_range(10, 30);
            if (game.ammo < 0) game.ammo = 0;
            game.party_health -= 5;
        } else {
            screen_println("THEY SHARE NEWS OF THE TRAIL.");
        }
        return;
    }

    // Hostile riders
    screen_println("");
    screen_println("THEY'RE BANDITS!");

    switch (c) {
        case '1':
            // Run
            if (game.oxen > 100) {
                screen_println("YOUR OXEN OUTRUN THEM!");
            } else {
                screen_println("THEY CATCH UP TO YOU!");
                game.food -= rand_range(10, 25);
                game.cash -= rand_range(5, 20);
                if (game.food < 0) game.food = 0;
                if (game.cash < 0) game.cash = 0;
            }
            break;

        case '2':
            // Fight
            if (game.ammo >= 30) {
                screen_println("YOU FIGHT THEM OFF!");
                game.ammo -= rand_range(20, 40);
                if (game.ammo < 0) game.ammo = 0;
                if (rand_percent(30)) {
                    screen_println("BUT SOMEONE WAS INJURED.");
                    game.party_health -= 10;
                }
            } else {
                screen_println("NOT ENOUGH AMMO TO FIGHT!");
                game.food -= rand_range(15, 40);
                game.cash -= rand_range(10, 30);
                if (game.food < 0) game.food = 0;
                if (game.cash < 0) game.cash = 0;
            }
            break;

        case '4':
            // Circle wagons
            screen_println("YOU CIRCLE THE WAGONS AND");
            screen_println("HOLD THEM OFF!");
            game.ammo -= rand_range(10, 20);
            if (game.ammo < 0) game.ammo = 0;
            break;

        default:
            // Hope for the best
            if (rand_percent(50)) {
                screen_println("THEY RIDE PAST! LUCKY!");
            } else {
                screen_println("THEY ROB YOU!");
                game.food -= rand_range(10, 30);
                game.cash -= rand_range(5, 25);
                if (game.food < 0) game.food = 0;
                if (game.cash < 0) game.cash = 0;
            }
            break;
    }
}

// ============================================================
// Illness event
// ============================================================
void event_illness(void)
{
    uint8_t illness = rand_range(1, 6);

    switch (illness) {
        case 1:
            screen_println("TYPHOID FEVER STRIKES!");
            game.party_health -= 15;
            break;
        case 2:
            screen_println("CHOLERA! VERY DANGEROUS!");
            game.party_health -= 20;
            break;
        case 3:
            screen_println("MEASLES BREAK OUT!");
            game.party_health -= 10;
            break;
        case 4:
            screen_println("DYSENTERY - VERY WEAKENING!");
            game.party_health -= 12;
            break;
        case 5:
            screen_println("A SNAKE BITE!");
            game.party_health -= 8;
            break;
        default:
            screen_println("A BROKEN ARM!");
            game.injuries++;
            game.party_health -= 5;
            break;
    }

    game.sick = true;
    game.illness_counter++;

    // If they have medicine/misc supplies, less damage
    if (game.misc_supplies > 20) {
        screen_println("YOUR MEDICAL SUPPLIES HELP.");
        game.party_health += 5;
        game.misc_supplies -= 5;
    }
}

// ============================================================
// Wagon breakdown
// ============================================================
void event_wagon_break(void)
{
    uint8_t what = rand_range(1, 3);

    switch (what) {
        case 1:
            screen_println("BROKEN WAGON WHEEL!");
            break;
        case 2:
            screen_println("BROKEN WAGON AXLE!");
            break;
        default:
            screen_println("BROKEN WAGON TONGUE!");
            break;
    }

    if (game.misc_supplies >= 10) {
        screen_println("YOU USE SPARE PARTS TO FIX IT.");
        game.misc_supplies -= 10;
    } else {
        screen_println("YOU DON'T HAVE SPARE PARTS!");
        screen_println("YOU LOSE TIME MAKING REPAIRS.");
        game.food -= rand_range(5, 15);
        if (game.food < 0) game.food = 0;
    }
}

// ============================================================
// Bad weather
// ============================================================
void event_bad_weather(void)
{
    if (game.date_month >= 10) {
        screen_println("BLIZZARD! HEAVY SNOW!");
        game.blizzard_counter = 2;
        game.party_health -= 8;
        game.food -= rand_range(5, 15);
        if (game.food < 0) game.food = 0;
    } else if (game.date_month >= 7) {
        screen_println("TERRIBLE THUNDERSTORMS!");
        game.food -= rand_range(3, 10);
        if (game.food < 0) game.food = 0;
    } else {
        screen_println("HEAVY RAIN SLOWS YOU DOWN.");
    }
}

// ============================================================
// River crossing
// Based on original BASIC river-fording logic (~line 850)
// ============================================================
void event_river_crossing(void)
{
    uint16_t river_depth;
    char choice;

    // Random river conditions
    river_depth = rand_range(2, 20);  // feet

    // Future: gfx_draw_scene(SCENE_RIVER);
    gfx_petscii_river();

    printf("RIVER DEPTH: %u FEET\n", river_depth);
    printf("RIVER WIDTH: ~%u FEET\n", river_depth * 20);
    screen_println("");

    if (river_depth <= 5) {
        screen_println("THE RIVER LOOKS FORDABLE.");
        screen_println("  1. ATTEMPT TO FORD");
        screen_println("  2. CAULK WAGON & FLOAT");
        screen_println("  3. WAIT FOR CONDITIONS");
        screen_println("     TO IMPROVE");
    } else {
        screen_println("THE RIVER IS DEEP AND FAST!");
        screen_println("  1. ATTEMPT TO FORD (RISKY!)");
        screen_println("  2. CAULK WAGON & FLOAT");
        screen_println("  3. WAIT FOR CONDITIONS");
        screen_println("     TO IMPROVE");
    }

    screen_print("CHOICE: ");
    choice = screen_get_key();
    printf("%c\n", choice);

    switch (choice) {
        case '1':
            // Ford the river
            if (river_depth <= 5) {
                if (rand_percent(80)) {
                    screen_println("YOU SAFELY FORD THE RIVER!");
                } else {
                    screen_println("TROUBLE! YOU LOSE SOME FOOD");
                    screen_println("IN THE CROSSING.");
                    game.food -= rand_range(10, 30);
                    if (game.food < 0) game.food = 0;
                }
            } else {
                // Deep river = dangerous
                if (rand_percent(30)) {
                    screen_println("YOU MAKE IT ACROSS!");
                } else {
                    screen_println("DISASTER! THE WAGON TIPS!");
                    game.food -= rand_range(20, 50);
                    game.clothing -= rand_range(10, 20);
                    game.misc_supplies -= rand_range(5, 15);
                    if (game.food < 0) game.food = 0;
                    if (game.clothing < 0) game.clothing = 0;
                    if (game.misc_supplies < 0) game.misc_supplies = 0;
                    if (rand_percent(20)) {
                        screen_println("SOMEONE WAS SWEPT AWAY!");
                        death_member(rand_range(1, 4));
                    }
                }
            }
            break;

        case '2':
            // Float across
            if (rand_percent(70)) {
                screen_println("YOU FLOAT ACROSS SAFELY!");
            } else {
                screen_println("THE CAULKING LEAKS!");
                game.food -= rand_range(5, 20);
                game.ammo -= rand_range(10, 30);
                if (game.food < 0) game.food = 0;
                if (game.ammo < 0) game.ammo = 0;
            }
            break;

        default:
            // Wait
            screen_println("YOU CAMP BY THE RIVER FOR A");
            screen_println("FEW DAYS, WAITING FOR THE");
            screen_println("WATER LEVEL TO DROP.");
            game.food -= rand_range(5, 15);
            if (game.food < 0) game.food = 0;
            // Advance date a bit
            game.date_day += 3;
            if (game.date_day > 30) {
                game.date_day -= 30;
                game.date_month++;
            }
            screen_println("THE RIVER IS CALMER NOW.");
            screen_println("YOU CROSS SAFELY.");
            break;
    }
}

// ============================================================
// Bandits attack
// ============================================================
void event_bandits(void)
{
    screen_println("BANDITS ATTACK YOUR WAGON!");
    screen_println("");
    screen_println("  1. FIGHT BACK");
    screen_println("  2. SURRENDER SUPPLIES");
    screen_print("CHOICE: ");
    char c = screen_get_key();
    printf("%c\n", c);

    if (c == '1') {
        if (game.ammo >= 40) {
            screen_println("YOU FIGHT THEM OFF!");
            game.ammo -= rand_range(20, 40);
            if (game.ammo < 0) game.ammo = 0;
            if (rand_percent(25)) {
                screen_println("BUT SOMEONE GOT HURT.");
                game.party_health -= 10;
            }
        } else {
            screen_println("NOT ENOUGH AMMO! THEY");
            screen_println("OVERPOWER YOU AND TAKE");
            screen_println("YOUR SUPPLIES!");
            game.food -= rand_range(20, 40);
            game.cash -= rand_range(10, 40);
            if (game.food < 0) game.food = 0;
            if (game.cash < 0) game.cash = 0;
        }
    } else {
        screen_println("YOU GIVE THEM SOME SUPPLIES");
        screen_println("AND THEY RIDE OFF.");
        game.food -= rand_range(15, 30);
        game.cash -= rand_range(5, 20);
        if (game.food < 0) game.food = 0;
        if (game.cash < 0) game.cash = 0;
    }
}