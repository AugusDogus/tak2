#ifndef GAME_COLLTEST_H
#define GAME_COLLTEST_H
// Cell-list collision helpers (copied from fn_80252904 / fn_80243944): mark handle acquire, split of a cell node, and the pool-reset
// bracket around the object's Collide callback. Needs game/rayquery.h, game/segquery.h, game/qexclude.h, game/vtab.h and the F() macro.
extern "C" {
#ifndef TAK2_HOST
extern char lbl_8037FE78[];
#else
#define lbl_8037FE78 ((char*)GM(0x8037FE78))
#endif
char* fn_8021EC98(char*, char*, char*);   // cells of (obj, grid, pool) touched by obj
}
// Collidable object: vptr at +0x30, slot 31 (+0x100) tests it against a cell list and returns result flags.
struct Col { char pad[0x30]; VS8(a) VS8(b) VS8(c) VS7(d) virtual int Collide(char*, char*, int); };

// Take a mark handle on the pool (second half of QueryExclude).
static inline void MarkAcquire(char* M, char* pool) {
    int top = F(int, pool, 0xc);
    char* n;
    if ((unsigned)(top + 0x14) >= F(unsigned, pool, 0x14)) {
        n = 0;
    } else {
        n = F(char*, pool, 0) + top;
        F(int, n, 4) = F(int, pool, 0x10);
        int t = F(int, pool, 0xc);
        F(int, pool, 0x10) = t;
        F(int, pool, 0xc) = t + 0x14;
        F(int, n, 8) = t + 0x14;
        F(int, n, 0xc) = F(int, pool, 0xc);
    }
    if (n) {
        fn_80181434(n, pool);
        F(char*, M, 0) = n;
        F(int, M, 8) = 0;
        F(char*, M, 4) = F(char*, pool, 0x30);
        F(int, M, 0x10) = top;
        F(int, M, 0xc) = F(int, pool, 0xc);
        F(char*, F(char*, pool, 0x30), 8) = M;
        F(char*, pool, 0x30) = M;
    }
}
// Split the first element e (at head) off a cell list into a new node of its own; returns the new node (or `list` itself when the pool is full).
static inline char* SplitCell(char* list, char* head) {
    char* e = F(char*, head, 0);
    char* mg = lbl_80405750;
    char* p = mg + 4;
    char* c;
    if (p) {
        int top = F(int, p, 0xc);
        if ((unsigned)(top + 0x34) >= F(unsigned, p, 0x14)) {
            c = 0;
        } else {
            c = F(char*, mg, 4) + top;
            F(int, c, 4) = F(int, p, 0x10);
            int t = F(int, p, 0xc);
            F(int, p, 0x10) = t;
            F(int, p, 0xc) = t + 0x34;
            F(int, c, 8) = t + 0x34;
            F(int, c, 0xc) = F(int, p, 0xc);
        }
        if (c) {
            F(char*, c, 0) = p; F(void*, c, 0x10) = lbl_8037FE78;
            F(int, c, 0x14) = 0; F(int, c, 0x18) = 0; F(int, c, 0x1c) = 0; F(int, c, 0x20) = 0;
            F(int, c, 0x24) = 0; F(int, c, 0x28) = 0; F(int, c, 0x30) = 0;
        }
    } else {
        c = (char*)fn_801BB8D8(0x34);
        F(char*, c, 0x30) = p;
        F(char*, c, 0) = p;
        F(void*, c, 0x10) = lbl_8037FE78;
        F(char*, c, 0x14) = p; F(char*, c, 0x18) = p; F(char*, c, 0x1c) = p; F(char*, c, 0x20) = p;
        F(char*, c, 0x24) = p; F(char*, c, 0x28) = p;
    }
    if (!c) return list;
    char* prev = F(char*, e, 0x24);
    if (prev) F(char*, prev, 0x28) = F(char*, e, 0x28);
    else F(char*, head, 0) = F(char*, e, 0x28);
    char* next = F(char*, e, 0x28);
    if (next) F(char*, next, 0x24) = F(char*, e, 0x24);
    F(int, e, 0x28) = 0;
    F(char*, e, 0x20) = c;
    F(int, e, 0x24) = 0;
    F(char*, c, 0x1c) = e;
    F(int, c, 0x14) = F(int, list, 0x14);
    F(int, c, 0x18) = F(int, list, 0x18);
    return c;
}
// Prepend a processed node to the result chain of `o`.
static inline void PushNode(char* o, char* n) {
    F(int, n, 0x24) = 0;
    F(int, n, 0x28) = F(int, o, 0x14);
    F(char*, n, 0x20) = o;
    F(int, n, 0x30) = 1;
    F(char*, o, 0x14) = n;
}
#endif
