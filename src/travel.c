#include <stdio.h>
#include "game.h"
#include "gfx.h"

// Forward declaration
extern const char *get_trail_talk(void);

// ============================================================
// Main turn function
// ============================================================
void travel_turn(void)
{
    uint8_t  event;
    uint16_t miles_this_turn;
    uint8_t  days_this_turn;

    game.turn_number++;

    // Days per turn depends on pace
    switch (game.pace) {
        case PACE_STEADY:    days_this_turn = 14; break;
        case PACE_STRENUOUS: days_this_turn = 12; break;
        case PACE_GRUELING:  days_this_turn = 10; break;
        default:             days_this_turn = 14; break;
    }

    // Advance the date
    travel_update_date(days_this_turn);

    // Update weather based on terrain and month
    weather_update();

    // Check if winter has come
    if (game.date_month >= 11) {
        screen_println("");
        screen_println("NOVEMBER! SNOW IS FALLING!");
        screen_println("YOU MUST REACH OREGON SOON!");
        game.blizzard_counter++;
    }

    // Consume food based on rations and party size
    {
        int16_t food_per_person;
        switch (game.rations) {
            case RATIONS_FILLING:   food_per_person = 3; break;
            case RATIONS_MEAGER:    food_per_person = 2; break;
            case RATIONS_BAREBONES: food_per_person = 1; break;
            default:                food_per_person = 3; break;
        }

        uint8_t alive = 0;
        for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
            if (game.party[i].alive) alive++;
        }

        int16_t food_eaten = food_per_person * alive * days_this_turn;
        game.food -= food_eaten;
    }

    // Starvation check
    if (game.food <= 0) {
        game.food = 0;
        screen_println("");
        screen_println("YOU HAVE NO FOOD!");
        screen_println("YOUR PARTY IS STARVING!");
        game.party_health -= 25;
        if (game.party_health < 5) game.party_health = 5;
    }

    // Health effects from rations
    if (game.rations == RATIONS_BAREBONES && game.food > 0) {
        game.party_health -= 3;
    } else if (game.rations == RATIONS_FILLING && game.food > 0) {
        if (game.party_health < 100) game.party_health += 2;
    }

    // Health effects from pace
    if (game.pace == PACE_GRUELING) {
        game.party_health -= 5;
        // Grueling pace might break wagon
        if (rand_percent(15)) {
            screen_println("");
            screen_println("THE GRUELING PACE HAS");
            screen_println("DAMAGED YOUR WAGON!");
            game.misc_supplies -= rand_range(3, 8);
            if (game.misc_supplies < 0) game.misc_supplies = 0;
        }
    } else if (game.pace == PACE_STRENUOUS) {
        game.party_health -= 2;
    }

    // Clothing check in cold weather
    if (game.clothing < 20 &&
        (game.weather == WEATHER_COLD || game.weather == WEATHER_SNOWY)) {
        screen_println("NOT ENOUGH WARM CLOTHING!");
        game.party_health -= 8;
    }

    // Update individual party member health
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (!game.party[i].alive) continue;
        // Sick members get worse
        if (game.party[i].sick_days > 0) {
            game.party[i].sick_days--;
            game.party[i].health -= 5;
            if (game.party[i].sick_days == 0) {
                game.party[i].illness_type = ILL_NONE;
            }
        }
        // Sync with group health somewhat
        if (game.party[i].health > game.party_health + 20)
            game.party[i].health -= 2;
        if (game.party[i].health < game.party_health - 20)
            game.party[i].health += 2;
        // Clamp
        if (game.party[i].health > 100) game.party[i].health = 100;
        if (game.party[i].health > 200) game.party[i].health = 0; // wraparound protection
    }

    // Show current status
    screen_clear();
    travel_show_status();

    // Check for landmark arrival
    travel_check_landmark();

    // Choose action (full OT2 menu)
    travel_choose_action();

    // Random event (unless resting or at fort)
    if (game.phase == PHASE_TRAVELING && !game.at_fort) {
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

    // Riders approaching?
    if (rand_percent(15) && game.phase == PHASE_TRAVELING) {
        event_riders();
    }

    // Oxen degradation
    if (game.oxen > 0) {
        uint8_t oxen_loss = rand_range(1, 3);
        if (game.pace == PACE_GRUELING) oxen_loss += 3;
        if (game.pace == PACE_STRENUOUS) oxen_loss += 1;
        game.oxen -= oxen_loss;
        if (game.oxen < 0) game.oxen = 0;
    }

    // Death check
    death_check();

    // Win check
    win_check();

    // Check oxen
    if (game.oxen <= 0) {
        screen_println("");
        screen_println("YOUR OXEN HAVE DIED!");
        screen_println("YOU CANT CONTINUE WITHOUT");
        screen_println("A TEAM TO PULL THE WAGON.");
        game.game_over = true;
    }

    if (!game.game_over && !game.won) {
        screen_wait_key();
    }

    game.at_fort = false;
}

// ============================================================
// Oregon Trail II style action menu
// ============================================================
void travel_choose_action(void)
{
    char choice;
    bool choosing = true;

    while (choosing) {
        screen_println("");
        screen_println("YOU MAY:");
        screen_println("  1. CONTINUE ON TRAIL");
        screen_println("  2. CHECK SUPPLIES");
        screen_println("  3. LOOK AT MAP");
        screen_println("  4. CHANGE PACE");
        screen_println("  5. CHANGE FOOD RATIONS");
        screen_println("  6. STOP TO REST");
        screen_println("  7. ATTEMPT TO TRADE");
        screen_println("  8. TALK TO PEOPLE");
        if (game.at_fort) {
            screen_println("  9. VISIT FORT STORE");
        }
        if (game.ammo > 0) {
            screen_println("  0. HUNT FOR FOOD");
        }
        screen_println("");
        screen_print("WHAT IS YOUR CHOICE? ");
        choice = screen_get_key();
        printf("%c\n", choice);

        switch (choice) {
            case '1': // Continue
                game.phase = PHASE_TRAVELING;
                choosing = false;
                break;

            case '2': // Check supplies
                travel_check_supplies();
                break;

            case '3': // Map
                map_show();
                screen_clear();
                travel_show_status();
                break;

            case '4': // Change pace
                travel_change_pace();
                break;

            case '5': // Change rations
                travel_change_rations();
                break;

            case '6': // Rest
                travel_rest();
                choosing = false;
                break;

            case '7': // Trade
                event_trading();
                break;

            case '8': // Talk
                travel_talk_to_people();
                break;

            case '9': // Fort store
                if (game.at_fort) {
                    shop_fort();
                    screen_clear();
                    travel_show_status();
                } else {
                    screen_println("THERE IS NO FORT HERE.");
                }
                break;

            case '0': // Hunt
                if (game.ammo > 0) {
                    hunt_begin();
                    game.phase = PHASE_TRAVELING;
                    choosing = false;
                } else {
                    screen_println("NO AMMUNITION!");
                }
                break;

            default:
                game.phase = PHASE_TRAVELING;
                choosing = false;
                break;
        }
    }
}

// Short health string for party display
static const char *health_str_short(uint8_t h)
{
    if (h > 80) return "GOOD";
    if (h > 55) return "FAIR";
    if (h > 30) return "POOR";
    if (h > 10) return "V.POOR";
    return "DYING";
}

// ============================================================
// Check supplies screen
// ============================================================
void travel_check_supplies(void)
{
    screen_println("");
    screen_println("=== YOUR SUPPLIES ===");
    printf("CASH:     $%d\n", game.cash);
    printf("OXEN:     %d\n", game.oxen);
    printf("FOOD:     %d LBS\n", game.food);
    printf("AMMO:     %d ROUNDS\n", game.ammo);
    printf("CLOTHING: %d SETS\n", game.clothing);
    printf("SPARE PARTS: %d\n", game.misc_supplies);
    printf("WHEELS: %d  AXLES: %d  TONGUES: %d\n",
           game.wheels, game.axles, game.tongues);
    screen_println("");

    // Party status
    screen_println("=== PARTY ===");
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) {
            printf("%-9s %s",
                game.party[i].name,
                health_str_short(game.party[i].health));
            if (game.party[i].sick_days > 0)
                printf(" (SICK)");
            printf("\n");
        } else {
            printf("%-9s DEAD\n", game.party[i].name);
        }
    }
}

// Short health string for party display

// ============================================================
// Change pace
// ============================================================
void travel_change_pace(void)
{
    screen_println("");
    screen_println("SET THE PACE:");
    screen_println("  1. STEADY (SAFEST)");
    screen_println("  2. STRENUOUS (FASTER)");
    screen_println("  3. GRUELING (FASTEST)");
    screen_print("CHOICE: ");
    char c = screen_get_key();
    printf("%c\n", c);
    if (c == '1') game.pace = PACE_STEADY;
    else if (c == '2') game.pace = PACE_STRENUOUS;
    else if (c == '3') game.pace = PACE_GRUELING;
}

// ============================================================
// Change rations
// ============================================================
void travel_change_rations(void)
{
    screen_println("");
    screen_println("SET FOOD RATIONS:");
    screen_println("  1. FILLING (USES MORE FOOD)");
    screen_println("  2. MEAGER (MODERATE)");
    screen_println("  3. BARE BONES (SAVES FOOD)");
    screen_print("CHOICE: ");
    char c = screen_get_key();
    printf("%c\n", c);
    if (c == '1') game.rations = RATIONS_FILLING;
    else if (c == '2') game.rations = RATIONS_MEAGER;
    else if (c == '3') game.rations = RATIONS_BAREBONES;
}

// ============================================================
// Stop to rest
// ============================================================
void travel_rest(void)
{
    screen_println("");
    screen_println("HOW MANY DAYS TO REST? (1-5)");
    screen_print("DAYS: ");
    uint8_t days = screen_get_number();
    if (days < 1) days = 1;
    if (days > 5) days = 5;

    printf("YOU REST FOR %d DAYS.\n", days);

    // Consume food while resting
    uint8_t alive = 0;
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) alive++;
    }
    int16_t food_cost = alive * days;
    game.food -= food_cost;
    if (game.food < 0) game.food = 0;

    // Heal the party
    game.party_health += days * 5;
    if (game.party_health > 100) game.party_health = 100;

    // Heal individual members
    for (uint8_t i = 0; i < MAX_PARTY_MEMBERS; i++) {
        if (game.party[i].alive) {
            game.party[i].health += days * 4;
            if (game.party[i].health > 100) game.party[i].health = 100;
            // Rest helps sick people recover faster
            if (game.party[i].sick_days > 0) {
                if (game.party[i].sick_days > days)
                    game.party[i].sick_days -= days;
                else
                    game.party[i].sick_days = 0;
            }
        }
    }

    // Advance date
    travel_update_date(days);

    screen_println("YOUR PARTY FEELS BETTER.");
    game.phase = PHASE_REST;
}

// ============================================================
// Talk to people on the trail
// ============================================================
void travel_talk_to_people(void)
{
    screen_println("");
    screen_println("YOU TALK TO SOME TRAVELERS:");
    screen_println("");
    screen_println(get_trail_talk());
}

// ============================================================
// Calculate miles traveled this turn
// ============================================================
uint16_t travel_calc_miles(void)
{
    uint16_t base_miles;

    // Base from oxen condition
    base_miles = 60 + (game.oxen / 5);
    if (base_miles > 200) base_miles = 200;
    if (base_miles < 20)  base_miles = 20;

    // Pace modifier
    switch (game.pace) {
        case PACE_STRENUOUS: base_miles = (base_miles * 5) / 4; break; // +25%
        case PACE_GRUELING:  base_miles = (base_miles * 3) / 2; break; // +50%
        default: break; // steady = normal
    }

    // Weather effects
    if (game.weather == WEATHER_SNOWY) base_miles = (base_miles * 2) / 3;
    if (game.weather == WEATHER_RAINY) base_miles = (base_miles * 3) / 4;
    if (game.weather == WEATHER_FOGGY) base_miles = (base_miles * 4) / 5;

    // Mountain terrain slows travel
    {
        uint8_t lm = game.current_landmark;
        if (lm < NUM_LANDMARKS && landmarks[lm].terrain == TERRAIN_MOUNTAINS) {
            base_miles = (base_miles * 3) / 4;
        }
    }

    // Late season penalty
    if (game.date_month >= 10) {
        base_miles = (base_miles * 3) / 4;
    }

    // Randomness
    base_miles += rand_range(0, 20);
    if (base_miles > 15) base_miles -= rand_range(0, 15);

    // Blizzard
    if (game.blizzard_counter > 0) {
        base_miles = base_miles / 2;
        game.blizzard_counter--;
    }

    return base_miles;
}

// ============================================================
// Update the date by N days
// ============================================================
void travel_update_date(uint8_t days)
{
    game.date_day += days;
    game.total_days += days;

    while (game.date_day > 30) {
        game.date_day -= 30;
        game.date_month++;
    }

    if (game.date_month > 12) {
        screen_println("");
        screen_println("WINTER HAS SET IN. YOU DIDNT");
        screen_println("MAKE IT TO OREGON IN TIME.");
        game.game_over = true;
    }
}

// ============================================================
// Check if we've reached/passed a landmark
// ============================================================
bool travel_check_landmark(void)
{
    char ch;

    // Find which landmark we're at or past
    for (uint8_t i = game.current_landmark + 1; i < NUM_LANDMARKS; i++) {
        if (game.mileage >= landmarks[i].mile_marker) {
            game.current_landmark = i;

            screen_println("");
            printf("*** %s ***\n", landmarks[i].name);

            // Show description
            if (landmarks[i].flags & LM_LANDMARK) {
                printf("%s\n", landmarks[i].description);
            }

            // Fort?
            if (landmarks[i].flags & LM_FORT) {
                screen_println("THERE IS A FORT HERE WHERE");
                screen_println("YOU CAN BUY SUPPLIES.");
                game.at_fort = true;
            }

            // Town?
            if (landmarks[i].flags & LM_TOWN) {
                screen_println("YOU HAVE REACHED A SETTLEMENT!");
            }

            // River crossing?
            if (landmarks[i].flags & LM_RIVER) {
                screen_println("YOU MUST CROSS A RIVER!");
                event_river_crossing();
            }

            // Route split at South Pass
            if (landmarks[i].flags & LM_SPLIT) {
                if (i == 14 && !game.south_pass_visited) {
                    // South Pass - go to Fort Bridger or shortcut?
                    game.south_pass_visited = true;
                    screen_println("");
                    screen_println("SOUTH PASS: THE CONTINENTAL");
                    screen_println("DIVIDE! WHICH WAY?");
                    screen_println("  1. FORT BRIDGER (SAFER)");
                    screen_println("  2. SUBLETTE CUTOFF (SHORTER");
                    screen_println("     BUT NO WATER FOR 50 MI)");
                    screen_print("CHOICE: ");
                    ch = screen_get_key();
                    printf("%c\n", ch);
                    if (ch == '2') {
                        screen_println("THE CUTOFF IS DRY AND HOT.");
                        screen_println("YOU LOSE SOME OXEN STRENGTH.");
                        game.oxen -= rand_range(10, 25);
                        if (game.oxen < 0) game.oxen = 0;
                        game.party_health -= 5;
                        // Skip ahead past Fort Bridger
                        game.mileage += 50;
                    }
                }

                // The Dalles - Barlow Road or raft?
                if (i == 26) {
                    screen_println("");
                    screen_println("THE DALLES: THE COLUMBIA RIVER");
                    screen_println("NARROWS INTO DANGEROUS RAPIDS.");
                    screen_println("  1. TAKE BARLOW ROAD ($5 TOLL)");
                    screen_println("     OVER MT HOOD (STEEP!)");
                    screen_println("  2. RAFT THE COLUMBIA RIVER");
                    screen_println("     (VERY RISKY!)");
                    screen_print("CHOICE: ");
                    ch = screen_get_key();
                    printf("%c\n", ch);
                    if (ch == '1') {
                        game.chose_barlow_road = true;
                        game.cash -= 5;
                        if (game.cash < 0) game.cash = 0;
                        screen_println("YOU TAKE BARLOW ROAD.");
                        screen_println("THE MOUNTAIN ROAD IS STEEP!");
                        if (rand_percent(30)) {
                            screen_println("A WAGON TIPS ON THE SLOPE!");
                            game.food -= rand_range(10, 25);
                            if (game.food < 0) game.food = 0;
                        }
                    } else {
                        screen_println("YOU BUILD A RAFT AND PUSH OFF");
                        screen_println("INTO THE RAPIDS...");
                        if (rand_percent(40)) {
                            screen_println("THE RAFT HOLDS TOGETHER!");
                        } else {
                            screen_println("THE RAFT BREAKS APART!");
                            game.food -= rand_range(20, 50);
                            game.clothing -= rand_range(10, 20);
                            if (game.food < 0) game.food = 0;
                            if (game.clothing < 0) game.clothing = 0;
                            if (rand_percent(25)) {
                                screen_println("SOMEONE FELL IN THE RIVER!");
                                death_member(rand_range(1, 4));
                            }
                        }
                    }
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
    gfx_petscii_terrain(landmarks[game.current_landmark].terrain);
    screen_status_bar();
}