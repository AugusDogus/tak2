#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern GP(void) lbl_80405948;              // static collision
extern GP(void) lbl_804060DC;              // terrain
extern float lbl_80347328[], lbl_8034732C[];
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
}
struct Seg {
    Vec3f a, b;
    Seg(const Vec3f& c, float h) : a(c), b(c) { a.y = c.y + h; b.y = c.y - h; }
};
struct LevelInfo { char pad[0x30]; S32 ground; };
extern "C" LevelInfo lbl_80399440[];
extern "C" int fn_802DD678(void*, Seg*, Vec3f*, int);
extern "C" int fn_802FC184(void*, Seg*, Vec3f*, int);
extern "C" void fn_80088880(void*, int, Vec3f*);

// Script (x, y, z, kind): drop a marker of the given kind (0..3) onto the ground below the point
// (x, y, z) in the caller's frame (probe from 5 above to 5 below).
extern "C" void fn_80029A34(char* a, void* b) {
    Vec3f off;
    Vec3f* po = &off;
    off.x = fn_802AB6B8(a, b);
    po->y = fn_802AB6B8(a, b);
    po->z = fn_802AB6B8(a, b);
    int kind;
    switch (fn_802AB650(a, b)) {
    case 0:
    default: kind = 0; break;
    case 1: kind = 1; break;
    case 2: kind = 2; break;
    case 3: kind = 3; break;
    }
    char* self = F(char*, a, 0xc8);
    Vec3f p;
    Vec3f w = *po * F(Mtx33, self, 0x40);
    Vec3f& sp = F(Vec3f, self, 0x34);
    p.Set(sp.x + w.x, sp.y + w.y, sp.z + w.z);
    Seg s(p, lbl_80347328[0]);
    Vec3f hit;
    if (fn_802DD678(lbl_80405948, &s, &hit, 0) || fn_802FC184(lbl_804060DC, &s, &hit, 0) != -1) {
        if (lbl_80399440[F(int, F(char*, lbl_80404F64, 0x3a0), 0x4)].ground == 2) hit.y += lbl_8034732C[0];
        fn_80088880(F(void*, lbl_80404F64, 0x38fc), kind, &hit);
    }
}
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=0,0x80399470=2 PPC_RET=fn_802DD678=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=1,0x803994a4=1 PPC_RET=fn_802DD678=0,fn_802FC184=0 PPC_CMPVALS=1
// ppcdiff-run: PPC_POKE=0x80404F64=0x92400000,0x924003a0=0x92600000,0x92600004=0,0x80399470=2 PPC_RET=fn_802DD678=0,fn_802FC184=0xffffffff
