#ifndef GAME_RAYQUERY_H
#define GAME_RAYQUERY_H
// Ray query against the collision world (reconstructed from fn_800034B4 / Gator__CheckLeap, where its
// constructor and the pool node allocation are inlined). The layout is read by CCollisionMgr_Cast and
// destroyed by CQuery__dtor, so offsets must stay exact:
//   Q +0x00 filter (copy of kClass_68000000), +0x30 vptr, +0x38 shape link, +0x48 pool mark,
//   R = Q+0x5c: +0x04 start, +0x10 direction, +0x1c flags, +0x20/+0x24 params, +0x34 hit point.
#include "math/vec.h"
#include "game/pool.h"
#include "port/types.h"

#define RQF(T, p, off) PORT_F(T, p, off)

extern "C" {
#ifndef TAK2_HOST
extern S32 kClass_68000000[];
#else
#define kClass_68000000 ((S32*)GM(0x803C5CAC))
#endif
#ifndef TAK2_HOST
extern S32 kLayerNone, kLayerAll, kLayer20000000, kLayerC0000000, kLayer10000000;
#else
#define kLayerNone (*(S32*)GM(0x80405BBC))
#define kLayerAll (*(S32*)GM(0x80405BEC))
#define kLayer20000000 (*(S32*)GM(0x80405BC8))
#define kLayerC0000000 (*(S32*)GM(0x80405BF4))
#define kLayer10000000 (*(S32*)GM(0x80405BCC))
#endif
#ifndef TAK2_HOST
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
#else
#define lbl_80406FAC (*(U32*)GM(0x80406FAC))
#define lbl_80406FBC (*(U32*)GM(0x80406FBC))
#define lbl_80406FC0 (*(U32*)GM(0x80406FC0))
#define lbl_80406FC4 (*(U32*)GM(0x80406FC4))
#endif
#ifndef TAK2_HOST
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
#else
#define lbl_80406FD0 (*(U32*)GM(0x80406FD0))
#define lbl_80406FD4 (*(U32*)GM(0x80406FD4))
#define lbl_80406FD8 (*(U32*)GM(0x80406FD8))
#endif
#ifndef TAK2_HOST
extern char CStageEntity__vtable[], CQuery__vtable[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
#else
#define CStageEntity__vtable ((char*)GM(0x80381640))
#define CQuery__vtable ((char*)GM(0x8037FC10))
#define lbl_80384B20 ((char*)GM(0x80384B20))
#define lbl_80344E68 ((char*)GM(0x80344E68))
#define lbl_80344E50 ((char*)GM(0x80344E50))
#endif
#ifndef TAK2_HOST
extern F32 lbl_80405900, lbl_80405908;
#else
#define lbl_80405900 (*(F32*)GM(0x80405900))
#define lbl_80405908 (*(F32*)GM(0x80405908))
#endif
#ifndef TAK2_HOST
extern GP(char) gCollision;          // collision manager; node pool at +4
#else
#define gCollision (*(GP(char)*)GM(0x80405750))          // collision manager; node pool at +4
#endif
void* Heap_New(int);
void CCollisionMgr_Cast(void* mgr, void* node, void* pool, void* query);
void CQuery__dtor(void* query, int flags);
}

struct RayQuery { S32 q[0x98 / 4]; };

static inline unsigned RqIns(unsigned x, unsigned v, unsigned m) { return (x & ~m) | (v & m); }

// Build a query for a ray from `start` along (0, dirY, 0). `extra` adds collision mask bits
// (Frog__ReactToHit passes kLayer10000000).
static inline void RayQueryInit(RayQuery* rq, const Vec3f& start, float dirY, float zero, int extra = 0) {
    char* Q = (char*)rq;
    char* R = Q + 0x5c;
    RQF(int, Q, 0x00) = kClass_68000000[0];
    RQF(int, Q, 0x04) = kClass_68000000[1];
    RQF(int, Q, 0x08) = kClass_68000000[2];
    RQF(int, Q, 0x0c) = kClass_68000000[3];
    RQF(int, Q, 0x10) = kLayerNone;
    RQF(int, Q, 0x14) = kLayerAll;
    RQF(int, Q, 0x18) = kLayerNone;
    RQF(int, Q, 0x1c) = kLayerNone;
    RQF(int, Q, 0x20) = kLayerNone;
    RQF(int, Q, 0x24) = 1;
    RQF(int, Q, 0x28) = 0;
    RQF(int, Q, 0x2c) = 0;
    RQF(void*, Q, 0x30) = CStageEntity__vtable;
    RQF(void*, Q, 0x30) = CQuery__vtable;
    RQF(void*, Q, 0x38) = lbl_80344E68;
    RQF(int, Q, 0x3c) = 0;
    RQF(int, Q, 0x48) = 0;
    RQF(int, Q, 0x4c) = 0;
    RQF(int, Q, 0x50) = 0;
    RQF(int, Q, 0x54) = 0;
    RQF(int, Q, 0x58) = -1;
    RQF(int, Q, 0x10) |= kLayer20000000;
    RQF(int, Q, 0x40) = 0;
    RQF(int, Q, 0x44) = 0;
    RQF(int, Q, 0x24) = 1;
    RQF(int, Q, 0x28) = 0;
    unsigned fl = RqIns(RqIns(RqIns(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
    RQF(int, Q, 0x34) = 0;
    RQF(void*, Q, 0x30) = lbl_80384B20;
    RQF(int, R, 0x00) = 1;
    RQF(Vec3f, R, 0x04) = Vec3f(zero, zero, zero);
    RQF(Vec3f, R, 0x10) = Vec3f(1.0f, zero, zero);
    RQF(float, R, 0x20) = zero;
    RQF(float, R, 0x24) = 1.0f;
    RQF(unsigned, R, 0x1c) = fl;
    RQF(int, R, 0x30) = 0;
    RQF(int, Q, 0x24) = 0;
    RQF(int, Q, 0x34) = 1;
    RQF(char*, Q, 0x2c) = R;
    RQF(char*, Q, 0x3c) = R;
    char* sh = RQF(char*, Q, 0x40);
    if (!sh) {
        RQF(int, Q, 0x28) = 0;
        RQF(int, Q, 0x24) = 0;
    } else if (RQF(int, sh, 0x18) > 1) {
        RQF(int, Q, 0x24) = 1;
    } else {
        RQF(int, Q, 0x24) = 0;
        if (RQF(int, sh, 0x18) == 1) RQF(int, Q, 0x28) = RQF(int, RQF(char*, sh, 0x20), 0x0);
        else RQF(int, Q, 0x28) = 0;
    }
    RQF(unsigned, R, 0x1c) = RqIns(RqIns(RqIns(RQF(unsigned, R, 0x1c), lbl_80406FBC, lbl_80406FD4),
                                         lbl_80406FAC, lbl_80406FD0), lbl_80406FC4, lbl_80406FD8);
    RQF(float, R, 0x08) = lbl_80405900;
    RQF(float, R, 0x24) = lbl_80405908;
    RQF(int, Q, 0x14) = kLayerC0000000 | extra;
    RQF(Vec3f, R, 0x04) = start;
    RQF(Vec3f, R, 0x10) = Vec3f(zero, dirY, zero);
    RQF(float, R, 0x20) = zero;
}

// Hit point written by a successful cast.
static inline Vec3f& RayQueryHit(RayQuery* rq) { return RQF(Vec3f, rq, 0x5c + 0x34); }

// Run the query; returns nonzero if anything was hit.
static inline int RayQueryCast(RayQuery* rq) {
    char* mgr = gCollision;
    char* pool = mgr + 0x4;
    char* blk = RQF(char*, pool, 0x30);
    RQF(int, pool, 0xc) = RQF(int, blk, 0xc);
    RQF(int, pool, 0x10) = RQF(int, blk, 0x10);
    RQF(int, pool, 0x14) = RQF(int, pool, 0x8);
    char* n;
    if (pool) {
        int top = RQF(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)RQF(int, pool, 0x8)) {
            n = 0;
        } else {
            n = RQF(char*, pool, 0x0) + top;
            RQF(int, n, 0x4) = RQF(int, pool, 0x10);
            int t = RQF(int, pool, 0xc);
            RQF(int, pool, 0x10) = t;
            RQF(int, pool, 0xc) = t + 0x18;
            RQF(int, n, 0x8) = t + 0x18;
            RQF(int, n, 0xc) = RQF(int, pool, 0xc);
        }
        if (n) { RQF(int, n, 0x14) = 0; RQF(void*, n, 0x10) = lbl_80344E50; RQF(char*, n, 0x0) = pool; }
    } else {
        n = (char*)Heap_New(0x18);
        RQF(char*, n, 0x0) = pool;
        RQF(char*, n, 0x14) = pool;
        RQF(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    CCollisionMgr_Cast(mgr, n, pool, rq);
    if (RQF(int, n, 0x14) == 0) {
        PoolDelete(n);
        return 0;
    }
    return 1;
}

#undef RQF
#endif
