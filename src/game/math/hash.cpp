// Hash of a block of bytes.
#include "port/types.h"

// One step of the hash: mixes three words so that every bit changes all of them.
#define MIX(a, b, c) \
{ \
    a -= b; a -= c; a ^= (c >> 13); \
    b -= c; b -= a; b ^= (a << 8); \
    c -= a; c -= b; c ^= (b >> 13); \
    a -= b; a -= c; a ^= (c >> 12); \
    b -= c; b -= a; b ^= (a << 16); \
    c -= a; c -= b; c ^= (b >> 5); \
    a -= b; a -= c; a ^= (c >> 3); \
    b -= c; b -= a; b ^= (a << 10); \
    c -= a; c -= b; c ^= (b >> 15); \
}

// The hash function lookup2 of Bob Jenkins (1996, public domain).
extern "C" U32 Hash__Buffer32(const void* data, U32 length, U32 seed) {
    const U8* key = (const U8*)data;
    U32 a, b, c, left;
    left = length;
    a = b = 0x9E3779B9;             // the golden ratio
    c = seed;
    while (left >= 12) {
        a += key[0] + ((U32)key[1] << 8) + ((U32)key[2] << 16) + ((U32)key[3] << 24);
        b += key[4] + ((U32)key[5] << 8) + ((U32)key[6] << 16) + ((U32)key[7] << 24);
        c += key[8] + ((U32)key[9] << 8) + ((U32)key[10] << 16) + ((U32)key[11] << 24);
        MIX(a, b, c);
        key += 12;
        left -= 12;
    }
    c += length;
    // The last 11 bytes; the first byte of c is kept for the length. All cases fall through.
    switch (left) {
    case 11: c += (U32)key[10] << 24;
    case 10: c += (U32)key[9] << 16;
    case 9: c += (U32)key[8] << 8;
    case 8: b += (U32)key[7] << 24;
    case 7: b += (U32)key[6] << 16;
    case 6: b += (U32)key[5] << 8;
    case 5: b += key[4];
    case 4: a += (U32)key[3] << 24;
    case 3: a += (U32)key[2] << 16;
    case 2: a += (U32)key[1] << 8;
    case 1: a += key[0];
    }
    MIX(a, b, c);
    return c;
}

// Two functions that the game does not use. Only their constants are left, which look like those of hash tables that are filled up to
// three quarters: this code is a guess.
extern "C" {
int Hash__DroppedTableSize(int count) { return (int)((float)count * 0.75f + 1.0f); }

int Hash__DroppedIsFull(int count, int size) { return (float)count / (float)size * 0.75f > 1.0f; }
}
