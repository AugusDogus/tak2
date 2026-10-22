#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern const F32 lbl_8037A2D8[];       // 0.0
extern const F32 lbl_8037A2DC[];       // 1.0
extern U32 lbl_80406FAC, lbl_80406FB4, lbl_80406FBC, lbl_80406FC0;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern GP(char) lbl_80405750;               // collision manager (node pool at +4)
extern char lbl_8037A2E0[];              // all-hits result vtable
void fn_801C14E8(char*);                 // hit array init
int fn_80226984(char*);                  // cast; in a1=8
}
static inline unsigned RqIns(unsigned x, unsigned v, unsigned m) { return (x & ~m) | (v & m); }

// Start an "all hits" ray query from a towards b; the result node is kept in self+0x804 and read
// with fn_801C1298 (cursor +0x808). Returns the cast result (0 if the node could not be made).
extern "C" int fn_801C1054(char* self, const Vec3f* a, const Vec3f* b)
{
    char R[0x34];
    float zero = lbl_8037A2D8[0], one = lbl_8037A2DC[0];
    unsigned fl = RqIns(RqIns(RqIns(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    F(int, R, 0) = 1;
    F(Vec3f, R, 4) = Vec3f(zero, zero, zero);
    F(Vec3f, R, 0x10) = Vec3f(one, zero, zero);
    F(float, R, 0x20) = zero;
    F(unsigned, R, 0x1c) = fl;
    F(int, R, 0x30) = 0;
    F(float, R, 0x24) = one;
    F(Vec3f, R, 4) = *a;
    F(Vec3f, R, 0x10) = Vec3f(b->x - a->x, b->y - a->y, b->z - a->z);
    char* mgr = lbl_80405750;
    char* pool = mgr + 4;
    F(unsigned, R, 0x1c) = RqIns(RqIns(F(unsigned, R, 0x1c), lbl_80406FB4, lbl_80406FD4), lbl_80406FC0, lbl_80406FD8);
    char* blk = F(char*, pool, 0x30);
    F(int, pool, 0xc) = F(int, blk, 0xc);
    F(int, pool, 0x10) = F(int, blk, 0x10);
    F(int, pool, 0x14) = F(int, pool, 0x8);
    int owner = F(int, mgr, 0x64);
    char* n;
    if (pool) {
        int top = F(int, pool, 0xc);
        if ((unsigned)(top + 0x7f0) >= F(unsigned, pool, 0x8)) {
            n = 0;
        } else {
            n = F(char*, mgr, 4) + top;
            F(int, n, 4) = F(int, pool, 0x10);
            int t = F(int, pool, 0xc);
            F(int, pool, 0x10) = t;
            F(int, pool, 0xc) = t + 0x7f0;
            F(int, n, 8) = t + 0x7f0;
            F(int, n, 0xc) = F(int, pool, 0xc);
        }
        if (n) {
            F(char*, n, 0x18) = R;
            F(int, n, 0x1c) = owner;
            F(char*, n, 0) = pool;
            F(int, n, 0x14) = 0;
            F(char*, n, 0x10) = lbl_8037A2E0;
            fn_801C14E8(n + 0x5c);
            F(char*, n, 0x50) = pool;
            F(int, n, 0x48) = 0;
            F(int, n, 0x34) = 0;
        }
    } else {
        n = (char*)operator new(0x7f0);
        F(char*, n, 0x18) = R;
        F(char*, n, 0x10) = lbl_8037A2E0;
        F(int, n, 0x1c) = owner;
        F(char*, n, 0) = pool;
        F(char*, n, 0x14) = pool;
        fn_801C14E8(n + 0x5c);
        F(char*, n, 0x48) = pool;
        F(char*, n, 0x50) = pool;
        F(char*, n, 0x34) = pool;
    }
    F(char*, self, 0x804) = n;
    if (!n) return 0;
    F(int, self, 0x808) = 0;
    return fn_80226984(n);
}
