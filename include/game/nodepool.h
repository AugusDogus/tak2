#ifndef GAME_NODEPOOL_H
#define GAME_NODEPOOL_H
// Free-list node pool (reconstructed from fn_80254690 and fn_8025BE68): {head, nodes per block,
// array of blocks}. A block of `count` nodes is allocated when the free list runs dry and is
// threaded onto it; the first word of every free node points to the next one.
// Portable: the pool, its block array and the free-list links live in guest memory (GP/S32 cells); in the host build
// allocation goes through the game's allocator. On the console every name below is the plain type, so the code is unchanged.
#include "game/array.h"
#include "port/types.h"
#ifdef TAK2_HOST
#define NP_NEW(n) PORT_NEW_ARR(char, n)
#define NP_NEW_OBJ(T) PORT_NEW(T)
#define NP_DEL(p) PORT_DELETE(p)
#else
#define NP_NEW(n) new char[n]
#define NP_NEW_OBJ(T) new T
#define NP_DEL(p) delete p
#endif

struct NodePool {
    GP(char) head;
    S32 count;
    GP(Array<GP(char)>) blocks;
};

// Append to the block array (same growth sequence as Array::Insert); false if allocation failed.
static inline int NpAddBlock(Array<GP(char)>* a, char* const& v) {  // const T&: the value lives in a stack slot
    int n = a->count;
    if (n == a->cap) {
        int oldSize = n * 4;
        int newSize = (n + a->grow) * 4;
        GP(char)* nd = (GP(char)*)NP_NEW(newSize);
        if (!nd) return 0;
        if (a->data) {
            memcpy(nd, a->data, oldSize);
            if (a->data) NP_DEL(a->data);
        }
        a->data = nd;
        a->cap = a->cap + a->grow;
        if (a->clearOnFree) memset((char*)nd + oldSize, 0, newSize - oldSize);
    }
    GP(char)* d = a->data;
    GP(char)* at = d + n;
    int tail = a->count - n;
    if (tail) memmove(at + 1, at, tail * 4);
    d[n] = v;
    a->count++;
    return 1;
}

// Allocate one more block of nodes of `size` bytes and thread it onto the free list.
static inline int NpGrow(NodePool* pl, int size) {
    int cnt = pl->count;
    char* blk = NP_NEW(cnt * size);
    if (!blk) return 0;
    if (!NpAddBlock(pl->blocks, blk)) return 0;
    char* first;   // uninitialised like the original (cnt == 0 writes through garbage)
    char* last;
    char* n = blk;
    for (unsigned i = 0; i < (unsigned)cnt; i++) {
        if (i == 0) first = n;
        if ((int)i == cnt - 1) last = n;
        *(GP(char)*)n = n + size;
        n += size;
    }
    *(GP(char)*)last = pl->head;
    pl->head = first;
    return 1;
}

struct NpRaw18 { S32 w[6]; };

// Create the block array on first use (two separate new(0x18) objects, one per capacity).
static inline void NpInit(NodePool* pl, int blockBytes) {
    int cnt = pl->count;
    Array<GP(char)>* a;
    if (cnt == 0) {
        a = (Array<GP(char)>*)NP_NEW_OBJ(NpRaw18);
        a->data = (GP(char)*)NP_NEW(4);
        a->cap = 1;
        a->count = 0;
        a->grow = 0;
        a->clearOnFree = 0;
        a->f14 = 0;
    } else {
        a = (Array<GP(char)>*)NP_NEW_OBJ(NpRaw18);
        a->data = (GP(char)*)NP_NEW(0x20);
        a->cap = 8;
        a->grow = 4;
        a->f14 = 0;
        a->count = 0;
        a->clearOnFree = 0;
    }
    pl->blocks = a;
    NpGrow(pl, blockBytes);
}

// Pop a node (growing the pool if needed); 0 on failure.
static inline char* NpAlloc(NodePool* pl, int size) {
    if (pl->blocks == 0) NpInit(pl, size);
    if (pl->head == 0) {
        if (pl->count == 0 || !NpGrow(pl, size)) return 0;
    }
    char* node = pl->head;
    pl->head = *(GP(char)*)node;
    return node;
}
#endif
