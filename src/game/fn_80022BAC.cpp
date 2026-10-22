#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
float fn_8018D424(float);    // sinf
float fn_8018D25C(float);    // cosf
extern float lbl_803D5278[];  // frame time
extern float lbl_80346EC0[], lbl_80346EC4[], lbl_80346EC8[], lbl_80346ECC[], lbl_80346ED0[], lbl_80346ED4[];
}

// Script (cx, cy, cz, angle, radius, tx, ty, tz, reverse): orbit step. Move the centre 0.1
// toward the target (snap when within 0.1), advance the angle by pi*dt (backwards if reverse),
// shrink the radius by 0.05 down to 0.5, place the caller on the circle and push the new
// centre, angle and radius.
extern "C" void fn_80022BAC(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float cx = fn_802AB6B8(a, b);
    float cy = fn_802AB6B8(a, b);
    float cz = fn_802AB6B8(a, b);
    float ang = fn_802AB6B8(a, b);
    float r = fn_802AB6B8(a, b);
    float tx = fn_802AB6B8(a, b);
    float ty = fn_802AB6B8(a, b);
    float tz = fn_802AB6B8(a, b);
    int rev = fn_802AB650(a, b);
    Vec3f d(tx - cx, ty - cy, tz - cz);
    if ((d * d).Ref().Sum() < lbl_80346EC0[0]) {
        cx = tx;
        cy = ty;
        cz = tz;
    } else {
        d *= lbl_80346EC4[0] / d.Length();
        Vec3f s = d;
        s *= lbl_80346EC8[0];
        cx += s.x;
        cy += s.y;
        cz += s.z;
    }
    if (rev == 0) ang = ang + lbl_803D5278[0] * lbl_80346ECC[0];
    else ang = ang - lbl_803D5278[0] * lbl_80346ECC[0];
    if (r > lbl_80346ED0[0]) r -= lbl_80346ED4[0];
    else r = lbl_80346ED0[0];
    F(Vec3f, self, 0x34).Set(fn_8018D424(ang) * r + cx, cy, fn_8018D25C(ang) * r + cz);
    fn_802AB5A4(a, b, cx);
    fn_802AB5A4(a, b, cy);
    fn_802AB5A4(a, b, cz);
    fn_802AB5A4(a, b, ang);
    fn_802AB5A4(a, b, r);
}
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D5278=0x3d4ccccd PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.0/1.0/2.0/0.01/0.0/0.0 PPC_RET=fn_802AB650=0
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D5278=0x3d4ccccd PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.0/1.0/0.3/5.0/0.0/0.0 PPC_RET=fn_802AB650=1
// ppcdiff-run: PPC_POKE=a1+0xc8=0x92500000,0x803D5278=0x3d4ccccd PPC_RETFSEQ=fn_802AB6B8=0.0/0.0/0.0/1.0/0.5/5.0/3.0/0.0 PPC_RET=fn_802AB650=1
