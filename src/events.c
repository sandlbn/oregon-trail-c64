#include <stdio.h>
#include "game.h"
#include "gfx.h"

// ============================================================
uint8_t event_generate(void)
{
    uint8_t roll, chance;

    chance = 35;
    if (game.pace == PACE_GRUELING) chance = 50;
    else if (game.pace == PACE_STRENUOUS) chance = 40;

    if (!rand_percent(chance)) return EVT_NONE;

    roll = rand_range(1, 20);

    if (game.date_month >= 10 && roll < 5) return EVT_COLD_WEATHER;

    if (roll <= 2)  return EVT_WAGON_BREAK;
    if (roll <= 4)  return EVT_ILLNESS;
    if (roll <= 5)  return EVT_BAD_WEATHER;
    if (roll <= 6)  return EVT_BANDITS;
    if (roll <= 7)  return EVT_WILD_ANIMALS;
    if (roll <= 8)  return EVT_LOST_TRAIL;
    if (roll <= 9)  return EVT_POISONED_WATER;
    if (roll <= 10) return EVT_ROUGH_TRAIL;
    if (roll <= 11) return EVT_OX_INJURY;
    if (roll <= 12) return EVT_FIRE;
    if (roll <= 13) return EVT_THIEF;
    if (roll <= 14) return EVT_COLD_WEATHER;
    if (roll <= 15) return EVT_FIND_WAGON;
    if (roll <= 16) return EVT_INDIAN_HELP;
    if (roll <= 17) return EVT_BERRY_PICKING;
    if (roll <= 18) return EVT_GRAVE_MARKER;
    if (roll <= 19) return EVT_HAIL_STORM;
    return EVT_HEAVY_FOG;
}

// Helper: subtract safely from int16
static void sub_clamp(int16_t *val, int16_t amount)
{
    *val -= amount;
    if (*val < 0) *val = 0;
}

// ============================================================
void event_execute(uint8_t event_type)
{
    int16_t loss;

    screen_println("");
    screen_println("*** EVENT ***");

    switch (event_type) {
    case EVT_WAGON_BREAK:
        event_wagon_break();
        return;
    case EVT_ILLNESS:
        event_illness();
        return;
    case EVT_BAD_WEATHER:
        event_bad_weather();
        return;
    case EVT_BANDITS:
        event_bandits();
        return;
    case EVT_WILD_ANIMALS:
        screen_println("WILD ANIMALS ATTACK!");
        if (game.ammo >= 20) {
            screen_println("YOU DRIVE THEM OFF!");
            game.ammo -= 20;
        } else {
            screen_println("THEY DAMAGE YOUR SUPPLIES.");
            sub_clamp(&game.food, rand_range(10, 30));
            game.party_health -= 8;
        }
        return;
    case EVT_LOST_TRAIL:
        screen_println("YOUVE LOST THE TRAIL!");
        sub_clamp(&game.food, rand_range(5, 15));
        return;
    case EVT_HEAVY_FOG:
        screen_println("HEAVY FOG -- LOSS OF TIME.");
        return;
    case EVT_POISONED_WATER:
        screen_println("BAD WATER! CONTAMINATED!");
        game.party_health -= rand_range(5, 15);
        game.sick = true;
        return;
    case EVT_ROUGH_TRAIL:
        screen_println("VERY ROUGH TRAIL!");
        sub_clamp(&game.misc_supplies, rand_range(3, 10));
        return;
    case EVT_HAIL_STORM:
        screen_println("HAIL STORM! SUPPLIES DAMAGED!");
        sub_clamp(&game.food, rand_range(5, 15));
        sub_clamp(&game.misc_supplies, rand_range(2, 8));
        return;
    case EVT_FIRE:
        screen_println("FIRE IN CAMP!");
        sub_clamp(&game.food, rand_range(20, 50));
        sub_clamp(&game.misc_supplies, rand_range(5, 15));
        return;
    case EVT_OX_INJURY:
        screen_println("AN OX IS INJURED!");
        sub_clamp(&game.oxen, rand_range(10, 30));
        return;
    case EVT_THIEF:
        screen_println("A THIEF IN CAMP!");
        loss = rand_range(10, 30);
        sub_clamp(&game.food, loss);
        sub_clamp(&game.cash, rand_range(5, 20));
        return;
    case EVT_COLD_WEATHER:
        screen_println("BITTER COLD!");
        if (game.clothing >= 40) {
            screen_println("YOUR CLOTHING HELPS.");
        } else {
            screen_println("NOT ENOUGH WARM CLOTHING!");
            game.party_health -= 10;
        }
        return;
    case EVT_FIND_WAGON:
        screen_println("YOU FIND AN ABANDONED WAGON!");
        game.food += rand_range(10, 30);
        game.misc_supplies += rand_range(5, 15);
        return;
    case EVT_INDIAN_HELP:
        screen_println("FRIENDLY NATIVES SHARE FOOD.");
        game.food += rand_range(15, 35);
        return;
    case EVT_BERRY_PICKING:
        screen_println("YOU FIND WILD BERRIES!");
        game.food += rand_range(5, 20);
        return;
    case EVT_GRAVE_MARKER:
        screen_println("A GRAVE MARKER BY THE TRAIL.");
        screen_println("A SOBERING SIGHT.");
        return;
    default:
        return;
    }
}

// ============================================================
void event_riders(void)
{
    char c;
    bool hostile;

    screen_println("");
    screen_println("RIDERS AHEAD!");
    screen_println("  1. RUN  2. ATTACK");
    screen_println("  3. WAIT 4. CIRCLE WAGONS");
    screen_print("CHOICE: ");
    c = screen_get_key();
    printf("%c\n", c);

    hostile = rand_percent(50);

    if (!hostile) {
        screen_println("THEY WERE FRIENDLY!");
        if (c == '2') {
            screen_println("BUT YOU ATTACKED THEM!");
            sub_clamp(&game.ammo, rand_range(10, 30));
            game.party_health -= 5;
        }
        return;
    }

    screen_println("THEYRE BANDITS!");
    if (c == '1') {
        if (game.oxen > 100) {
            screen_println("YOU OUTRUN THEM!");
        } else {
            screen_println("THEY CATCH YOU!");
            sub_clamp(&game.food, rand_range(10, 25));
            sub_clamp(&game.cash, rand_range(5, 20));
        }
    } else if (c == '2') {
        if (game.ammo >= 30 && rand_percent(60)) {
            screen_println("YOU DRIVE THEM OFF!");
            sub_clamp(&game.ammo, rand_range(15, 30));
        } else {
            screen_println("THEY OVERPOWER YOU!");
            sub_clamp(&game.food, rand_range(15, 35));
            game.party_health -= 10;
        }
    } else if (c == '4') {
        screen_println("YOU CIRCLE THE WAGONS.");
        if (!rand_percent(60)) {
            screen_println("THEY ATTACK ANYWAY!");
            sub_clamp(&game.ammo, rand_range(10, 20));
            game.party_health -= 5;
        }
    } else {
        if (!rand_percent(50)) {
            screen_println("THEY ROB YOU!");
            sub_clamp(&game.food, rand_range(10, 25));
        }
    }
}

// ============================================================
void event_illness(void)
{
    uint8_t illness, victim, damage;
    const char *name;
    PartyMember *p;

    illness = rand_range(1, 8);

    // Find a living member
    victim = rand_range(0, MAX_PARTY_MEMBERS - 1);
    if (!game.party[victim].alive) {
        for (victim = 0; victim < MAX_PARTY_MEMBERS; victim++) {
            if (game.party[victim].alive) break;
        }
    }
    if (victim >= MAX_PARTY_MEMBERS) return;

    p = &game.party[victim];

    if (illness == 1)      { name = "TYPHOID";     p->illness_type = ILL_TYPHOID;  p->sick_days = rand_range(5,12); damage = 20; }
    else if (illness == 2) { name = "CHOLERA";     p->illness_type = ILL_CHOLERA;  p->sick_days = rand_range(3,8);  damage = 30; }
    else if (illness == 3) { name = "MEASLES";     p->illness_type = ILL_MEASLES;  p->sick_days = rand_range(7,14); damage = 15; }
    else if (illness == 4) { name = "DYSENTERY";   p->illness_type = ILL_DYSENTERY;p->sick_days = rand_range(5,10); damage = 20; }
    else if (illness == 5) { name = "SNAKE BITE";  p->illness_type = ILL_SNAKEBITE;p->sick_days = rand_range(3,7);  damage = 15; }
    else if (illness == 6) { name = "BROKEN ARM";  p->illness_type = ILL_BROKEN_ARM;p->sick_days = rand_range(10,20);damage = 10; }
    else if (illness == 7) { name = "FEVER";       p->illness_type = ILL_FEVER;    p->sick_days = rand_range(3,8);  damage = 15; }
    else                   { name = "EXHAUSTION";  p->illness_type = ILL_EXHAUSTION;p->sick_days = rand_range(2,5); damage = 10; }

    if (p->health > damage) p->health -= damage;
    else p->health = 0;

    printf("%s HAS %s!\n", p->name, name);
    game.party_health -= 8;
    game.sick = true;

    if (game.misc_supplies > 15) {
        screen_println("MEDICAL SUPPLIES HELP.");
        p->health += 8;
        game.misc_supplies -= 5;
    }
}

// ============================================================
void event_wagon_break(void)
{
    uint8_t what = rand_range(1, 3);

    if (what == 1) {
        screen_println("BROKEN WHEEL!");
        if (game.wheels > 0) { screen_println("USED SPARE."); game.wheels--; }
        else if (game.misc_supplies >= 10) { screen_println("REPAIRED."); game.misc_supplies -= 10; }
        else { screen_println("NO PARTS! LOST TIME."); sub_clamp(&game.food, rand_range(5,15)); }
    } else if (what == 2) {
        screen_println("BROKEN AXLE!");
        if (game.axles > 0) { screen_println("USED SPARE."); game.axles--; }
        else if (game.misc_supplies >= 15) { screen_println("REPAIRED."); game.misc_supplies -= 15; }
        else { screen_println("NO PARTS! LOST DAYS."); sub_clamp(&game.food, rand_range(10,25)); game.party_health -= 5; }
    } else {
        screen_println("BROKEN TONGUE!");
        if (game.tongues > 0) { screen_println("USED SPARE."); game.tongues--; }
        else if (game.misc_supplies >= 12) { screen_println("REPAIRED."); game.misc_supplies -= 12; }
        else { screen_println("NO PARTS!"); sub_clamp(&game.food, rand_range(8,20)); }
    }
}

// ============================================================
void event_bad_weather(void)
{
    if (game.date_month >= 10) {
        screen_println("BLIZZARD!");
        game.blizzard_counter = 2;
        game.party_health -= 8;
        sub_clamp(&game.food, rand_range(5, 15));
    } else if (game.date_month >= 7) {
        screen_println("THUNDERSTORMS!");
        sub_clamp(&game.food, rand_range(3, 10));
    } else {
        screen_println("HEAVY RAIN.");
    }
}

// ============================================================
void event_river_crossing(void)
{
    uint16_t depth;
    char choice;

    depth = rand_range(2, 20);
    gfx_petscii_river();
    printf("DEPTH: %u FT  WIDTH: ~%u FT\n", depth, depth * 20);

    if (depth <= 5) screen_println("LOOKS FORDABLE.");
    else screen_println("DEEP AND FAST!");

    screen_println("  1. FORD  2. FLOAT  3. WAIT");
    screen_print("CHOICE: ");
    choice = screen_get_key();
    printf("%c\n", choice);

    if (choice == '1') {
        if (depth <= 5) {
            if (rand_percent(80)) screen_println("CROSSED SAFELY!");
            else { screen_println("LOST SOME FOOD!"); sub_clamp(&game.food, rand_range(10,30)); }
        } else {
            if (rand_percent(30)) {
                screen_println("MADE IT ACROSS!");
            } else {
                screen_println("WAGON TIPPED!");
                sub_clamp(&game.food, rand_range(20,50));
                sub_clamp(&game.clothing, rand_range(10,20));
                if (rand_percent(20)) {
                    screen_println("SOMEONE SWEPT AWAY!");
                    death_member(rand_range(1, 4));
                }
            }
        }
    } else if (choice == '2') {
        if (rand_percent(70)) screen_println("FLOATED SAFELY!");
        else { screen_println("CAULKING LEAKED!"); sub_clamp(&game.food, rand_range(5,20)); sub_clamp(&game.ammo, rand_range(10,30)); }
    } else {
        screen_println("YOU WAIT...");
        sub_clamp(&game.food, rand_range(5,15));
        travel_update_date(3);
        screen_println("CROSSED SAFELY.");
    }
}

// ============================================================
void event_bandits(void)
{
    char c;
    screen_println("BANDITS ATTACK!");
    screen_println("  1. FIGHT  2. SURRENDER");
    screen_print("CHOICE: ");
    c = screen_get_key();
    printf("%c\n", c);

    if (c == '1') {
        if (game.ammo >= 40) {
            screen_println("YOU FIGHT THEM OFF!");
            sub_clamp(&game.ammo, rand_range(20, 40));
            if (rand_percent(25)) {
                screen_println("SOMEONE GOT HURT.");
                game.party_health -= 10;
            }
        } else {
            screen_println("NOT ENOUGH AMMO!");
            sub_clamp(&game.food, rand_range(20, 40));
            sub_clamp(&game.cash, rand_range(10, 40));
        }
    } else {
        screen_println("YOU GIVE THEM SUPPLIES.");
        sub_clamp(&game.food, rand_range(15, 30));
        sub_clamp(&game.cash, rand_range(5, 20));
    }
}

// ============================================================
void event_trading(void)
{
    uint8_t offer;
    char c;

    screen_println("");
    screen_println("ANOTHER WAGON WANTS TO TRADE.");

    offer = rand_range(1, 4);
    if (offer == 1)      screen_println("20 CLOTHING FOR 30 FOOD?");
    else if (offer == 2) screen_println("100 AMMO FOR 25 CLOTHING?");
    else if (offer == 3) screen_println("25 FOOD FOR 150 AMMO?");
    else                 screen_println("$25 FOR OX REPAIRS?");

    screen_println("  1. ACCEPT  2. DECLINE");
    screen_print("CHOICE: ");
    c = screen_get_key();
    printf("%c\n", c);

    if (c != '1') { screen_println("NO TRADE."); return; }

    if (offer == 1 && game.clothing >= 20) {
        game.clothing -= 20; game.food += 30; screen_println("TRADED!");
    } else if (offer == 2 && game.ammo >= 100) {
        game.ammo -= 100; game.clothing += 25; screen_println("TRADED!");
    } else if (offer == 3 && game.food >= 25) {
        game.food -= 25; game.ammo += 150; screen_println("TRADED!");
    } else if (offer == 4 && game.cash >= 25) {
        game.cash -= 25; game.oxen += 40; screen_println("TRADED!");
    } else {
        screen_println("NOT ENOUGH TO TRADE.");
    }
}