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

// Pace names
static const char * const pace_names[] = {
    "STOPPED", "STEADY", "STRENUOUS", "GRUELING"
};

// Rations names
static const char * const rations_names[] = {
    "", "FILLING", "MEAGER", "BARE BONES"
};

// Health description
static const char *health_str(uint8_t h)
{
    if (h > 80) return "GOOD";
    if (h > 55) return "FAIR";
    if (h > 30) return "POOR";
    if (h > 10) return "VERY POOR";
    return "CRITICAL";
}

// Weather description
const char *weather_name(uint8_t w)
{
    switch (w) {
        case WEATHER_FAIR:  return "FAIR";
        case WEATHER_WARM:  return "WARM";
        case WEATHER_HOT:   return "HOT";
        case WEATHER_COOL:  return "COOL";
        case WEATHER_COLD:  return "COLD";
        case WEATHER_RAINY: return "RAINY";
        case WEATHER_SNOWY: return "SNOWY";
        case WEATHER_FOGGY: return "FOGGY";
        default: return "FAIR";
    }
}

// ============================================================
// Screen initialization
// ============================================================
void screen_init(void)
{
    vic.color_border = VCOL_BLUE;
    vic.color_back   = VCOL_BLACK;
    *(volatile char *)0x0286 = 1; // white text
    screen_clear();
}

void screen_clear(void)
{
    printf("\x93");
}

void screen_set_color(uint8_t bg, uint8_t border, uint8_t text)
{
    vic.color_border = border;
    vic.color_back   = bg;
    *(volatile char *)0x0286 = text;
}

void screen_print_at(uint8_t x, uint8_t y, const char *text)
{
    gotoxy(x, y);
    printf("%s", text);
}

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
// Get a number (1-6 digit, blocking with echo)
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
        if (c == 0x14 && i > 0) {
            i--;
            buf[i] = 0;
            printf("\x14");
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
// Get a larger number (16-bit)
// ============================================================
int16_t screen_get_number16(void)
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
        if (c == 0x14 && i > 0) {
            i--;
            buf[i] = 0;
            printf("\x14");
            continue;
        }
        if (c >= '0' && c <= '9' && i < 6) {
            buf[i++] = c;
            printf("%c", c);
        }
    }
    if (i == 0) return 0;
    return (int16_t)atoi(buf);
}

// ============================================================
// Get a string input
// ============================================================
void screen_get_string(char *buf, uint8_t maxlen)
{
    uint8_t i = 0;
    char c;

    memset(buf, 0, maxlen + 1);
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
        if (i < maxlen && c >= 32) {
            // Convert to uppercase for PETSCII display
            if (c >= 'a' && c <= 'z') c -= 32;
            buf[i++] = c;
            printf("%c", c);
        }
    }
}

// ============================================================
// Status bar - Oregon Trail II style with landmark info
// ============================================================
void screen_status_bar(void)
{
    uint8_t lm = game.current_landmark;
    uint8_t next_lm = lm + 1;
    uint16_t miles_to_next;

    // Show current location and date
    if (lm < NUM_LANDMARKS) {
        printf("  %s\n", landmarks[lm].name);
    }
    if (game.date_month >= 3 && game.date_month <= 12) {
        printf("  %s %d, 1848\n",
               month_names[game.date_month], game.date_day);
    }
    screen_println("");

    // Distance info
    if (next_lm < NUM_LANDMARKS) {
        miles_to_next = landmarks[next_lm].mile_marker - game.mileage;
        printf("NEXT: %s\n", landmarks[next_lm].name);
        printf("  %u MILES AHEAD\n", miles_to_next);
    }
    printf("TOTAL MILES: %u / %u\n", game.mileage, TOTAL_TRAIL_MILES);
    screen_println("");

    // Compact status block
    printf("WEATHER: %s\n", weather_name(game.weather));
    printf("HEALTH:  %s\n", health_str(game.party_health));
    printf("PACE:    %s\n", pace_names[game.pace]);
    printf("RATIONS: %s\n", rations_names[game.rations]);
}