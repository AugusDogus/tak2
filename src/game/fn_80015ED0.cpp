#include "port/types.h"
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0x92600000
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0x92600000 PPC_SEEDSTUB=1 PPC_CMPVALS=1
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0 PPC_RETFSEQ=fn_802AB6B8=0/0/0/1/1/1
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0x3f800000 PPC_RETFSEQ=fn_802AB6B8=0/0/0/1/1/1
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0x92600000 PPC_POKE=0x92600034=0,0x9260003c=0xbf800000 PPC_RETFSEQ=fn_802AB6B8=0/0/0/1/1/1
// ppcdiff-run: PPC_AFTER=fn_801CA6EC:a3+0x20=0
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern char lbl_803D5340[];             // message dispatcher
extern F32 lbl_80406F68;              // pi
extern F32 lbl_80406F88;              // degrees -> radians
float fn_802AB6B8(void*, void*);
int fn_802AB650(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
void fn_801CA6EC(void*, int, void*, void*, void*);
float fn_8018C24C(float, float);        // atan2f
int fn_800F647C(void*, F32*, float, float);
}
struct FindMsg2 {
    Vec3f pos;
    F32 e, a, b2, d;
    S32 id;
    GP(char) found;
    F32 f, g;
};
static inline float Atan2(float y, float x) {
    float z = 0.0f;
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * 0.5f;
        return -lbl_80406F68 * 0.5f;
    }
    return fn_8018C24C(y, x);
}

// Script (x, y, z, a, b, id, c): find request 0x200dc from the script context; returns
// (0, 0) if nothing was found, else (1, heading from the point to the found object, adjusted by
// fn_800F647C and scaled by lbl_80406F88).
extern "C" void fn_80015ED0(char* a, void* b) {
    FindMsg2 m;
    FindMsg2* pm = &m;
    m.pos.x = fn_802AB6B8(a, b);
    pm->pos.y = fn_802AB6B8(a, b);
    pm->pos.z = fn_802AB6B8(a, b);
    m.a = fn_802AB6B8(a, b);
    m.b2 = fn_802AB6B8(a, b);
    m.id = fn_802AB650(a, b);
    m.d = fn_802AB6B8(a, b);
    float zero = 0.0f;
    m.found = 0;
    m.e = zero;
    m.f = zero;
    m.g = zero;
    fn_801CA6EC(lbl_803D5340, 0x200dc, pm, a, 0);
    if (!m.found) {
        fn_802AB564(a, b, 0);
        fn_802AB5A4(a, b, zero);
        return;
    }
    Vec3f d;
    d = F(Vec3f, m.found, 0x34) - pm->pos;
    d.Normalize();
    float ang = Atan2(d.x, d.z);
    fn_800F647C(&m, &ang, F(float, m.found, 0x34), F(float, m.found, 0x3c));
    ang = ang * lbl_80406F88;
    fn_802AB564(a, b, 1);
    fn_802AB5A4(a, b, ang);
}
