#ifndef GAME_QEXCLUDE_H
#define GAME_QEXCLUDE_H
// Query exclusion helpers (copied from fn_8007911C, which keeps its own local copy): release the pool mark handle of a ray query and
// exclude one owner object from it. Needs game/rayquery.h (PoolDelete / PoolFree) and the F() field macro.
extern "C" {
#ifndef TAK2_HOST
extern char* gCollisionInner;               // shape pool
#else
#define gCollisionInner (Ref<char*>(GM(0x80405754)))               // shape pool
#endif
char* fn_8021E898(char*, char*, int, ...);   // exclusion shape for an object
void fn_80181434(char*, char*);          // mark node ctor
}
// Release the query's pool mark handle (Q+0x48: node, prev, next, top, offset).
static inline void MarkRelease(char* M)
{
    char* n = F(char*, M, 0);
    if (!n) return;
    char* pool = F(char*, n, 0);
    if (F(char*, pool, 0x30) == M) F(char*, pool, 0x30) = F(char*, M, 4);
    F(char*, F(char*, M, 4), 8) = F(char*, M, 8);
    if (F(char*, M, 8)) F(char*, F(char*, M, 8), 4) = F(char*, M, 4);
    PoolNodeDtor(F(char*, M, 0), 2);
    PoolFree(pool, F(char*, M, 0));
    F(int, M, 0xc) = 0;
    F(int, M, 0x10) = -1;
    F(int, M, 0) = 0;
    F(int, M, 4) = 0;
    F(int, M, 8) = 0;
}
// Exclude `owner` from the query (Q+0x28/+0x40/+0x44/+0x48).
static inline void QueryExclude(char* Q, char* owner)
{
    char* M = Q + 0x48;
    if (F(int, Q, 0x44)) {
        MarkRelease(M);
        if (F(char*, Q, 0x40)) PoolDelete(F(char*, Q, 0x40));
    }
    if (F(int, Q, 0x34)) {
        F(char*, Q, 0x28) = owner;
        F(int, Q, 0x24) = 0;
    }
    if (!owner) {
        F(int, Q, 0x44) = 0;
        F(int, Q, 0x40) = 0;
        return;
    }
    F(char*, Q, 0x40) = fn_8021E898(gCollisionInner, owner, 0);
    char* pool = gCollisionInner;
    F(int, Q, 0x44) = 1;
    MarkRelease(M);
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


#endif
