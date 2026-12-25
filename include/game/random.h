#ifndef GAME_RANDOM_H
#define GAME_RANDOM_H
// A generator of random numbers of its own; the functions Rand__* and RandRange take the address of its state.
#include "port/types.h"
#include "game/check.h"
#include "game/functions.h"

struct RandomSource {
    S32 seed;

    RandomSource(int value);      // -1 takes the seed from rand()
    float Range(float lo, float hi) { return RandRange(&seed, lo, hi); }
};
SIZE_CHECK(RandomSource, 4);

#endif
