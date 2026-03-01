#include <stdio.h>
#include "game.h"

// ============================================================
// Map display - shows trail progress
// ============================================================
void map_show(void)
{
    uint8_t pos;
    uint8_t i, lm;
    uint8_t start;
    uint8_t lm_col;
    int16_t dist;
    bool is_landmark, is_fort, is_river;
    char marker;

    screen_clear();
    screen_println("=== TRAIL MAP ===");
    screen_println("");

    pos = (uint8_t)(game.mileage / 52);
    if (pos > 38) pos = 38;

    // State labels row
    screen_println(" MO  KS  NE       WY      ID    OR");

    // Trail line with landmarks marked
    for (i = 0; i < 40; i++) {
        is_landmark = false;
        is_fort = false;
        is_river = false;

        for (lm = 0; lm < NUM_LANDMARKS; lm++) {
            lm_col = (uint8_t)(landmarks[lm].mile_marker / 52);
            if (lm_col == i) {
                if (landmarks[lm].flags & LM_FORT) is_fort = true;
                if (landmarks[lm].flags & LM_RIVER) is_river = true;
                if (landmarks[lm].flags & LM_LANDMARK) is_landmark = true;
            }
        }

        if (i == pos) {
            printf("@");
        } else if (is_fort) {
            printf("F");
        } else if (is_river) {
            printf("~");
        } else if (is_landmark) {
            printf("*");
        } else {
            printf("-");
        }
    }
    printf("\n");

    screen_println("@ YOU  F FORT  ~ RIVER  * LANDMARK");
    screen_println("");
    screen_println("KEY LANDMARKS:");

    start = 0;
    if (game.current_landmark > 2) start = game.current_landmark - 2;

    for (i = start; i < NUM_LANDMARKS && i < start + 8; i++) {
        if (i < game.current_landmark) marker = ' ';
        else if (i == game.current_landmark) marker = '>';
        else marker = ' ';

        dist = (int16_t)landmarks[i].mile_marker - (int16_t)game.mileage;

        if (dist <= 0) {
            printf("%c %-20s PASSED\n", marker, landmarks[i].name);
        } else {
            printf("%c %-20s %d MI\n", marker, landmarks[i].name, dist);
        }
    }

    screen_println("");
    printf("TOTAL: %u / %u MILES\n", game.mileage, TOTAL_TRAIL_MILES);
    screen_wait_key();
}