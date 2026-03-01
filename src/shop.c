#include <stdio.h>
#include "game.h"

static int16_t ask_spend(const char *item, int16_t min_val)
{
    int16_t amount;
    while (true) {
        printf("%s? $", item);
        amount = screen_get_number16();
        if (amount < min_val) { printf("NEED $%d+\n", min_val); continue; }
        if (amount > game.cash) { printf("ONLY HAVE $%d!\n", game.cash); continue; }
        return amount;
    }
}

void shop_initial(void)
{
    int16_t spent;

    screen_clear();
    screen_println("===========================");
    screen_println("  MATTS GENERAL STORE");
    screen_println("  INDEPENDENCE, MISSOURI");
    screen_println("===========================");
    printf("YOU HAVE $%d.\n\n", game.cash);

    screen_println("OXEN ($200-$300 RECOMMENDED)");
    spent = ask_spend("OXEN", 100);
    game.cash -= spent; game.oxen = spent;

    printf("\n$%d LEFT.\n", game.cash);
    screen_println("FOOD ($1/LB)");
    spent = ask_spend("FOOD", 0);
    game.cash -= spent; game.food = spent;

    printf("\n$%d LEFT.\n", game.cash);
    screen_println("AMMO ($1 = 50 ROUNDS)");
    spent = ask_spend("AMMO", 0);
    game.cash -= spent; game.ammo = spent * 50;

    printf("\n$%d LEFT.\n", game.cash);
    screen_println("CLOTHING (NEED FOR COLD)");
    spent = ask_spend("CLOTHING", 0);
    game.cash -= spent; game.clothing = spent;

    printf("\n$%d LEFT.\n", game.cash);
    screen_println("SPARE PARTS (WAGON REPAIRS)");
    spent = ask_spend("PARTS", 0);
    game.cash -= spent; game.misc_supplies = spent;
    if (spent >= 30) { game.wheels = 1; game.axles = 1; game.tongues = 1; }
    else if (spent >= 20) { game.wheels = 1; game.axles = 1; }
    else if (spent >= 10) { game.wheels = 1; }

    printf("\nAFTER SHOPPING: $%d LEFT.\n", game.cash);
    screen_println("WAGON IS LOADED! GOOD LUCK!");
    screen_wait_key();
}

void shop_fort(void)
{
    int16_t spent;
    char c;
    uint8_t i;

    screen_clear();
    screen_println("=== FORT STORE ===");
    screen_println("(PRICES HIGHER HERE)");
    printf("YOU HAVE $%d.\n\n", game.cash);

    if (game.cash <= 0) { screen_println("NO MONEY."); screen_wait_key(); return; }

    screen_print("BUY SUPPLIES? (Y/N) ");
    c = screen_get_key(); printf("%c\n", c);
    if (c != 'Y') return;

    screen_print("REPAIR OXEN? (Y/N) ");
    c = screen_get_key(); printf("%c\n", c);
    if (c == 'Y') { spent = ask_spend("OXEN REPAIR", 0); game.cash -= spent; game.oxen += spent; }

    if (game.cash > 0) {
        screen_print("BUY FOOD? $2/LB (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y') { spent = ask_spend("FOOD", 0); game.cash -= spent; game.food += spent/2; }
    }

    if (game.cash > 0) {
        screen_print("BUY AMMO? (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y') { spent = ask_spend("AMMO", 0); game.cash -= spent; game.ammo += spent*25; }
    }

    if (game.cash > 0) {
        screen_print("BUY CLOTHING? (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y') { spent = ask_spend("CLOTHING", 0); game.cash -= spent; game.clothing += spent/2; }
    }

    if (game.cash >= 15) {
        screen_println("SPARE PARTS: WHEEL $15 AXLE $20");
        screen_print("BUY WHEEL? (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y' && game.cash >= 15) { game.cash -= 15; game.wheels++; }
        screen_print("BUY AXLE? (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y' && game.cash >= 20) { game.cash -= 20; game.axles++; }
    }

    if (game.cash >= 20 && game.party_health < 60) {
        screen_print("SEE DOCTOR? $20 (Y/N) ");
        c = screen_get_key(); printf("%c\n", c);
        if (c == 'Y') {
            game.cash -= 20;
            game.party_health += 25;
            if (game.party_health > 100) game.party_health = 100;
            for (i = 0; i < MAX_PARTY_MEMBERS; i++) {
                if (game.party[i].alive && game.party[i].sick_days > 0) {
                    game.party[i].sick_days = 0;
                    game.party[i].illness_type = ILL_NONE;
                    game.party[i].health += 20;
                    if (game.party[i].health > 100) game.party[i].health = 100;
                }
            }
            screen_println("DOCTOR HELPED!");
        }
    }

    printf("\nYOU HAVE $%d.\n", game.cash);
    screen_wait_key();
}