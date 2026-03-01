// util.c - Oregon Trail C64 - Utility functions
// Random number generation and helpers

#include <stdlib.h>
#include <c64/cia.h>
#include "game.h"

// ============================================================
// Seed the RNG from CIA timers (hardware entropy on C64)
// The CIA timers free-run and give different values each time.
// oscar64: cia1.ta and cia2.ta are volatile word (16-bit)
// ============================================================
static bool rng_seeded = false;

static void seed_rng(void)
{
    if (!rng_seeded) {
        unsigned seed;
        seed = cia1.ta ^ cia2.ta;
        seed ^= cia1.tb ^ cia2.tb;
        if (seed == 0) seed = 12345;
        srand(seed);
        rng_seeded = true;
    }
}

// ============================================================
// Random number in range [min, max] inclusive
// ============================================================
uint8_t rand_range(uint8_t min, uint8_t max)
{
    seed_rng();
    if (min >= max) return min;
    return min + (rand() % (max - min + 1));
}

// ============================================================
// 16-bit random number
// ============================================================
uint16_t rand16(void)
{
    seed_rng();
    return (uint16_t)rand();
}

// ============================================================
// Random percentage check
// Returns true if random value is less than chance%
// e.g., rand_percent(30) = 30% chance of returning true
// ============================================================
bool rand_percent(uint8_t chance)
{
    seed_rng();
    return (rand() % 100) < chance;
}