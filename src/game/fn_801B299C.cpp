#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "game/cross.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8037949C[]; extern F32 lbl_803794A0[];
extern char lbl_803E02F4[]; extern char lbl_803D3C58[];
void fn_802E7828(void*, float, float, Vec3f*, Vec3f*, int, int, int, int);
char* fn_801B49FC(void*, int, int);
void fn_801B6F38(F32*, Vec3f*, int, float); // in a1=6 a2=3
}
struct Body {
    VS5(a) virtual int V5(); VS2(b) virtual Vec3f V8(Vec3f* p); VS2(e) virtual int V11(Vec3f* p, Vec3f* n, int k);
    VS8(f) virtual void V20(F32* mass, Mtx33* i, Vec3f* x, Mtx33* r, Vec3f* y, Vec3f* z);
    virtual void V21(Vec3f* a, Vec3f* b);
};
// Contact response for a body at point P (other body at Q) with contact normal N: applies the
// normal/tangent impulse, updates the contact velocity and body angular state, spawns an effect.
extern "C" void fn_801B299C(Body* a, Vec3f* P, Vec3f* Q, Vec3f* N, int flag) {   // a full int: only fn_802E7828 gets it narrowed (fn_801B49FC gets it as is)
    float mass;
    Mtx33 Mi;
    Vec3f x8;
    Mtx33 Mr;
    Vec3f x18;
    Vec3f x28;
    a->V20(&mass, &Mi, &x8, &Mr, &x18, &x28);
    Vec3f c0;
    Vec3f pw;
    Vec3f d2;
    { Vec3f t0 = a->V8(P); c0 = t0; }
    Vec3f d1 = x8 - *P;
    {
        Vec3f pwt(d1.x * Mr.m[0] + d1.y * Mr.m[1] + d1.z * Mr.m[2],
                  d1.x * Mr.m[3] + d1.y * Mr.m[4] + d1.z * Mr.m[5],
                  d1.x * Mr.m[6] + d1.y * Mr.m[7] + d1.z * Mr.m[8]);
        pw = pwt;
    }
    { Vec3f d2t = c0 - *Q; d2 = d2t; }
    Vec3f t = *N * d2;
    float dn = t.Ref().Sum();
    if (dn < lbl_8037949C[0]) {
        int id = a->V11(P, N, -1);
        Vec3f nn = *N * dn;
        Vec3f tv = d2 - nn;
        int who = a->V5();
        float len = tv.Length();
        fn_802E7828(lbl_803E02F4, -dn, len, P, N, who, 0, id & 0xff, flag & 0xff);
        F32* el = (F32*)fn_801B49FC(lbl_803D3C58, id, flag);
        Vec3f ft = d2 * el[2];
        Vec3f nr = *N * ((el[1] - el[2]) * dn);
        c0 = ft + nr + *Q;
        Vec3f g = x28 * Mi;
        Vec3f k = x18 - c0;
        Vec3f kk;
        kk.x = k.x * Mr.m[0] + k.y * Mr.m[1] + k.z * Mr.m[2];
        kk.y = k.x * Mr.m[3] + k.y * Mr.m[4] + k.z * Mr.m[5];
        kk.z = k.x * Mr.m[6] + k.y * Mr.m[7] + k.z * Mr.m[8];
        Vec3f cr = Cross(pw, kk) * mass;
        x28 = g + cr;
        // parallel-axis shifted inertia, packed [xx xy xz yy yz zz]
        float S[6];
        float yz2 = pw.y * pw.y + pw.z * pw.z, xz2 = pw.x * pw.x + pw.z * pw.z, xy2 = pw.x * pw.x + pw.y * pw.y;
        S[0] = Mi.m[0] + mass * yz2;
        S[1] = Mi.m[1] - mass * pw.x * pw.y;
        S[2] = Mi.m[2] - mass * pw.x * pw.z;
        S[3] = Mi.m[4] + mass * xz2;
        S[4] = Mi.m[5] - mass * pw.y * pw.z;
        S[5] = Mi.m[8] + mass * xy2;
        fn_801B6F38(S, &x28, 3, lbl_803794A0[0]);
        Vec3f cr2 = Cross(pw, x28);
        Vec3f q = cr2 * Mr;
        Vec3f out = c0 - q;
        a->V21(&out, &x28);
    }
}
