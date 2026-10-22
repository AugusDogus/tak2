#ifndef GAME_POOLMARK_H
#define GAME_POOLMARK_H
// Scoped pool allocation (reconstructed from fn_80245948): a mark in the pool's mark list (+0x30)
// owning one pool node; releasing it unlinks the mark, destroys the node and returns its block.
#include "game/pool.h"
#include "port/types.h"

// Scoped pool allocation (a mark in the pool's mark list at +0x30): node, prev mark, next mark,
// pool top after the allocation, node offset.
struct Mark {
    GP(char) node;
    GP(Mark) prev;
    GP(Mark) next;
    S32 top;
    S32 off;
};

static inline void MarkReset(Mark* m) {
    m->top = 0;
    m->off = -1;
    m->node = 0;
    m->prev = 0;
    m->next = 0;
}

// Release the marked node (unlink the mark, destroy the node, return its block) and clear the mark.
static inline void MarkRelease(Mark* m) {
    if (m->node) {
        char* pool = PF(char*, m->node, 0);
        if ((char*)m == PF(char*, pool, 0x30)) PF(Mark*, pool, 0x30) = m->prev;
        PF(Mark*, m->prev, 0x8) = m->next;
        if (m->next) m->next->prev = m->prev;
        PoolNodeDtor(m->node, 2);
        PoolFree(pool, m->node);
        MarkReset(m);
    }
}

#endif
