// Random numbers. The state of a generator is one word, its seed.
#include "game/functions.h"
#include "port/types.h"

// About 1 / 65536. No code uses it, and that it belongs to the random numbers is a guess: it lies between the constants of
// the memory and those of zlib.
extern const F32 kInv65536;
const F32 kInv65536 = 0.0000152f;

// Generator (descriptive name). The functions below take the address of its seed.
struct Random {
    S32 seed;

    Random(int value);
};

// The generator that most of the game uses. The other files know it as its seed, gRandomSeed.
Random gRandom asm("gRandomSeed") = -1;

// -1 takes the seed from rand().
Random::Random(int value) {
    if (value == -1) seed = rand();
    else seed = value;
}

extern "C" {
// 0 to 32767, with the constants of the rand() of Microsoft's C library.
int Rand__Next(S32* seed) {
    int next = *seed * 214013 + 2531011;
    *seed = next;
    return (unsigned)next >> 16 & 0x7FFF;
}

// 0 to max, both included.
int Rand__IntInclusive(S32* seed, int max) { return (int)(Rand__Float(seed) * (float)(max + 1)); }

// Between a and b, both included, in any order.
int Rand__RangeInt(S32* seed, int a, int b) {
    if (a <= b) return a + Rand__IntInclusive(seed, b - a);
    return b + Rand__IntInclusive(seed, a - b);
}

// 0 to 1, both included.
float Rand__FloatInclusive(S32* seed) { return (float)Rand__Next(seed) * (1.0f / 32767.0f); }

// 0 to max.
float Rand__FloatMax(S32* seed, float max) { return Rand__FloatInclusive(seed) * max; }

// Between a and b, in any order.
float RandRange(S32* seed, float a, float b) {
    float r;
    if (a > b) r = b + Rand__FloatMax(seed, a - b);
    else r = a + Rand__FloatMax(seed, b - a);
    return r;
}

// 0 to 1, without 1.
float Rand__Float(S32* seed) { return (float)Rand__Next(seed) * (1.0f / 32768.0f); }
}
