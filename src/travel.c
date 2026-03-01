// travel.c - Oregon Trail C64 - Travel / Turn logic
// This is the main gameplay loop. Each turn represents ~2 weeks.
// Based on the structure of the 1978 BASIC version (lines 790+)

#include <stdio.h>
#include "game.h"

// ============================================================
// Main turn function - called each turn from main loop
// ============================================================
void travel_turn(void)
{
    uint8_t  event;
    uint16_t miles_this_turn;

    game.turn_number++;

    // Advance the date (each turn ~ 2 weeks)
    travel_update_date();

    // Check if winter has come (past October = very dangerous)
    if (game.date_month >= 11) {
        screen_println("");
        screen_println("IT'S NOVEMBER! SNOW IS FALLING!");
        screen_println("YOU MUST REACH OREGON SOON OR");
        screen_println("YOU'LL BE TRAPPED BY WINTER!");
        game.blizzard_counter++;
    }

    // Consume food based on eating level
    {
        int16_t food_eaten = 8 + (game.eat_level * 5);
        // More people alive = more food consumed
        uint8_t alive = 0;
        for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
            if (game.party_alive[i]) alive++;
        }
        food_eaten = (food_eaten * alive) / 5;
        game.food -= food_eaten;
    }

    // Starvation check
    if (game.food <= 0) {
        game.food = 0;
        screen_println("");
        screen_println("YOU HAVE NO FOOD!");
        screen_println("YOUR PARTY IS STARVING!");
        game.party_health -= 20;
        if (game.party_health < 5) game.party_health = 5;
    }

    // Show current status
    screen_clear();
    travel_show_status();

    // Check for landmark
    if (travel_check_landmark()) {
        // check_landmark handles fort visits, river crossings
        // and may modify game state
    }

    // Choose action
    travel_choose_action();

    // Generate random event (unless at fort)
    if (!game.at_fort && game.phase == PHASE_TRAVELING) {
        event = event_generate();
        if (event != EVT_NONE) {
            event_execute(event);
        }
    }

    // Calculate distance traveled
    if (game.phase == PHASE_TRAVELING) {
        miles_this_turn = travel_calc_miles();
        game.mileage += miles_this_turn;
        printf("\nYOU TRAVELED %u MILES.\n", miles_this_turn);
    }

    // Riders approaching? (random encounter from original)
    if (rand_percent(20) && game.phase == PHASE_TRAVELING) {
        event_riders();
    }

    // Oxen degradation
    if (game.oxen > 0) {
        game.oxen -= rand_range(1, 5);
        if (game.oxen < 0) game.oxen = 0;
    }

    // Health degradation from conditions
    if (game.clothing < 20 && game.date_month >= 9) {
        screen_println("YOU DON'T HAVE ENOUGH WARM");
        screen_println("CLOTHING FOR THIS WEATHER!");
        game.party_health -= 5;
    }

    if (game.eat_level == EAT_POORLY) {
        game.party_health -= 3;
    } else if (game.eat_level == EAT_WELL) {
        // Eating well helps recovery
        if (game.party_health < 100) game.party_health += 2;
    }

    // Check for deaths
    death_check();

    // Check for win
    win_check();

    // Check oxen
    if (game.oxen <= 0) {
        screen_println("");
        screen_println("YOUR OXEN HAVE DIED!");
        screen_println("YOU CAN'T CONTINUE WITHOUT");
        screen_println("A TEAM TO PULL THE WAGON.");
        game.game_over = true;
    }

    if (!game.game_over && !game.won) {
        screen_wait_key();
    }

    game.at_fort = false;
}

// ============================================================
// Choose action for this turn
// ============================================================
void travel_choose_action(void)
{
    char choice;

    screen_println("");
    screen_println("WHAT WOULD YOU LIKE TO DO?");
    screen_println("  1. CONTINUE ON THE TRAIL");
    screen_println("  2. STOP TO HUNT");
    if (game.at_fort) {
        screen_println("  3. VISIT THE FORT STORE");
    }
    screen_println("  4. CHANGE FOOD RATIONS");
    screen_println("");
    screen_print("YOUR CHOICE: ");
    choice = screen_get_key();
    printf("%c\n", choice);

    switch (choice) {
        case '1':
            // Continue traveling - handled in main loop
            game.phase = PHASE_TRAVELING;
            break;

        case '2':
            // Hunting
            if (game.ammo <= 0) {
                screen_println("YOU HAVE NO AMMUNITION!");
            } else {
                hunt_begin();
            }
            game.phase = PHASE_TRAVELING;
            break;

        case '3':
            if (game.at_fort) {
                shop_fort();
                game.phase = PHASE_TRAVELING;
            } else {
                screen_println("THERE'S NO FORT HERE!");
                game.phase = PHASE_TRAVELING;
            }
            break;

        case '4':
            // Change rations
            screen_println("");
            screen_println("HOW WELL DO YOU WANT TO EAT?");
            screen_println("  1. POORLY (CONSERVE FOOD)");
            screen_println("  2. MODERATELY");
            screen_println("  3. WELL (USES MORE FOOD)");
            screen_print("CHOICE: ");
            {
                char e = screen_get_key();
                printf("%c\n", e);
                if (e == '1') game.eat_level = EAT_POORLY;
                else if (e == '3') game.eat_level = EAT_WELL;
                else game.eat_level = EAT_MODERATELY;
            }
            game.phase = PHASE_TRAVELING;
            break;

        default:
            game.phase = PHASE_TRAVELING;
            break;
    }
}

// ============================================================
// Calculate miles traveled this turn
// Based on oxen condition, weather, etc.
// Original BASIC: ~70-140 miles per turn
// ============================================================
uint16_t travel_calc_miles(void)
{
    uint16_t base_miles;

    // Base miles from oxen condition
    base_miles = 70 + (game.oxen / 5);
    if (base_miles > 200) base_miles = 200;
    if (base_miles < 30)  base_miles = 30;

    // Weather penalty in late season
    if (game.date_month >= 10) {
        base_miles = (base_miles * 3) / 4;  // 75% speed
    }

    // Add some randomness
    base_miles += rand_range(0, 30);
    base_miles -= rand_range(0, 15);

    // Blizzard slowdown
    if (game.blizzard_counter > 0) {
        base_miles = base_miles / 2;
    }

    return base_miles;
}

// ============================================================
// Update the date (each turn ~ 2 weeks)
// ============================================================
void travel_update_date(void)
{
    game.date_day += 14;
    if (game.date_day > 30) {
        game.date_day -= 30;
        game.date_month++;
    }

    // Game over if you haven't arrived by December
    if (game.date_month > 12) {
        screen_println("");
        screen_println("WINTER HAS SET IN. YOU DIDN'T");
        screen_println("MAKE IT TO OREGON IN TIME.");
        game.game_over = true;
    }
}

// ============================================================
// Check if we've reached a landmark
// ============================================================
bool travel_check_landmark(void)
{
    for (uint8_t i = 0; i < NUM_LANDMARKS_ACTUAL; i++) {
        uint16_t marker = landmarks[i].mile_marker;

        // Check if we just passed this landmark
        if (game.mileage >= marker &&
            game.mileage < marker + 80) {

            // Only announce once (use turn_number proximity)
            printf("\n*** %s ***\n", landmarks[i].name);

            if (landmarks[i].has_fort) {
                screen_println("THERE'S A FORT HERE WHERE");
                screen_println("YOU CAN BUY SUPPLIES.");
                game.at_fort = true;
            }

            if (landmarks[i].has_river) {
                screen_println("YOU MUST CROSS A RIVER!");
                event_river_crossing();
            }

            // Special: South Pass choice (from original)
            if (i == 7 && !game.south_pass_visited) {
                game.south_pass_visited = true;
                screen_println("");
                screen_println("DO YOU WANT TO GO TO");
                screen_println("FORT BRIDGER OR TAKE THE");
                screen_println("SHORTCUT THROUGH THE");
                screen_println("BLUE MOUNTAINS?");
                screen_println("  1. FORT BRIDGER");
                screen_println("  2. BLUE MOUNTAINS");
                screen_print("CHOICE: ");
                char c = screen_get_key();
                printf("%c\n", c);
                if (c == '2') {
                    game.chose_blue_mountains = true;
                    screen_println("THE SHORTCUT IS RISKY...");
                }
            }

            return true;
        }
    }
    return false;
}

// ============================================================
// Show travel status
// ============================================================
void travel_show_status(void)
{
    // Future: gfx_draw_scene(SCENE_WAGON);
    // or gfx_draw_scene(SCENE_PRAIRIE);
    gfx_petscii_wagon();

    screen_status_bar();
}