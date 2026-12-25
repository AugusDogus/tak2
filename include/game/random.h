#ifndef GAME_RANDOM_H
#define GAME_RANDOM_H
// A generator of random numbers. The functions Rand__* and RandRange take the address of its state.
#include "port/types.h"
#include "game/check.h"

extern "C" float RandRange(S32* seed, float a, float b);

struct Random {
    S32 seed;

    Random(int value);      // -1 takes the seed from rand()
    float Range(float lo, float hi) { return RandRange(&seed, lo, hi); }
};
SIZE_CHECK(Random, 4);

extern "C" {
extern Random gRandom;          // the generator that most of the game uses
}

#endif
