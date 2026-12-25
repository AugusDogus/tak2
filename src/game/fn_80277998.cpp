#include "math/vec.h"
struct Light { Vec3f color; F32 a; Vec3f pos; char pad1c[0x30]; S32 type; char pad50[0x20]; U32 flags; };
struct LightRef { GP(Light) light; F32 dist; };
struct LightSet {
    S32 f0;
    U32 nAmbient;
    LightRef ambient[2];
    U32 count;
    LightRef refs[3];
    U32 count2;
    LightRef refs2[3];
    U32 flags;
};
struct LightMgr {
    U32 count, count2, nAmbient, nDir, nPoint;
    GP(GP(Light)) lights;
    GP(GP(Light)) lights2;
    char pad1c[0x14];
    S32 f30, f34, f38;
    GP(Light)& At2(U32 i) { return lights2[i]; }
    int Ready() const { int r = 0; if (f30 && f38) r = 1; return r; }
};
extern "C" {
extern LightMgr lbl_803D617C;
extern Vec3f lbl_803D61B8;
extern U32 lbl_80406074;
void fn_80277740(LightSet*, U32);
void fn_80277C90(LightSet*, int, Light*);
}
inline float LenSq(const Vec3f& v) { return (v * v).Ref().Sum(); }
inline float DistSq(const Vec3f& a, const Vec3f& b) { Vec3f d = a - b; return LenSq(d.Ref()); }
// Refreshes the light set for a new position.
extern "C" void fn_80277998(LightSet* o, Vec3f* pos, U32 mask, int flag)
{
    unsigned i;
    if (!lbl_803D617C.Ready())
        return;
    lbl_803D61B8 = *pos;
    lbl_80406074 = mask;
    if (o->flags & 1) {
        for (i = 0; i < o->nAmbient; i++)
            PORT_F(F32, o, i * 8 + 0xc) = DistSq(PORT_F(Light*, o, i * 8 + 8)->pos, lbl_803D61B8);
    }
    if (o->flags & 2) {
        if (lbl_803D617C.count2)
            o->flags &= ~2u;
    } else if (lbl_803D617C.count2 == 0 && lbl_803D617C.nPoint <= 2)
        fn_80277740(o, mask);
    if (o->flags == 0xf)
        return;
    if (!(o->flags & 1)) {
        for (i = 0; i <= 1; i++)
            PORT_F(F32, o, i * 8 + 0xc) = 3.39e38f;
        o->nAmbient = 0;
    }
    if (!(o->flags & 2) || lbl_803D617C.count2) {
        for (i = 0; i < 3; i++)
            PORT_F(F32, o, i * 8 + 0x20) = 3.39e38f;
        o->count = 0;
    }
    if (!(o->flags & 4)) {
        for (i = 0; i < 3; i++)
            PORT_F(F32, o, i * 8 + 0x3c) = 3.39e38f;
        o->count2 = 0;
    }
    int m = 3;
    if (flag)
        m = 2;
    for (i = 0; i < lbl_803D617C.count; i++) {
        Light* l = lbl_803D617C.lights[i];
        if (l->flags & 1)
            fn_80277C90(o, 2, l);
    }
    for (i = 0; i < lbl_803D617C.count2; i++) {
        Light* l = lbl_803D617C.At2(i);
        if (l->flags & 1)
            fn_80277C90(o, m, l);
    }
}
