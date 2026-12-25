#ifndef GAME_RANDOM_H
#define GAME_RANDOM_H
// A generator of random numbers of its own; the functions Rand__* and RandRange take the address of its state.
#include "port/types.h"
#include "game/check.h"
#include "game/functions.h"

struct Random {
    S32 seed;

    Random(int value);      // -1 takes the seed from rand()
    float Range(float lo, float hi) { return RandRange(&seed, lo, hi); }
};
SIZE_CHECK(Random, 4);

#endif
