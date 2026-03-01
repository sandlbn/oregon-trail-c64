#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <c64/vic.h>
#include "game.h"
#include "gfx.h"

GameState game;

// 30 landmarks - short descriptions to save RAM
const Landmark landmarks[] = {
//   name                    mile  flags           terrain        desc
    {"INDEPENDENCE, MO",       0, LM_TOWN|LM_FORT, TERRAIN_PRAIRIE, "JUMPING-OFF POINT"},
    {"KANSAS RIVER",         102, LM_RIVER,        TERRAIN_PRAIRIE, ""},
    {"ALCOVE SPRING",        155, LM_LANDMARK,     TERRAIN_PRAIRIE, "BEAUTIFUL CAMPSITE"},
    {"BIG BLUE RIVER",       185, LM_RIVER,        TERRAIN_PRAIRIE, ""},
    {"FORT KEARNEY",         304, LM_FORT|LM_LANDMARK, TERRAIN_PLAINS, "MILITARY POST"},
    {"PLATTE RIVER",         400, LM_LANDMARK,     TERRAIN_PLAINS,  "WIDE SHALLOW RIVER"},
    {"ASH HOLLOW",           490, LM_LANDMARK,     TERRAIN_HILLS,   "STEEP DESCENT"},
    {"COURTHOUSE ROCK",      520, LM_LANDMARK,     TERRAIN_PLAINS,  "TOWERING FORMATION"},
    {"CHIMNEY ROCK",         554, LM_LANDMARK,     TERRAIN_PLAINS,  "FAMOUS SPIRE"},
    {"SCOTTS BLUFF",         585, LM_LANDMARK,     TERRAIN_HILLS,   "STEEP BLUFFS"},
    {"FORT LARAMIE",         640, LM_FORT|LM_LANDMARK, TERRAIN_HILLS, "REST STOP"},
    {"REGISTER CLIFF",       680, LM_LANDMARK,     TERRAIN_HILLS,   "NAMES IN STONE"},
    {"INDEPENDENCE ROCK",    830, LM_LANDMARK,     TERRAIN_HILLS,   "GREAT REGISTER"},
    {"DEVILS GATE",          835, LM_LANDMARK,     TERRAIN_MOUNTAINS,"GRANITE CLEFT"},
    {"SOUTH PASS",           914, LM_LANDMARK|LM_SPLIT, TERRAIN_MOUNTAINS,"CONTINENTAL DIVIDE"},
    {"PACIFIC SPRINGS",      932, LM_LANDMARK,     TERRAIN_MOUNTAINS,"WATER FLOWS WEST"},
    {"FORT BRIDGER",        1020, LM_FORT,         TERRAIN_MOUNTAINS,"TRADING POST"},
    {"SODA SPRINGS",        1120, LM_LANDMARK,     TERRAIN_MOUNTAINS,"MINERAL SPRINGS"},
    {"FORT HALL",           1220, LM_FORT|LM_LANDMARK, TERRAIN_DESERT,"HBC POST"},
    {"SNAKE RIVER",         1330, LM_RIVER|LM_LANDMARK, TERRAIN_DESERT,"DEEP CANYON"},
    {"3 ISLAND CROSSING",   1370, LM_RIVER,        TERRAIN_DESERT,  ""},
    {"FORT BOISE",          1430, LM_FORT,         TERRAIN_DESERT,  "LAST SUPPLY STOP"},
    {"BLUE MOUNTAINS",      1600, LM_LANDMARK,     TERRAIN_MOUNTAINS,"STEEP RANGES"},
    {"GRANDE RONDE",        1630, LM_LANDMARK,     TERRAIN_FOREST,  "GREEN VALLEY"},
    {"WHITMAN MISSION",     1690, LM_LANDMARK,     TERRAIN_HILLS,   "SMALL MISSION"},
    {"FORT WALLA WALLA",    1720, LM_FORT,         TERRAIN_HILLS,   "RIVER POST"},
    {"THE DALLES",          1830, LM_RIVER|LM_SPLIT, TERRAIN_RIVER_VALLEY,"DANGEROUS RAPIDS"},
    {"BARLOW PASS",         1900, LM_LANDMARK,     TERRAIN_MOUNTAINS,"TOLL ROAD"},
    {"OREGON CITY",         2000, LM_TOWN,         TERRAIN_FOREST,  "END OF THE TRAIL"},
    {"WILLAMETTE VALLEY",   2040, LM_TOWN,         TERRAIN_FOREST,  "YOUR NEW HOME"},
};

// Trail talk
static const char * const trail_talk[] = {
    "REACH INDEPENDENCE ROCK BY\nJULY 4 OR RISK WINTER!",
    "WATCH FOR CHOLERA ALONG\nTHE PLATTE. BOIL WATER!",
    "THE SNAKE RIVER IS THE\nMOST DANGEROUS CROSSING.",
    "PACK EXTRA CLOTHING FOR\nTHE BLUE MOUNTAINS.",
    "BUY SUPPLIES NOW.\nPRICES ONLY GO UP.",
    "DONT OVERLOAD YOUR WAGON.\nYOUR OXEN WILL THANK YOU.",
    "FOLLOW THE RIVER AND\nYOU WONT GET LOST.",
    "DYSENTERY IS THE BIGGEST\nKILLER. BOIL YOUR WATER!",
};
#define NUM_TALK_STRINGS 8

const char *get_trail_talk(void)
{
    return trail_talk[rand_range(0, NUM_TALK_STRINGS - 1)];
}

void game_init(void)
{
    uint8_t i;
    memset(&game, 0, sizeof(GameState));

    game.cash          = 800;
    game.date_month    = 3;
    game.date_day      = 1;
    game.pace          = PACE_STEADY;
    game.rations       = RATIONS_FILLING;
    game.party_health  = 100;
    game.shoot_skill   = SHOOT_FAIR;
    game.phase         = PHASE_TITLE;

    for (i = 0; i < MAX_PARTY_MEMBERS; i++) {
        game.party[i].health = 100;
        game.party[i].alive = true;
    }
    strcpy(game.party[0].name, "LEADER");
    strcpy(game.party[1].name, "SARAH");
    strcpy(game.party[2].name, "JAMES");
    strcpy(game.party[3].name, "EMILY");
    strcpy(game.party[4].name, "WILLIAM");
}

int main(void)
{
    screen_init();
    gfx_init();

    while (true) {
        game_init();
        title_show();
        instructions_show();
        party_name_setup();

        // Shooting skill
        screen_clear();
        screen_println("HOW GOOD A SHOT ARE YOU?");
        screen_println("");
        screen_println("  1 - ACE MARKSMAN");
        screen_println("  2 - GOOD SHOT");
        screen_println("  3 - FAIR SHOT");
        screen_println("  4 - POOR SHOT");
        screen_println("  5 - SHAKY HANDS");
        screen_println("");
        screen_print("YOUR CHOICE: ");
        game.shoot_skill = screen_get_number();
        if (game.shoot_skill < 1) game.shoot_skill = 1;
        if (game.shoot_skill > 5) game.shoot_skill = 5;

        shop_initial();

        game.phase = PHASE_TRAVELING;
        while (!game.game_over && !game.won) {
            travel_turn();
        }

        if (game.won) {
            win_show();
        } else {
            death_final();
        }

        screen_println("");
        screen_println("PLAY AGAIN? (Y/N)");
        if (screen_get_key() != 'Y') break;
    }

    screen_clear();
    screen_println("THANKS FOR PLAYING!");
    return 0;
}