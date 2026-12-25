#include "port/types.h"
#include "math/vec.h"
struct M4 {
    F32 m[16];
    M4& operator=(const M4& o)
    {
        m[0] = o.m[0]; m[1] = o.m[1]; m[2] = o.m[2]; m[3] = o.m[3];
        m[4] = o.m[4]; m[5] = o.m[5]; m[6] = o.m[6]; m[7] = o.m[7];
        m[8] = o.m[8]; m[9] = o.m[9]; m[10] = o.m[10]; m[11] = o.m[11];
        m[12] = o.m[12]; m[13] = o.m[13]; m[14] = o.m[14]; m[15] = o.m[15];
        return *this;
    }
    Vec3f Pos() const { return Vec3f(m[12], m[13], m[14]); }
};
struct Lst { GP(void) head; S32 a, b, c; };
struct Fade { S32 on; F32 light; F32 fog; F32 in; F32 out; F32 length; F32 time; };
struct Mgr {
    char pad0[0x20]; Lst lists[20]; char pad160[0x474 - 0x160]; S32 f474; S32 f478; S32 f47c; S32 slot[20];
    char pad4d0[0x568 - 0x4d0]; Fade fade; char pad584[0x59c - 0x584];
    M4 view; Vec3f eye; F32 depth; F32 scale; S32 fogOn; F32 nearZ; F32 farZ; F32 invRange; };
struct Proj { S32 f0; F32 f4; char pad8[8]; F32 nearZ; F32 farZ; };
struct Cam { char pad0[0xc]; Proj proj; };
extern "C" {
extern Mgr lbl_803D62B4;
extern S32 lbl_803D6BE8[];
extern S32 lbl_803D681C[];
extern S32 lbl_804058E4;
extern char lbl_803D5FB8[];
extern char lbl_80405824[1];
int fn_802B1C34(int);
Cam* fn_8029AC10(int);
Cam* fn_8029AC60(Cam*, int);
Vec3f* fn_8028AC10(void);
void fn_8028AC1C(Vec3f, float);
void fn_802BA2C4(int);
void fn_802B96B4(void);
void fn_802B1920(int, int);
void fn_802B973C(void*);
void fn_802B1CE8(void);
void fn_802B1D78(void);
void fn_802BD578(int, int);
void fn_802B23A0(int);
void fn_802BA170(void);
M4* fn_802BA2CC(int);
int fn_80297F04(S32*);
void fn_8031F520(void);
void fn_8031EC98(int, int);
void fn_802BD6CC(int, int, void*);
int fn_8028E4C4(int, int, S32*);
void fn_802BA254(void);
int fn_80297EB0(void);
int fn_802B1C0C(int);
void fn_8028AC74(void);
}
static inline float Min(float a, float b) { if (!(a >= b)) return a; return b; }
extern "C" void fn_8028E024(Cam* cam)
{
    int i;
    for (i = 0; i < 20; i++)
        if (lbl_803D62B4.slot[i] && lbl_803D62B4.lists[i].head) break;
    if (i == 20) return;
    lbl_803D62B4.fogOn = fn_802B1C34(9) && lbl_803D6BE8[0];
    Proj* p = &cam->proj;
    lbl_803D62B4.nearZ = p->nearZ;
    lbl_803D62B4.farZ = p->farZ;
    lbl_803D62B4.invRange = 1.0f / (lbl_803D62B4.farZ - lbl_803D62B4.nearZ);
    lbl_803D62B4.scale = 100.0f / p->f4;
    int idx = 0;
    Cam* c = fn_8029AC10(0);
    while (c && c != cam) {
        idx++;
        c = fn_8029AC60(c, 0);
    }
    if (lbl_803D62B4.fade.on) {
        float f = 1.0f;
        if (!(lbl_803D62B4.fade.time >= lbl_803D62B4.fade.in)) f = lbl_803D62B4.fade.time / lbl_803D62B4.fade.in;
        else if (!(lbl_803D62B4.fade.time <= lbl_803D62B4.fade.out))
            f -= (lbl_803D62B4.fade.time - lbl_803D62B4.fade.out) / (lbl_803D62B4.fade.length - lbl_803D62B4.fade.out);
        float light = (lbl_803D62B4.fade.light - 1.0f) * f + 1.0f;
        float fog = (lbl_803D62B4.fade.fog - 1.0f) * f + 1.0f;
        Vec3f v;
        v.x = fn_8028AC10()->x * light;
        v.y = fn_8028AC10()->y * light;
        v.z = fn_8028AC10()->z * light;
        v.x = Min(v.x, 1.0f);
        v.y = Min(v.y, 1.0f);
        v.z = Min(v.z, 1.0f);
        fn_8028AC1C(v, fog);
    }
    fn_802BA2C4(1);
    fn_802B96B4();
    fn_802B1920(0x18, 1);
    fn_802BA2C4(1);
    fn_802B973C(lbl_803D5FB8);
    fn_802B1CE8();
    fn_802B1D78();
    fn_802BD578(lbl_804058E4, 0xf);
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA170();
    fn_802B96B4();
    fn_802B1920(0x15, 0xa);
    fn_802B1920(2, 2);
    fn_802BA2C4(0);
    fn_802BA170();
    lbl_803D62B4.view = *fn_802BA2CC(0);
    lbl_803D62B4.eye = lbl_803D62B4.view.Pos();
    lbl_803D62B4.depth = lbl_803D62B4.eye.Ref().z;
    S32 count = 0;
    lbl_803D62B4.f474 = 0;
    lbl_803D62B4.f47c = 0;
    fn_80297F04(&count);
    fn_802B1920(2, 2);
    fn_8031F520();
    fn_8031EC98(9, 3);
    fn_8031EC98(0xb, 3);
    fn_8031EC98(0xd, 2);
    fn_802BD6CC(lbl_804058E4, 1, lbl_80405824);
    for (int j = 0; j < 20; j++)
        if (lbl_803D62B4.slot[j]) fn_8028E4C4(j, idx, &count);
    fn_802BA2C4(0);
    fn_802BA254();
    fn_802B23A0(0);
    fn_802BA2C4(2);
    fn_802BA254();
    fn_80297EB0();
    fn_802B1C0C(0x16);
    fn_802B1920(6, 1);
    if (lbl_803D681C[0]) fn_8028AC74();
}
