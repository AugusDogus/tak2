#ifndef GAME_RAYHIT_H
#define GAME_RAYHIT_H
// Hit record filled after a collision query (reconstructed from Avatar__BodyFall; the same inline
// appears twice in Actor__QueryFlowVector). Needs game/rayquery.h. Offsets are the original's; names are
// guesses.
//   +0x00 hit object, +0x04 sub-object / type, +0x08 point, +0x14 normal, +0x20 material,
//   +0x22 surface id (0xff = none), +0x24 t, +0x28 primitive, +0x2c owner node,
//   +0x30 has-colour flag, +0x34 shade, +0x38 colour.
#include "game/rayquery.h"

#define RHF(T, p, off) PORT_F(T, p, off)

extern "C" {
#ifndef TAK2_HOST
extern U32 lbl_80406FCC;
#else
#define lbl_80406FCC (*(U32*)GM(0x80406FCC))
#endif
#ifndef TAK2_HOST
extern GP(Vec3f) lbl_803A85F4[];           // vertex colour tables
#else
#define lbl_803A85F4 ((GP(Vec3f)*)GM(0x803A85F4))           // vertex colour tables
#endif
struct RhTypeId { U32 value, mask; };
#ifndef TAK2_HOST
extern RhTypeId kClass_40000000[], kClass_Protagonist[];
#else
#define kClass_40000000 ((RhTypeId*)GM(0x803C5C6C))
#define kClass_Protagonist ((RhTypeId*)GM(0x803C5CFC))
#endif
}

struct HitRec {
    GP(char) obj;
    S32 sub;
    Vec3f pos;
    Vec3f nrm;
    S16 mat;
    U8 surf;
    F32 t;
    GP(char) prim;
    GP(char) owner;
    S32 hasCol;
    F32 shade;
    Vec3f col;
};

// Surface lookup object (+0x98 of kClass_Protagonist objects): vptr at +0, entry +0x60.
#ifndef TAK2_HOST
struct SurfMap {
    virtual void S0(); virtual void S1(); virtual void S2(); virtual void S3(); virtual void S4();
    virtual void S5(); virtual void S6(); virtual void S7(); virtual void S8(); virtual void S9();
    virtual void S10();
    virtual int Surface(Vec3f* p, Vec3f* dir, int);
};
#endif

static inline bool RhIsType(char* o, RhTypeId* t) { return (RHF(unsigned, o, 0x0) & t->mask) == t->value; }

// Like RayQueryCast, but returns the result node (0 if nothing was hit).
static inline char* RayQueryCastNode(RayQuery* rq) {
    char* mgr = gCollision;
    char* pool = mgr + 0x4;
    char* blk = RHF(char*, pool, 0x30);
    RHF(int, pool, 0xc) = RHF(int, blk, 0xc);
    RHF(int, pool, 0x10) = RHF(int, blk, 0x10);
    RHF(int, pool, 0x14) = RHF(int, pool, 0x8);
    char* n;
    if (pool) {
        int top = RHF(int, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)RHF(int, pool, 0x8)) {
            n = 0;
        } else {
            n = RHF(char*, pool, 0x0) + top;
            RHF(int, n, 0x4) = RHF(int, pool, 0x10);
            int t = RHF(int, pool, 0xc);
            RHF(int, pool, 0x10) = t;
            RHF(int, pool, 0xc) = t + 0x18;
            RHF(int, n, 0x8) = t + 0x18;
            RHF(int, n, 0xc) = RHF(int, pool, 0xc);
        }
        if (n) { RHF(int, n, 0x14) = 0; RHF(void*, n, 0x10) = lbl_80344E50; RHF(char*, n, 0x0) = pool; }
    } else {
        n = (char*)Heap_New(0x18);
        RHF(char*, n, 0x0) = pool;
        RHF(char*, n, 0x14) = pool;
        RHF(void*, n, 0x10) = lbl_80344E50;
    }
    if (!n) return 0;
    CCollisionMgr_Cast(mgr, n, pool, rq);
    if (RHF(int, n, 0x14) == 0) {
        PoolDelete(n);
        return 0;
    }
    return n;
}

// Fill h from a successful query; returns nonzero if the hit is usable.
static inline int HitFill(RayQuery* rq, char* node, HitRec* h) {
    char* R = (char*)rq + 0x5c;
    unsigned fl = RHF(unsigned, R, 0x1c) & lbl_80406FD8;
    if (fl == lbl_80406FCC) {
        h->sub = 0;
        return RHF(char*, R, 0x2c) != 0;
    }
    if (fl == lbl_80406FC0) {
        h->sub = 0;
        return 1;
    }
    char* prim = RHF(char*, R, 0x2c);
    if (!prim) {
        h->sub = 0;
        return 0;
    }
    char* own = 0;
    for (char* x = RHF(char*, node, 0x14); x; x = RHF(char*, x, 0x28)) {
        for (char* y = RHF(char*, x, 0x1c); y; y = RHF(char*, y, 0x28)) {
            if (RHF(char*, y, 0x1c) == prim) {
                own = x;
                goto found;
            }
        }
    }
found:
    h->owner = own;
    h->obj = RHF(char*, own, 0x18);
    h->t = RHF(float, R, 0x28);
    h->prim = RHF(char*, R, 0x2c);
    char* pr = h->prim;
    switch (RHF(int, pr, 0x14)) {
    case 0: {
        char* m = RHF(int, pr, 0x34) ? pr + 0x34 : 0;
        h->sub = 0;
        h->pos = RHF(Vec3f, m, 0x4);
        char* tri = RHF(char*, m, 0x0);
        h->nrm = RHF(Vec3f, tri, 0x8);
        h->mat = RHF(unsigned short, tri, 0x4);
        h->surf = RHF(unsigned char, tri, 0x6);
        if (RHF(unsigned char, tri, 0x23)) {
            h->hasCol = 1;
            int idx = RHF(unsigned char, tri, 0x20) | (RHF(unsigned char, tri, 0x21) << 8) |
                      (RHF(unsigned char, tri, 0x22) << 16);
            h->col = lbl_803A85F4[RHF(unsigned char, tri, 0x1f)][idx];
            h->shade = (float)(RHF(unsigned char, tri, 0x23) - 1) * (1.0f / 254.0f);
        } else {
            h->col = Vec3f(0.0f, 0.0f, 0.0f);
            h->shade = 0.0f;
            h->hasCol = 0;
        }
        break;
    }
    case 1: {
        h->pos = RHF(Vec3f, pr, 0x7c);
        h->nrm = RHF(Vec3f, pr, 0x88);
        char* obj = h->obj;
        if (RhIsType(obj, kClass_40000000)) {
            h->sub = 0;
            char* mm = RHF(char*, pr, 0x1c);
            h->mat = RHF(unsigned short, mm, 0x58);
            h->surf = RHF(unsigned char, mm, 0x5a);
        } else if (RhIsType(obj, kClass_Protagonist)) {
            h->sub = (int)PORT_ADDR(obj);
            h->mat = -1;
#ifndef TAK2_HOST
            SurfMap* sm = RHF(SurfMap*, obj, 0x98);
#else
            char* sm = RHF(char*, obj, 0x98);   // SurfMap: vptr at +0, slot 11 (Surface) = delta at vtable+0x60, function at +0x64
#endif
            if (!sm) {
                h->surf = 0xff;
            } else {
                PORT_TEMP(Vec3f, d)(-h->nrm.x, -h->nrm.y, -h->nrm.z);
#ifndef TAK2_HOST
                h->surf = sm->Surface(&h->pos, &d, -1);
#else
                char* vt = RHF(char*, sm, 0);
                h->surf = PORT_FNAT(int, (void*, Vec3f*, Vec3f*, int), vt, 0x64)(sm + RHF(short, vt, 0x60), &h->pos, &d, -1);
#endif
            }
        } else {
            h->sub = 0;
            h->surf = 0xff;
            h->mat = -1;
        }
        break;
    }
    case 4:
        h->pos = RHF(Vec3f, pr, 0x64);
        h->nrm = RHF(Vec3f, pr, 0x70);
        h->surf = 0xff;
        h->sub = 0;
        h->mat = -1;
        break;
    }
    return 1;
}

#undef RHF
#endif
