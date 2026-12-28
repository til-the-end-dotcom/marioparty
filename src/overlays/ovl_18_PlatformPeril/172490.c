// Platform Peril: random numbers that the game never asks for.
#include "common.h"
#include "PlatformPeril.h"

s32 platformPeril_RandomSeed = 0xA6B99CD;

// Unused in the game: sets the start of the random numbers.
void platformPeril_RandomSeedSet(s32 seed) {
    platformPeril_RandomSeed = seed;
}

// Unused in the game: returns a random number.
u32 platformPeril_Random(void) {
    u32 x;

    x = (platformPeril_RandomSeed << 2) + 2;
    x *= x + 1;
    x >>= 2;
    platformPeril_RandomSeed = x;
    return x;
}
