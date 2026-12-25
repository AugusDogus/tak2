#ifndef GAME_POOL_H
#define GAME_POOL_H
#include "port/types.h"

// Pool-allocated polymorphic nodes (reconstructed from fn_800034B4, fn_80003EC8, CQuery__dtor).
// A pool keeps blocks at `base`, a stack-like free pointer `top`, and the last allocated block
// offset `last`; every node records its own offsets so it can be returned. Offsets are kept as
// in the original; field names are guesses.
//
//   Pool: +0x00 base, +0x08 limit, +0x0c top, +0x10 last, +0x14 limit copy, +0x30 mark list
//   Node: +0x00 pool, +0x04 prev, +0x08 self, +0x0c end, +0x10 vptr (old g++ vtable)

#define PF(T, p, off) PORT_F(T, p, off)

// Virtual destructor call through an old-style vtable entry (delta at +8, pfn at +0xc).
inline void PoolNodeDtor(char* n, int flags) {
    char* vt = PF(char*, n, 0x10);
    PORT_FNAT(void, (void*, int), vt, 0xc)(n + PF(short, vt, 0x8), flags);
}

// Return a destroyed node's block to its pool.
inline void PoolFree(char* pool, char* n) {
    if (PF(int, n, 0xc) == PF(int, pool, 0xc)) {
        int prev = PF(int, n, 0x4);
        PF(int, pool, 0x10) = prev;
        if (prev == -1) {
            PF(int, pool, 0xc) = 0;
        } else {
            char* p = PF(char*, pool, 0x0) + prev;
            int t = PF(int, p, 0xc);
            PF(int, pool, 0xc) = t;
            PF(int, p, 0x8) = t;
        }
    } else {
        PF(int, PF(char*, pool, 0x0) + PF(int, n, 0x8), 0x4) = PF(int, n, 0x4);
        if (PF(int, n, 0x4) != -1) PF(int, PF(char*, pool, 0x0) + PF(int, n, 0x4), 0x8) = PF(int, n, 0x8);
    }
}

// `delete n` for a pool node: destroy, then free into its pool; heap nodes delete themselves.
inline void PoolDelete(char* n) {
    if (PF(char*, n, 0x0)) {
        PoolNodeDtor(n, 2);
        PoolFree(PF(char*, n, 0x0), n);
    } else {
        PoolNodeDtor(n, 3);
    }
}

#endif
