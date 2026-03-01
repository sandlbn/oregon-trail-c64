// shop.c - Oregon Trail C64 - Shopping / Store
// Handles initial supply purchase at Independence and fort resupply.
// Prices from the original 1978 BASIC version.

#include <stdio.h>
#include "game.h"

// ============================================================
// Helper: ask for spending amount with validation
// ============================================================
static int16_t ask_spend(const char *item, int16_t min_val, int16_t max_val)
{
    int16_t amount;

    while (true) {
        printf("HOW MUCH FOR %s? ", item);
        amount = (int16_t)screen_get_number();

        if (amount < min_val) {
            printf("YOU NEED AT LEAST $%d.\n", min_val);
            continue;
        }
        if (amount > game.cash) {
            printf("YOU ONLY HAVE $%d LEFT!\n", game.cash);
            continue;
        }
        if (max_val > 0 && amount > max_val) {
            printf("MAXIMUM IS $%d.\n", max_val);
            continue;
        }

        return amount;
    }
}

// ============================================================
// Initial shopping at Matt's General Store, Independence MO
// Based on original BASIC lines 380-700
// ============================================================
void shop_initial(void)
{
    int16_t spent;

    screen_clear();
    screen_println("===================================");
    screen_println("  MATT'S GENERAL STORE");
    screen_println("  INDEPENDENCE, MISSOURI");
    screen_println("===================================");
    screen_println("");
    printf("YOU HAVE $%d TO SPEND.\n\n", game.cash);

    // --- Oxen ---
    screen_println("OXEN ARE VERY IMPORTANT. YOU'LL");
    screen_println("NEED A GOOD TEAM. SPENDING $200-");
    screen_println("$300 IS RECOMMENDED.");
    spent = ask_spend("OXEN ($200-$300)", 100, 300);
    game.cash -= spent;
    game.oxen = spent;
    screen_println("");

    // --- Food ---
    printf("YOU HAVE $%d LEFT.\n", game.cash);
    screen_println("YOU CAN HUNT FOR FOOD ALONG THE");
    screen_println("WAY. RECOMMEND AT LEAST $50.");
    spent = ask_spend("FOOD", 0, 0);
    game.cash -= spent;
    game.food = spent;  // $1 = ~1 pound of food
    screen_println("");

    // --- Ammunition ---
    printf("YOU HAVE $%d LEFT.\n", game.cash);
    screen_println("AMMUNITION: $1 BUYS A BOX OF 50");
    screen_println("ROUNDS. YOU'LL NEED AMMO FOR");
    screen_println("HUNTING AND DEFENSE.");
    spent = ask_spend("AMMUNITION", 0, 0);
    game.cash -= spent;
    game.ammo = spent * 50;  // convert to rounds
    screen_println("");

    // --- Clothing ---
    printf("YOU HAVE $%d LEFT.\n", game.cash);
    screen_println("CLOTHING IS IMPORTANT FOR HARSH");
    screen_println("WEATHER. RECOMMEND AT LEAST $50.");
    spent = ask_spend("CLOTHING", 0, 0);
    game.cash -= spent;
    game.clothing = spent;
    screen_println("");

    // --- Misc supplies ---
    printf("YOU HAVE $%d LEFT.\n", game.cash);
    screen_println("SPARE PARTS, AXLE GREASE, ETC.");
    screen_println("THESE HELP WITH WAGON REPAIRS.");
    spent = ask_spend("MISCELLANEOUS SUPPLIES", 0, 0);
    game.cash -= spent;
    game.misc_supplies = spent;
    screen_println("");

    // Summary
    printf("AFTER SHOPPING YOU HAVE $%d LEFT.\n", game.cash);
    screen_println("");
    screen_println("YOUR WAGON IS LOADED AND READY!");
    screen_println("GOOD LUCK ON THE TRAIL!");
    screen_wait_key();
}

// ============================================================
// Fort shopping - available at certain landmarks
// Prices are higher at forts (markup from original BASIC)
// ============================================================
void shop_fort(void)
{
    int16_t spent;
    char c;

    screen_clear();
    screen_println("===================================");
    screen_println("     FORT GENERAL STORE");
    screen_println("===================================");
    screen_println("(PRICES ARE HIGHER OUT HERE!)");
    screen_println("");
    printf("YOU HAVE $%d.\n\n", game.cash);

    if (game.cash <= 0) {
        screen_println("YOU HAVE NO MONEY TO SPEND.");
        screen_wait_key();
        return;
    }

    screen_print("WANT TO BUY SUPPLIES? (Y/N) ");
    c = screen_get_key();
    printf("%c\n", c);
    if (c != 'y' && c != 'Y') return;

    // Oxen repairs
    screen_println("");
    screen_print("REPAIR OXEN TEAM? (Y/N) ");
    c = screen_get_key();
    printf("%c\n", c);
    if (c == 'y' || c == 'Y') {
        spent = ask_spend("OXEN REPAIRS", 0, 0);
        game.cash -= spent;
        game.oxen += spent;  // repairs add to oxen health
    }

    // Food (costs more at fort: roughly double)
    if (game.cash > 0) {
        screen_println("");
        screen_print("BUY FOOD? (Y/N) ");
        c = screen_get_key();
        printf("%c\n", c);
        if (c == 'y' || c == 'Y') {
            screen_println("FOOD COSTS ABOUT $2/LB HERE.");
            spent = ask_spend("FOOD", 0, 0);
            game.cash -= spent;
            game.food += (spent / 2);  // half value at fort
        }
    }

    // Ammo
    if (game.cash > 0) {
        screen_println("");
        screen_print("BUY AMMUNITION? (Y/N) ");
        c = screen_get_key();
        printf("%c\n", c);
        if (c == 'y' || c == 'Y') {
            screen_println("$2 PER BOX OF 50 ROUNDS.");
            spent = ask_spend("AMMUNITION", 0, 0);
            game.cash -= spent;
            game.ammo += (spent * 25);  // half value
        }
    }

    // Clothing
    if (game.cash > 0) {
        screen_println("");
        screen_print("BUY CLOTHING? (Y/N) ");
        c = screen_get_key();
        printf("%c\n", c);
        if (c == 'y' || c == 'Y') {
            spent = ask_spend("CLOTHING", 0, 0);
            game.cash -= spent;
            game.clothing += (spent / 2);
        }
    }

    // Misc
    if (game.cash > 0) {
        screen_println("");
        screen_print("BUY MISC SUPPLIES? (Y/N) ");
        c = screen_get_key();
        printf("%c\n", c);
        if (c == 'y' || c == 'Y') {
            spent = ask_spend("MISCELLANEOUS SUPPLIES", 0, 0);
            game.cash -= spent;
            game.misc_supplies += (spent / 2);
        }
    }

    // See a doctor?
    if (game.cash >= 20 && (game.sick || game.party_health < 60)) {
        screen_println("");
        screen_println("THERE'S A DOCTOR HERE.");
        screen_print("SEE THE DOCTOR? $20 (Y/N) ");
        c = screen_get_key();
        printf("%c\n", c);
        if (c == 'y' || c == 'Y') {
            game.cash -= 20;
            game.sick = false;
            game.party_health += 25;
            if (game.party_health > 100) game.party_health = 100;
            screen_println("THE DOCTOR PATCHED YOU UP!");
        }
    }

    screen_println("");
    printf("YOU NOW HAVE $%d.\n", game.cash);
    screen_wait_key();
}