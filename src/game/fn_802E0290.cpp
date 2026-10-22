#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2 PPC_CMPVALS=1
// ppcdiff-run: PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=4 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_VRET=0 PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/segquery.h"
#define SQF(T, p, off) (*(T*)((char*)(p) + (off)))
// Same as SegQueryCast but the pool limit is read from +0x14 (the original does not reset the pool here).
// Cast and return the result node (0 if nothing was hit); does not reset the pool.
static inline char* SegQueryCast14(RayQuery* rq) {
    char* mgr = lbl_80405750;
    char* pool = mgr + 0x4;
    char* n;
    if (pool) {
        int top = SQF(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)SQF(int, pool, 0x14)) {
            n = 0;
        } else {
            n = SQF(char*, pool, 0x0) + top;
            SQF(int, n, 0x4) = SQF(int, pool, 0x10);
            int t = SQF(int, pool, 0xc);
            SQF(int, pool, 0x10) = t;
            SQF(int, pool, 0xc) = t + 0x18;
            SQF(int, n, 0x8) = t + 0x18;
            SQF(int, n, 0xc) = SQF(int, pool, 0xc);
        }
        if (n) { SQF(int, n, 0x14) = 0; SQF(void*, n, 0x10) = lbl_80344E50; SQF(char*, n, 0x0) = pool; }
    } else {
        n = (char*)fn_801BB8D8(0x18);
        SQF(char*, n, 0x0) = pool;
        SQF(char*, n, 0x14) = pool;
        SQF(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    fn_8021D378(mgr, n, pool, rq);
    if (SQF(int, n, 0x14) == 0) {
        PoolDelete(n);
        return 0;
    }
    return n;
}

#undef SQF
extern "C" {
extern S32 lbl_80405BF4;
void fn_802C0C7C(char*);
void fn_802C0E3C(char*);
Vec3f fn_802E3480(char*, int, int);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)
void fn_802E1610(char*, int, int, S32*);
void fn_8002E9AC(void*, int);            // query dtor
}

// Cast a vertical segment at every cell (x, y) of a grid object (width +0x94, height +0x98) and
// report the hits through fn_802E1610; the grid's list (+0xac) is begun/finished around it.
extern "C" void fn_802E0290(void* self, char* o) {
    int info[8];
    info[0] = 4;
    Vec3f dir(0.0f, 1.0f, 0.0f);
    ((F32*)info)[5] = 0.0f;
    dir *= 1.5f;
    fn_802C0C7C(o + 0xac);
    float zero = 0.0f, one = 1.0f;
    for (int y = 0; y < F(int, o, 0x98); y++) {
        for (int x = 0; x < F(int, o, 0x94); x++) {
            RayQuery rq;
            char* R = (char*)&rq + 0x5c;
            Vec3f start;
            SegPoolReset();
            SegQueryInitBase(&rq, zero, one);
            F(int, &rq, 0x14) = lbl_80405BF4;
            F(unsigned, R, 0x1c) = RqIns(F(unsigned, R, 0x1c), lbl_80406FCC, lbl_80406FD8);
            start = fn_802E3480(o, x, y);
            F(Vec3f, R, 0x04) = start;
            F(Vec3f, R, 0x10) = dir;
            char* n = SegQueryCast14(&rq);
            if (n) fn_802E1610(o, x, y, info);
            fn_8002E9AC(&rq, 2);
        }
    }
    fn_802C0E3C(o + 0xac);
}
