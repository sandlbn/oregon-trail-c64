// Weather depends on month, terrain, and randomness

#include <stdio.h>
#include "game.h"

// ============================================================
// Update weather for this turn
// ============================================================
void weather_update(void)
{
    uint8_t terrain = TERRAIN_PRAIRIE;
    uint8_t month = game.date_month;
    uint8_t roll = rand_range(1, 100);

    if (game.current_landmark < NUM_LANDMARKS)
        terrain = landmarks[game.current_landmark].terrain;

    // Spring (March-May)
    if (month >= 3 && month <= 5) {
        if (roll < 20)      game.weather = WEATHER_RAINY;
        else if (roll < 40) game.weather = WEATHER_COOL;
        else if (roll < 70) game.weather = WEATHER_FAIR;
        else                game.weather = WEATHER_WARM;
    }
    // Summer (June-August)
    else if (month >= 6 && month <= 8) {
        if (terrain == TERRAIN_DESERT) {
            if (roll < 50) game.weather = WEATHER_HOT;
            else           game.weather = WEATHER_WARM;
        } else if (terrain == TERRAIN_MOUNTAINS) {
            if (roll < 15)      game.weather = WEATHER_COOL;
            else if (roll < 30) game.weather = WEATHER_RAINY;
            else if (roll < 50) game.weather = WEATHER_FAIR;
            else                game.weather = WEATHER_WARM;
        } else {
            if (roll < 10)      game.weather = WEATHER_HOT;
            else if (roll < 20) game.weather = WEATHER_RAINY;
            else if (roll < 50) game.weather = WEATHER_FAIR;
            else                game.weather = WEATHER_WARM;
        }
    }
    // Fall (September-October)
    else if (month >= 9 && month <= 10) {
        if (terrain == TERRAIN_MOUNTAINS) {
            if (roll < 20)      game.weather = WEATHER_SNOWY;
            else if (roll < 40) game.weather = WEATHER_COLD;
            else if (roll < 60) game.weather = WEATHER_RAINY;
            else                game.weather = WEATHER_COOL;
        } else {
            if (roll < 15)      game.weather = WEATHER_COLD;
            else if (roll < 35) game.weather = WEATHER_RAINY;
            else if (roll < 60) game.weather = WEATHER_COOL;
            else                game.weather = WEATHER_FAIR;
        }
    }
    // Winter (November-December)
    else {
        if (roll < 40)      game.weather = WEATHER_SNOWY;
        else if (roll < 70) game.weather = WEATHER_COLD;
        else if (roll < 85) game.weather = WEATHER_FOGGY;
        else                game.weather = WEATHER_COOL;
    }
}