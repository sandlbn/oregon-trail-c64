#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include <stdint.h>

// ============================================================
// Game Constants
// ============================================================

#define TOTAL_TRAIL_MILES    2040
#define MAX_PARTY_MEMBERS      5
#define MAX_NAME_LEN           9
#define NUM_LANDMARKS         30

// ============================================================
// Terrain types (affects visuals + events)
// ============================================================
#define TERRAIN_PRAIRIE      0
#define TERRAIN_PLAINS       1
#define TERRAIN_HILLS        2
#define TERRAIN_MOUNTAINS    3
#define TERRAIN_DESERT       4
#define TERRAIN_FOREST       5
#define TERRAIN_RIVER_VALLEY 6

// ============================================================
// Weather types
// ============================================================
#define WEATHER_FAIR         0
#define WEATHER_WARM         1
#define WEATHER_HOT          2
#define WEATHER_COOL         3
#define WEATHER_COLD         4
#define WEATHER_RAINY        5
#define WEATHER_SNOWY        6
#define WEATHER_FOGGY        7

// ============================================================
// Travel pace
// ============================================================
#define PACE_STOPPED         0
#define PACE_STEADY          1
#define PACE_STRENUOUS       2
#define PACE_GRUELING        3

// ============================================================
// Food rations
// ============================================================
#define RATIONS_FILLING      1
#define RATIONS_MEAGER       2
#define RATIONS_BAREBONES    3

// ============================================================
// Shooting expertise
// ============================================================
#define SHOOT_ACE            1
#define SHOOT_GOOD           2
#define SHOOT_FAIR           3
#define SHOOT_POOR           4
#define SHOOT_GREENHORN      5

// ============================================================
// Game phases
// ============================================================
#define PHASE_TITLE          0
#define PHASE_INSTRUCTIONS   1
#define PHASE_SHOPPING       2
#define PHASE_TRAVELING      3
#define PHASE_FORT           4
#define PHASE_HUNTING        5
#define PHASE_RIVER          6
#define PHASE_EVENT          7
#define PHASE_GAMEOVER       8
#define PHASE_WIN            9
#define PHASE_MAP           10
#define PHASE_REST          11

// ============================================================
// Spending categories at fort
// ============================================================
#define CAT_OXEN        0
#define CAT_FOOD        1
#define CAT_AMMO        2
#define CAT_CLOTHING    3
#define CAT_MISC        4

// ============================================================
// Event types
// ============================================================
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
#define EVT_INDIAN_HELP      17
#define EVT_BERRY_PICKING    18
#define EVT_BUFFALO_CHIPS    19
#define EVT_GRAVE_MARKER     20
#define EVT_BROKEN_WHEEL     21
#define EVT_BROKEN_AXLE      22
#define EVT_BROKEN_TONGUE    23

// ============================================================
// Hunting results
// ============================================================
#define HUNT_MISS           0
#define HUNT_POOR           1
#define HUNT_FAIR           2
#define HUNT_GOOD           3

// ============================================================
// Landmark flags (bitfield)
// ============================================================
#define LM_FORT         0x01   // Has a fort/store
#define LM_RIVER        0x02   // River crossing required
#define LM_SPLIT        0x04   // Route choice available
#define LM_LANDMARK     0x08   // Notable landmark (show description)
#define LM_TOWN         0x10   // Settlement/town

// ============================================================
// Landmark data
// ============================================================
typedef struct {
    const char *name;          // Place name (uppercase)
    uint16_t    mile_marker;   // Distance from Independence
    uint8_t     flags;         // LM_ bitfield
    uint8_t     terrain;       // TERRAIN_* constant
    const char *description;   // Short flavor text
} Landmark;

// ============================================================
// Party member
// ============================================================
typedef struct {
    char    name[MAX_NAME_LEN + 1];
    uint8_t health;        // 0=dead, 1-100
    bool    alive;
    uint8_t sick_days;     // 0=healthy, >0 = days remaining
    uint8_t illness_type;  // Which illness (0=none)
} PartyMember;

// ============================================================
// Illness types
// ============================================================
#define ILL_NONE         0
#define ILL_TYPHOID      1
#define ILL_CHOLERA      2
#define ILL_MEASLES      3
#define ILL_DYSENTERY    4
#define ILL_SNAKEBITE    5
#define ILL_BROKEN_ARM   6
#define ILL_FEVER        7
#define ILL_EXHAUSTION   8

// ============================================================
// Game State
// ============================================================
typedef struct {
    // Resources
    int16_t cash;
    int16_t oxen;          // Oxen team condition (higher=better)
    int16_t food;          // Pounds of food
    int16_t ammo;          // Rounds of ammunition
    int16_t clothing;      // Sets of clothing
    int16_t misc_supplies; // Spare wagon parts

    // Wagon parts tracking
    uint8_t wheels;        // Spare wheels (0-3)
    uint8_t axles;         // Spare axles (0-3)
    uint8_t tongues;       // Spare tongues (0-3)

    // Travel
    uint16_t mileage;      // Total miles traveled
    uint8_t  current_landmark;  // Index into landmarks[] (last passed)
    uint8_t  turn_number;
    uint8_t  date_month;   // 3=March .. 12=December
    uint8_t  date_day;     // 1-30
    uint16_t total_days;

    // Pace and rations
    uint8_t  pace;         // PACE_STEADY, STRENUOUS, GRUELING
    uint8_t  rations;      // RATIONS_FILLING, MEAGER, BAREBONES

    // Party
    PartyMember party[MAX_PARTY_MEMBERS];
    uint8_t  party_health; // Overall group health 0-100

    // Shooting
    uint8_t  shoot_skill;

    // Weather
    uint8_t  weather;      // Current WEATHER_* type

    // Flags
    bool     at_fort;
    bool     game_over;
    bool     won;
    uint8_t  phase;

    // Route choice flags
    bool     south_pass_visited;
    bool     chose_barlow_road;   // Barlow Rd vs Columbia River raft
    uint8_t  days_resting;

    // Misc counters
    uint8_t  blizzard_counter;
    bool     sick;
    uint8_t  illness_counter;
    uint8_t  injuries;
    bool     has_doctor;

} GameState;

// ============================================================
// Globals
// ============================================================
extern GameState game;
extern const Landmark landmarks[];

// ============================================================
// Module prototypes
// ============================================================

// main.c
void game_init(void);

// screen.c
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
int16_t screen_get_number16(void);
void screen_get_string(char *buf, uint8_t maxlen);
void screen_status_bar(void);

// title.c
void title_show(void);
void instructions_show(void);
void party_name_setup(void);

// shop.c
void shop_initial(void);
void shop_fort(void);

// travel.c
void travel_turn(void);
void travel_choose_action(void);
uint16_t travel_calc_miles(void);
void travel_update_date(uint8_t days);
bool travel_check_landmark(void);
void travel_show_status(void);
void travel_rest(void);
void travel_check_supplies(void);
void travel_change_pace(void);
void travel_change_rations(void);
void travel_talk_to_people(void);

// map.c
void map_show(void);

// events.c
uint8_t event_generate(void);
void    event_execute(uint8_t event_type);
void    event_riders(void);
void    event_illness(void);
void    event_wagon_break(void);
void    event_bad_weather(void);
void    event_river_crossing(void);
void    event_bandits(void);
void    event_trading(void);

// hunting.c
void    hunt_begin(void);
uint8_t hunt_shoot(void);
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

// weather.c
void weather_update(void);
const char *weather_name(uint8_t w);

// util.c
uint8_t  rand_range(uint8_t min, uint8_t max);
uint16_t rand16(void);
bool     rand_percent(uint8_t chance);

#endif // GAME_H