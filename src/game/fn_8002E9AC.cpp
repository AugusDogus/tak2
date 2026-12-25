#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/pool.h"
extern "C" { extern char CQuery__vtable[]; void Heap_Delete(void*); }

// Ray query (segment variant) destructor: free the owned shape (+0x40 if +0x44), then unlink the pool mark at
// +0x48 and free the node it holds.
extern "C" void CastQuery_dtor_a(char* q, int flags) {
    F(void*, q, 0x30) = CQuery__vtable;
    if (F(int, q, 0x44)) {
        char* s = F(char*, q, 0x40);
        if (s) PoolDelete(s);
    }
    char* m = q + 0x48;
    if (F(char*, q, 0x48)) {
        char* pool = F(char*, F(char*, q, 0x48), 0x0);
        if (m == F(char*, pool, 0x30)) F(char*, pool, 0x30) = F(char*, m, 0x4);
        F(char*, F(char*, m, 0x4), 0x8) = F(char*, m, 0x8);
        if (F(char*, m, 0x8)) F(char*, F(char*, m, 0x8), 0x4) = F(char*, m, 0x4);
        PoolNodeDtor(F(char*, q, 0x48), 2);
        char* n = F(char*, q, 0x48);
        if (F(int, n, 0xc) == F(int, pool, 0xc)) {
            int prev = F(int, n, 0x4);
            F(int, pool, 0x10) = prev;
            if (prev == -1) {
                F(int, pool, 0xc) = 0;
            } else {
                char* p = F(char*, pool, 0x0) + prev;
                int t = F(int, p, 0xc);
                F(int, pool, 0xc) = t;
                F(int, p, 0x8) = t;
            }
        } else {
            F(int, F(char*, pool, 0x0) + F(int, n, 0x8), 0x4) = F(int, n, 0x4);
            if (F(int, n, 0x4) != -1) F(int, F(char*, pool, 0x0) + F(int, n, 0x4), 0x8) = F(int, n, 0x8);
        }
        F(int, m, 0x0) = 0;
        F(int, m, 0x4) = 0;
        F(int, m, 0x8) = 0;
        F(int, m, 0xc) = 0;
        F(int, m, 0x10) = -1;
    }
    if (flags & 1) Heap_Delete(q);
}
