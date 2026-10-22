// ppcdiff: vfill=3 vstk=0
// ppcdiff_c: vsret=3
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
extern "C" const F32 lbl_8035EBD4[];
#define VEC_ONE lbl_8035EBD4[0]
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern const F32 lbl_8035EBD0[];
float fn_8026BB1C(char*);
}
struct Fa { char pad[0x14]; VS2(a) virtual Vec3f s2(); };
struct Fb { char pad[0x14]; VS1(a) virtual Vec3f s1(float); };

static inline Vec3f Cross(const Vec3f& a, const Vec3f& b) {
    return Vec3f(a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x);
}

// Rebuild the facing frame (Mtx33 at +0x40) toward the point the follow object (+0x69c)
// steers to: the up vector comes from the owner (+0x410), the new forward is the direction
// to that point; the side axis is up x forward, flipped to stay near the old side axis, and the
// frame is re-orthonormalised. Does nothing when the point is below.
extern "C" void fn_800F42A4(char* p) {
    float zero = lbl_8035EBD0[0];
    Vec3f* vz = &F(Vec3f, p, 0x70);
    vz->x = zero; vz->z = zero; vz->y = zero;
    F(F32, p, 0x698) = F(F32, p, 0x428);
    Vec3f up = ((Fa*)F(GP(char), p, 0x410))->s2();
    Vec3f B = F(Vec3f, p, 0x40);
    Vec3f A18 = B;
    char* o2 = F(GP(char), p, 0x69c);
    float f31 = F(F32, p, 0x698) * F(F32, p, 0x6a0);
    float f1 = fn_8026BB1C(o2);
    float f0;
    if (!(f31 >= zero)) f0 = zero;
    else {
        f0 = f31;
        if (!(f31 <= f1)) f0 = f1;
    }
    B = ((Fb*)o2)->s1(f0);
    Vec3f D = B - F(Vec3f, p, 0x34);
    if (D.y >= lbl_8035EBD0[0]) {
        D *= VEC_ONE / D.Length();
        Vec3f C1 = Cross(up, D);
        Vec3f X1 = C1;
        X1 *= VEC_ONE / X1.Length();
        Vec3f prod = X1 * A18;
        if (!(prod.Ref().Sum() >= lbl_8035EBD0[0])) {
            Vec3f n(-X1.x, -X1.y, -X1.z);
            X1 = n;
        }
        Vec3f C2 = Cross(up, X1);
        if (X1.y >= lbl_8035EBD0[0]) {
            Vec3f Xn = X1;
            Xn *= VEC_ONE / Xn.Length();
            F(Vec3f, p, 0x40) = Xn;
            Vec3f Yn = C2;
            Yn *= VEC_ONE / Yn.Length();
            F(Vec3f, p, 0x4c) = Yn;
            Vec3f Zn = up;
            Zn *= VEC_ONE / Zn.Length();
            F(Vec3f, p, 0x58) = Zn;
        }
    }
}
