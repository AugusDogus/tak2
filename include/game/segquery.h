#ifndef GAME_SEGQUERY_H
#define GAME_SEGQUERY_H
// Segment variant of the collision ray query (reconstructed from Actor__QueryFlowVector, deferred unit).
// Same layout as game/rayquery.h; differs in the filter (kClass_64000000), the vtable
// (lbl_80384B70), query flag 0x14 (lbl_80405BC0) and the R flags, and the caller supplies both the
// start and the direction vector (a segment start .. start+dir). Also the cast without the pool
// reset, because the original resets the pool once before two casts.
#include "game/rayhit.h"

#define SQF(T, p, off) PORT_F(T, p, off)

extern "C" {
#ifndef TAK2_HOST
extern S32 kClass_64000000[];
#else
#define kClass_64000000 ((S32*)GM(0x803C5C9C))
#endif
#ifndef TAK2_HOST
extern char lbl_80384B70[];
#else
#define lbl_80384B70 ((char*)GM(0x80384B70))
#endif
#ifndef TAK2_HOST
extern S32 lbl_80405BC0;
#else
#define lbl_80405BC0 (*(S32*)GM(0x80405BC0))
#endif
void fn_8021D2EC(void* mgr, int a, int b);
}

// Pool/mark reset done once before the casts.
static inline void SegPoolReset() {
    char* pool = gCollision + 0x4;
    char* blk = SQF(char*, pool, 0x30);
    SQF(int, pool, 0xc) = SQF(int, blk, 0xc);
    SQF(int, pool, 0x10) = SQF(int, blk, 0x10);
    SQF(int, pool, 0x14) = SQF(int, pool, 0x8);
}

// Common part of the init (everything but start/dir, the query flag and the R flag merge).
static inline void SegQueryInitBase(RayQuery* rq, float zero, float one) {
    char* Q = (char*)rq;
    char* R = Q + 0x5c;
    SQF(int, Q, 0x00) = kClass_64000000[0];
    SQF(int, Q, 0x04) = kClass_64000000[1];
    SQF(int, Q, 0x08) = kClass_64000000[2];
    SQF(int, Q, 0x0c) = kClass_64000000[3];
    SQF(int, Q, 0x10) = kLayerNone;
    SQF(int, Q, 0x14) = kLayerAll;
    SQF(int, Q, 0x18) = kLayerNone;
    SQF(int, Q, 0x1c) = kLayerNone;
    SQF(int, Q, 0x20) = kLayerNone;
    SQF(int, Q, 0x24) = 1;
    SQF(int, Q, 0x28) = 0;
    SQF(int, Q, 0x2c) = 0;
    SQF(void*, Q, 0x30) = CStageEntity__vtable;
    SQF(void*, Q, 0x30) = CQuery__vtable;
    SQF(void*, Q, 0x38) = lbl_80344E68;
    SQF(int, Q, 0x3c) = 0;
    SQF(int, Q, 0x48) = 0;
    SQF(int, Q, 0x4c) = 0;
    SQF(int, Q, 0x50) = 0;
    SQF(int, Q, 0x54) = 0;
    SQF(int, Q, 0x58) = -1;
    SQF(int, Q, 0x10) |= kLayer20000000;
    SQF(int, Q, 0x40) = 0;
    SQF(int, Q, 0x44) = 0;
    SQF(int, Q, 0x24) = 1;
    SQF(int, Q, 0x28) = 0;
    unsigned fl = RqIns(RqIns(RqIns(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    SQF(int, Q, 0x34) = 0;
    SQF(void*, Q, 0x30) = lbl_80384B70;
    SQF(int, R, 0x00) = 1;
    SQF(Vec3f, R, 0x04) = Vec3f(zero, zero, zero);
    SQF(Vec3f, R, 0x10) = Vec3f(one, zero, zero);
    SQF(float, R, 0x20) = zero;
    SQF(float, R, 0x24) = one;
    SQF(unsigned, R, 0x1c) = fl;
    SQF(int, R, 0x30) = 0;
    SQF(int, Q, 0x24) = 0;
    SQF(int, Q, 0x34) = 1;
    SQF(char*, Q, 0x2c) = R;
    SQF(char*, Q, 0x3c) = R;
    char* sh = SQF(char*, Q, 0x40);
    if (!sh) {
        SQF(int, Q, 0x28) = 0;
        SQF(int, Q, 0x24) = 0;
    } else if (SQF(int, sh, 0x18) > 1) {
        SQF(int, Q, 0x24) = 1;
    } else {
        SQF(int, Q, 0x24) = 0;
        if (SQF(int, sh, 0x18) == 1) SQF(int, Q, 0x28) = SQF(int, SQF(char*, sh, 0x20), 0x0);
        else SQF(int, Q, 0x28) = 0;
    }
}

static inline void SegQueryInit(RayQuery* rq, const Vec3f& start, const Vec3f& dir, float zero, float one) {
    char* Q = (char*)rq;
    char* R = Q + 0x5c;
    SegQueryInitBase(rq, zero, one);
    SQF(Vec3f, R, 0x04) = start;
    SQF(Vec3f, R, 0x10) = dir;
    SQF(int, Q, 0x14) = lbl_80405BC0;
    SQF(unsigned, R, 0x1c) = RqIns(SQF(unsigned, R, 0x1c), 0x10, lbl_80406FD8);
}

// Cast and return the result node (0 if nothing was hit); does not reset the pool.
static inline char* SegQueryCast(RayQuery* rq) {
    char* mgr = gCollision;
    char* pool = mgr + 0x4;
    char* n;
    if (pool) {
        int top = SQF(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)SQF(int, pool, 0x14)) {   // the pool limit copy at +0x14 (SegPoolReset sets it to +0x8)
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
        n = (char*)Heap_New(0x18);
        SQF(char*, n, 0x0) = pool;
        SQF(char*, n, 0x14) = pool;
        SQF(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    CCollisionMgr_Cast(mgr, n, pool, rq);
    if (SQF(int, n, 0x14) == 0) {
        PoolDelete(n);
        return 0;
    }
    return n;
}

#undef SQF
#endif
