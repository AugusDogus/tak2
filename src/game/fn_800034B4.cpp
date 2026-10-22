// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=0
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=7,0x80405B40=1 PPC_CMPVALS=1 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_POKE=a1+0=0x92500000,0x9250032c=0,0x9250040c=0x92600000,0x92600008=1,0x92500008=0 PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=2
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
#include "game/pool.h"

extern "C" {
extern S32 lbl_80405B40;            // static velocity initialised
extern Vec3f lbl_803BE9A0[];        // static velocity
extern const F32 lbl_80344C9C[], lbl_80344CA0[], lbl_80344CA4[], lbl_80344CA8[], lbl_80344CAC[];
extern const F32 lbl_80344CB0[], lbl_80344CB4[], lbl_803D527C[];
extern F32 lbl_80405900, lbl_80405908;
extern S32 lbl_803C5CAC[];
extern S32 lbl_80405BBC, lbl_80405BEC, lbl_80405BC8, lbl_80405BF4;
extern U32 lbl_80406FAC, lbl_80406FBC, lbl_80406FC0, lbl_80406FC4;
extern U32 lbl_80406FD0, lbl_80406FD4, lbl_80406FD8;
extern char lbl_80381640[], lbl_8037FC10[], lbl_80384B20[], lbl_80344E68[], lbl_80344E50[];
extern GP(char) lbl_80405750;          // collision manager; pool at +4
void* fn_801BB8D8(int);             // operator new
void fn_8021D378(void* mgr, void* node, void* pool, void* query);
void fn_80004020(void* query, int flags);   // query destructor
}

// Insert the bits of v selected by mask m into x.
static inline unsigned Ins(unsigned x, unsigned v, unsigned m) { return (x & ~m) | (v & m); }

struct StateTab { GP(char) s[1]; };
struct Node { GP(char) pool; S32 prev; S32 self; S32 next; GP(void) vt; S32 hit; };
struct QBuf { S32 w[0x98 / 4]; };   // the ray query object, passed by address to the collision code

// Pool-or-heap allocation of a result node (inlined operator new(size, Pool*)).
static inline Node* NewNode(char* pool) {
    Node* n;
    if (pool) {
        int top = F(S32, pool, 0xc);
        if ((unsigned)(top + 0x18) >= (unsigned)F(S32, pool, 0x8)) {
            n = 0;
        } else {
            n = (Node*)((char*)F(GP(char), pool, 0x0) + top);
            n->prev = F(S32, pool, 0x10);
            int t = F(S32, pool, 0xc);
            F(S32, pool, 0x10) = t;
            F(S32, pool, 0xc) = t + 0x18;
            n->self = t + 0x18;
            n->next = F(S32, pool, 0xc);
        }
        if (n) { n->hit = 0; n->vt = lbl_80344E50; n->pool = pool; }
    } else {
        n = (Node*)fn_801BB8D8(0x18);
        n->pool = pool;
        n->hit = 0;                 // (int)pool, and pool is 0 here
        n->vt = lbl_80344E50;
    }
    return n;
}

extern "C" void fn_800034B4(char* self, float dt) {
    char* o = F(GP(char), self, 0x0);
    char* st = F(StateTab, o, 0x40c).s[F(S32, o, 0x32c)];
    if (F(S32, st, 0x8) == 7) {
        if (!lbl_80405B40) {
            lbl_803BE9A0[0].Set(lbl_80344C9C[0], lbl_80344CA0[0], lbl_80344C9C[0]);
            lbl_80405B40 = 1;
        }
        o = F(GP(char), self, 0x0);
        F(Vec3f, o, 0x34) = F(Vec3f, o, 0x374) + lbl_803BE9A0[0] * dt;
        return;
    }

    if (F(S32, self, 0x8) == 0) {
        // Downward ray query (class with vptr at +0x30), laid out as the collision code reads it.
        PORT_TEMP0(QBuf, q);
        char* Q = (char*)&q;
        char* R = Q + 0x5c;
        F(S32, Q, 0x00) = lbl_803C5CAC[0];
        F(S32, Q, 0x04) = lbl_803C5CAC[1];
        F(S32, Q, 0x08) = lbl_803C5CAC[2];
        F(S32, Q, 0x0c) = lbl_803C5CAC[3];
        F(S32, Q, 0x10) = lbl_80405BBC;
        F(S32, Q, 0x14) = lbl_80405BEC;
        F(S32, Q, 0x18) = lbl_80405BBC;
        F(S32, Q, 0x1c) = lbl_80405BBC;
        F(S32, Q, 0x20) = lbl_80405BBC;
        F(S32, Q, 0x24) = 1;
        F(S32, Q, 0x28) = 0;
        F(S32, Q, 0x2c) = 0;
        F(GP(void), Q, 0x30) = lbl_80381640;
        F(GP(void), Q, 0x30) = lbl_8037FC10;
        F(GP(void), Q, 0x38) = lbl_80344E68;
        F(S32, Q, 0x3c) = 0;
        F(S32, Q, 0x48) = 0;
        F(S32, Q, 0x4c) = 0;
        F(S32, Q, 0x50) = 0;
        F(S32, Q, 0x54) = 0;
        F(S32, Q, 0x58) = -1;
        F(S32, Q, 0x10) |= lbl_80405BC8;
        F(S32, Q, 0x40) = 0;
        F(S32, Q, 0x44) = 0;
        F(S32, Q, 0x24) = 1;
        F(S32, Q, 0x28) = 0;
        unsigned fl = Ins(Ins(Ins(0, lbl_80406FBC, lbl_80406FD4), lbl_80406FAC, lbl_80406FD0), lbl_80406FC0, lbl_80406FD8);
        F(S32, Q, 0x34) = 0;
        F(GP(void), Q, 0x30) = lbl_80384B20;
        float k0 = lbl_80344C9C[0];
        F(S32, R, 0x00) = 1;
        F(Vec3f, R, 0x04) = Vec3f(k0, k0, k0);
        F(Vec3f, R, 0x10) = Vec3f(lbl_80344CA4[0], k0, k0);
        F(F32, R, 0x20) = k0;
        F(F32, R, 0x24) = lbl_80344CA4[0];
        F(U32, R, 0x1c) = fl;
        F(S32, R, 0x30) = 0;
        F(S32, Q, 0x24) = 0;
        F(S32, Q, 0x34) = 1;
        F(GP(char), Q, 0x2c) = R;
        F(GP(char), Q, 0x3c) = R;
        char* sh = F(GP(char), Q, 0x40);
        if (!sh) {
            F(S32, Q, 0x28) = 0;
            F(S32, Q, 0x24) = 0;
        } else if (F(S32, sh, 0x18) > 1) {
            F(S32, Q, 0x24) = 1;
        } else {
            F(S32, Q, 0x24) = 0;
            if (F(S32, sh, 0x18) == 1) F(S32, Q, 0x28) = F(S32, (char*)F(GP(char), sh, 0x20), 0x0);
            else F(S32, Q, 0x28) = 0;
        }
        F(U32, R, 0x1c) = Ins(Ins(Ins(F(U32, R, 0x1c), lbl_80406FBC, lbl_80406FD4),
                                       lbl_80406FAC, lbl_80406FD0), lbl_80406FC4, lbl_80406FD8);
        F(F32, R, 0x08) = lbl_80405900;
        F(F32, R, 0x24) = lbl_80405908;
        F(S32, Q, 0x14) = lbl_80405BF4;
        // ray from just above the player, straight down
        o = F(GP(char), self, 0x0);
        F(Vec3f, R, 0x04) = Vec3f(F(F32, o, 0x34), F(F32, o, 0x38) + lbl_80344CAC[0], F(F32, o, 0x3c));
        F(Vec3f, R, 0x10) = Vec3f(k0, lbl_80344CA8[0], k0);
        F(F32, R, 0x20) = k0;

        char* mgr = lbl_80405750;
        char* pool = mgr + 0x4;
        // reset the pool's free pointer from its current block, then allocate
        char* blk = F(GP(char), pool, 0x30);
        F(S32, pool, 0xc) = F(S32, blk, 0xc);
        F(S32, pool, 0x10) = F(S32, blk, 0x10);
        F(S32, pool, 0x14) = F(S32, pool, 0x8);
        Node* n = NewNode(pool);
        Node* res;
        if (!n) {
            res = 0;
        } else {
            fn_8021D378(mgr, n, pool, Q);
            if (n->hit == 0) {
                PoolDelete((char*)n);
                n = 0;
            }
            res = n;
        }
        if (res) {
            o = F(GP(char), self, 0x0);
            float hy = F(F32, R, 0x38);
            if (!(F(F32, o, 0x38) - lbl_80344CB0[0] >= hy)) {
                F(F32, o, 0x38) = hy;
                F(S32, self, 0x8) = 1;
            }
        }
        if (F(S32, self, 0x8) == 0) {
            o = F(GP(char), self, 0x0);
            F(F32, o, 0x68) = -F(F32, o, 0x2d4) * dt + F(F32, o, 0x3a8);
            o = F(GP(char), self, 0x0);
            F(Vec3f, o, 0x34) = F(Vec3f, o, 0x374) + F(Vec3f, o, 0x64) * dt;
        }
        fn_80004020(Q, 2);
    }

    if (!(lbl_803D527C[0] <= F(F32, self, 0xc))) {
        F(S16, F(GP(char), F(GP(char), F(GP(char), self, 0x0), 0x80), 0xf0), 0xa) = 1;
        F(F32, self, 0xc) = lbl_80344CB4[0];
    }
}
