// game.h - Oregon Trail C64 - Core game state and constants
// oscar64 cross-compiler for C64
// Ported from the 1978 Creative Computing BASIC version

#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

// ============================================================
// Game Constants
// ============================================================

#define TOTAL_TRAIL_MILES    2040
#define MILES_PER_TURN       200  // approximate, varies
#define MAX_PARTY_MEMBERS      5
#define NUM_LANDMARKS         16
#define NUM_LANDMARKS_ACTUAL  17

// Spending categories at fort
#define CAT_OXEN        0
#define CAT_FOOD        1
#define CAT_AMMO        2
#define CAT_CLOTHING    3
#define CAT_MISC        4

// Event types for random encounters
#define EVT_NONE              0
#define EVT_WAGON_BREAK       1
#define EVT_ILLNESS           2
#define EVT_BAD_WEATHER       3
#define EVT_BANDITS           4
#define EVT_WILD_ANIMALS      5
#define EVT_LOST_TRAIL        6
#define EVT_RIVER_CROSSING    7
#define EVT_HEAVY_FOG         8
#define EVT_POISONED_WATER    9
#define EVT_ROUGH_TRAIL      10
#define EVT_HAIL_STORM       11
#define EVT_FIRE              12
#define EVT_OX_INJURY        13
#define EVT_THIEF            14
#define EVT_COLD_WEATHER     15
#define EVT_FIND_WAGON       16

// Hunting results
#define HUNT_MISS           0
#define HUNT_POOR           1
#define HUNT_FAIR           2
#define HUNT_GOOD           3

// Game phases / screens
#define PHASE_TITLE         0
#define PHASE_INSTRUCTIONS  1
#define PHASE_SHOPPING      2
#define PHASE_TRAVELING     3
#define PHASE_FORT          4
#define PHASE_HUNTING       5
#define PHASE_RIVER         6
#define PHASE_EVENT         7
#define PHASE_GAMEOVER      8
#define PHASE_WIN           9

// Difficulty / shooting expertise (from original BASIC)
#define SHOOT_ACE           1  // best
#define SHOOT_GOOD          2
#define SHOOT_FAIR          3
#define SHOOT_POOR          4
#define SHOOT_GREENHORN     5

// Eating levels
#define EAT_POORLY          1
#define EAT_MODERATELY      2
#define EAT_WELL            3

// ============================================================
// Landmark data
// ============================================================
typedef struct {
    const char *name;
    uint16_t    mile_marker;  // distance from Independence, MO
    bool        has_fort;     // can you stop at a fort here?
    bool        has_river;    // river crossing required?
} Landmark;

// ============================================================
// Game State
// ============================================================
typedef struct {
    // Resources
    int16_t cash;          // dollars remaining
    int16_t oxen;          // oxen team condition (higher=better)
    int16_t food;          // pounds of food
    int16_t ammo;          // rounds of ammunition
    int16_t clothing;      // sets of clothing
    int16_t misc_supplies; // spare parts, etc.

    // Travel
    uint16_t mileage;      // total miles traveled
    uint8_t  turn_number;  // current turn (0-based)
    uint8_t  date_month;   // 1=March .. 9=November (travel season)
    uint8_t  date_day;     // day within the two-week turn

    // Health / party
    bool     party_alive[MAX_PARTY_MEMBERS];
    uint8_t  party_health; // overall health 0=dead, higher=better
    uint8_t  injuries;     // count of injuries
    bool     sick;         // is someone ill?

    // Shooting
    uint8_t  shoot_skill;  // 1-5, SHOOT_ACE to SHOOT_GREENHORN

    // Eating
    uint8_t  eat_level;    // EAT_POORLY, EAT_MODERATELY, EAT_WELL

    // Flags
    bool     at_fort;
    bool     game_over;
    bool     won;
    uint8_t  phase;        // current game phase

    // South Pass special flags (from original)
    bool     south_pass_visited;
    bool     chose_blue_mountains;

    // Misc counters for events
    uint8_t  blizzard_counter;
    uint8_t  illness_counter;
    bool     has_doctor;

} GameState;

// ============================================================
// Global game state (extern, defined in main.c)
// ============================================================
extern GameState game;
extern const Landmark landmarks[];

// ============================================================
// Function prototypes from each module
// ============================================================

// main.c
void game_init(void);

// screen.c - text UI (will be replaced/augmented with graphics)
void screen_init(void);
void screen_clear(void);
void screen_set_color(uint8_t bg, uint8_t border, uint8_t text);
void screen_print_at(uint8_t x, uint8_t y, const char *text);
void screen_print(const char *text);
void screen_println(const char *text);
void screen_print_number(int16_t num);
void screen_wait_key(void);
char screen_get_key(void);
uint8_t screen_get_number(void);
void screen_get_string(char *buf, uint8_t maxlen);
void screen_status_bar(void);

// title.c
void title_show(void);
void instructions_show(void);

// shop.c
void shop_initial(void);
void shop_fort(void);

// travel.c
void travel_turn(void);
void travel_choose_action(void);
uint16_t travel_calc_miles(void);
void travel_update_date(void);
bool travel_check_landmark(void);
void travel_show_status(void);

// events.c
uint8_t event_generate(void);
void    event_execute(uint8_t event_type);
void    event_riders(void);
void    event_illness(void);
void    event_wagon_break(void);
void    event_bad_weather(void);
void    event_river_crossing(void);
void    event_bandits(void);

// hunting.c
void    hunt_begin(void);
uint8_t hunt_shoot(void);   // returns food gained
void    hunt_result(uint8_t food_gained);

// death.c
void death_check(void);
void death_member(uint8_t member_index);
void death_final(void);
void death_epitaph(void);

// win.c
void win_check(void);
void win_show(void);
void win_score(void);

// util.c
uint8_t  rand_range(uint8_t min, uint8_t max);
uint16_t rand16(void);
bool     rand_percent(uint8_t chance);  // true if random < chance%

#endif // GAME_H