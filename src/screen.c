// screen.c - Oregon Trail C64 - Text UI layer
// All screen I/O goes through here so it can be replaced with
// graphics routines later without touching game logic.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <conio.h>
#include <c64/vic.h>

#include "game.h"

// Month names for the date display
static const char * const month_names[] = {
    "", "", "",
    "MARCH", "APRIL", "MAY", "JUNE", "JULY",
    "AUGUST", "SEPTEMBER", "OCTOBER", "NOVEMBER", "DECEMBER"
};

// ============================================================
// Screen initialization
// ============================================================
void screen_init(void)
{
    // Stay in default uppercase/graphics mode
    // All game strings should use UPPERCASE text

    // Set colors
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;

    // Set text color via address 646 (current char color)
    *(volatile char *)0x0286 = 1; // white text

    // Clear screen
    screen_clear();
}

// ============================================================
// Clear screen
// ============================================================
void screen_clear(void)
{
    // Use KERNAL clear screen
    printf("\x93"); // PETSCII clear screen
}

// ============================================================
// Set colors
// ============================================================
void screen_set_color(uint8_t bg, uint8_t border, uint8_t text)
{
    vic.color_border = border;
    vic.color_back   = bg;
    *(volatile char *)0x0286 = text;
}

// ============================================================
// Print at position
// ============================================================
void screen_print_at(uint8_t x, uint8_t y, const char *text)
{
    // Move cursor using KERNAL
    // gotoxy from conio.h
    gotoxy(x, y);
    printf("%s", text);
}

// ============================================================
// Print helpers
// ============================================================
void screen_print(const char *text)
{
    printf("%s", text);
}

void screen_println(const char *text)
{
    printf("%s\n", text);
}

void screen_print_number(int16_t num)
{
    printf("%d", num);
}

// ============================================================
// Wait for any keypress
// ============================================================
void screen_wait_key(void)
{
    screen_println("");
    screen_print("PRESS ANY KEY...");
    // Wait for key
    while (!kbhit()) {}
    getch();
}

// ============================================================
// Get a single key (blocking)
// ============================================================
char screen_get_key(void)
{
    while (!kbhit()) {}
    return getch();
}

// ============================================================
// Get a number (1-3 digit, blocking with echo)
// ============================================================
uint8_t screen_get_number(void)
{
    char buf[8];
    uint8_t i = 0;
    char c;

    memset(buf, 0, sizeof(buf));

    while (true) {
        c = getch();
        if (c == '\r' || c == '\n') {
            printf("\n");
            break;
        }
        if (c == 0x14 && i > 0) { // DEL key in PETSCII
            i--;
            buf[i] = 0;
            printf("\x14"); // backspace
            continue;
        }
        if (c >= '0' && c <= '9' && i < 6) {
            buf[i++] = c;
            printf("%c", c);
        }
    }

    if (i == 0) return 0;
    return (uint8_t)atoi(buf);
}

// ============================================================
// Get a string input
// ============================================================
void screen_get_string(char *buf, uint8_t maxlen)
{
    uint8_t i = 0;
    char c;

    memset(buf, 0, maxlen);

    while (true) {
        c = getch();
        if (c == '\r' || c == '\n') {
            printf("\n");
            break;
        }
        if (c == 0x14 && i > 0) {
            i--;
            buf[i] = 0;
            printf("\x14");
            continue;
        }
        if (i < maxlen - 1 && c >= 32) {
            buf[i++] = c;
            printf("%c", c);
        }
    }
}

// ============================================================
// Status bar - shown during travel
// ============================================================
void screen_status_bar(void)
{
    printf("--------------------------------\n");

    // Date
    if (game.date_month >= 3 && game.date_month <= 12) {
        printf("DATE: %s %d, 1848\n",
               month_names[game.date_month], game.date_day);
    }

    // Weather / health indicator
    printf("MILES TRAVELED: %u\n", game.mileage);
    printf("CASH: $%d\n", game.cash);
    printf("FOOD: %d LBS\n", game.food);
    printf("AMMO: %d ROUNDS\n", game.ammo);
    printf("CLOTHING: %d SETS\n", game.clothing);
    printf("OXEN HEALTH: %d\n", game.oxen);
    printf("MISC SUPPLIES: %d\n", game.misc_supplies);

    // Party health
    printf("PARTY HEALTH: ");
    if (game.party_health > 80)
        printf("GOOD\n");
    else if (game.party_health > 50)
        printf("FAIR\n");
    else if (game.party_health > 25)
        printf("POOR\n");
    else
        printf("VERY POOR!\n");

    printf("--------------------------------\n");
}