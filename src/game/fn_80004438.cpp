#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_SEEDSTUB=1
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"

extern "C" {
extern F32 lbl_80345024[], lbl_80345028[], lbl_8034502C[], lbl_80345030[];
extern F32 lbl_80345034[], lbl_80345038[];
extern F32 lbl_80406F68;             // pi
extern char* const lbl_80404EDC;
extern GP(char) lbl_80404F64;
extern char lbl_803D6148[], lbl_803D53E4[];
extern S32 lbl_80404CE0;
extern S32 lbl_80405B44, lbl_80405B48, lbl_80405B4C;   // static-init guards
extern Vec3f lbl_803BE9AC[];          // static offset
extern Vec3f lbl_803BE9B8[];          // static quads[4][4]
extern Vec2f lbl_803BEA78[];          // static uvs[4]
void fn_8010F194(void*, void*);
void fn_8005559C(void*, int, int, float);
int fn_80214620(void*, int);
char* fn_8021467C(void*, int);
Vec3f* fn_80217598(void);
void fn_80217548(void*, Vec3f*);
void fn_80217568(void*, void*);
Vec3f* fn_80217590(void*);
void fn_802174F8(void*, Vec3f*);
int fn_80190E70(const char*);                         // strlen
char* fn_801CBA50(void*, const char*, int, int);
char* fn_801D5A28(const char*);
float fn_8018C24C(float, float);                      // atan2f
float fn_8018D424(float);                             // sinf
float fn_8018D25C(float);                             // cosf
int fn_80066874(void);
float fn_800679F0(float);
int fn_8029F1D4(void*);
void* fn_8029FEEC(int);
void* fn_8029F2E4(void*, int, int, int, Vec3f*, Vec2f*, S32*, int);
}

static inline float Atan2(float y, float x) {
    float z = lbl_80345024[0];
    if (x == z) {
        if (y == z) return z;
        if (y > z) return lbl_80406F68 * lbl_8034502C[0];
        return -lbl_80406F68 * lbl_8034502C[0];
    }
    return fn_8018C24C(y, x);
}

static inline void Copy9(F32* d, const F32* s) {
    d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; d[3] = s[3]; d[4] = s[4];
    d[5] = s[5]; d[6] = s[6]; d[7] = s[7]; d[8] = s[8];
}

extern "C" void fn_80004438(char* p) {
    fn_8010F194(F(GP(void), p, 0x0), p + 0x8);
    F(GP(char), p, 0x130) = F(GP(char), F(GP(char), p, 0x0), 0x64dc);
    fn_8005559C(lbl_80404EDC + 0x516c, 0, 0, lbl_80345024[0]);

    char* cam = F(GP(char), F(GP(char), p, 0x0), 0x5bc4);
    if (fn_80214620(cam + 0x70, 4)) {
        F(F32, cam, 0x8c) = lbl_80345024[0];
        if (F(S32, cam, 0x84)) {
            F(F32, cam, 0x8c) = F(F32, cam, 0x88);
            F(Vec3f, cam, 0x94) = F(Vec3f, cam, 0x40);
            Copy9(&F(F32, cam, 0xa0), &F(F32, cam, 0x4c));
        }
    }

    char* view = fn_8021467C(F(GP(char), F(GP(char), p, 0x0), 0x5bc4) + 0x70, 4);
    F(Vec3f, p, 0x150) = *fn_80217598();
    // the original's guarded function-local statics, used at their own addresses (the quads keep pointers to the tables)
    if (!lbl_80405B44) {
        lbl_80405B44 = 1;
        lbl_803BE9AC[0] = Vec3f(lbl_80345024[0], lbl_80345028[0], lbl_80345024[0]);
    }
    Vec3f eye = F(Vec3f, F(GP(char), p, 0x130), 0x34) + lbl_803BE9AC[0];
    fn_80217548(view, &eye);
    fn_80217568(view, lbl_803D6148);

    // aim at the level's named target object if there is one, else along the start yaw
    char* tgt = 0;
    if (fn_80190E70(F(GP(char), p, 0x130) + 0x4fc))
        tgt = fn_801CBA50(lbl_803D53E4, F(GP(char), p, 0x130) + 0x4fc, 0, 0);
    if (!tgt) {
        char* o = fn_801D5A28(F(GP(char), p, 0x130) + 0x4fc);
        if (o) tgt = F(GP(char), o, 0x80);
    }
    Vec3f* dir;
    if (tgt) {
        char* t = tgt + 0x10;
        Vec3f at(F(F32, t, 0x30), F(F32, t, 0x34), F(F32, t, 0x38));
        F(Vec3f, p, 0x134) = at - *fn_80217590(view);
        dir = &F(Vec3f, p, 0x134);
    } else {
        char* m = F(GP(char), F(GP(char), p, 0x0), 0x5bc4);
        float a = Atan2(-F(F32, m, 0x64), -F(F32, m, 0x6c));
        float s = fn_8018D424(a);
        float c = fn_8018D25C(a);
        float zero = lbl_80345024[0];
        dir = &F(Vec3f, p, 0x134);
        F(F32, p, 0x134) = s;
        dir->z = c;
        dir->y = zero;
    }
    fn_802174F8(view, dir);
    F(F32, p, 0x15c) = lbl_80345030[0];
    fn_80066874();
    F(F32, p, 0x160) = fn_800679F0(F(F32, p, 0x15c));

    F(F32, p, 0x144) = Atan2(F(F32, p, 0x134), dir->z);
    float y = dir->y;
    float pitch = Atan2(y, fn_8018CF54(F(F32, p, 0x134) * F(F32, p, 0x134) + dir->z * dir->z));
    F(F32, p, 0x148) = pitch;
    F(F32, p, 0x14c) = F(F32, p, 0x144);
    F(F32, p, 0x140) = pitch;
    fn_8029F1D4(F(GP(void), F(GP(char), lbl_80404F64, 0x388c), 0x1a8));

#define Z lbl_80345024[0]
#define H lbl_8034502C[0]
#define O lbl_80345034[0]
    Vec3f (*quads)[4] = (Vec3f (*)[4])lbl_803BE9B8;
    if (!lbl_80405B48) {
        lbl_80405B48 = 1;
        quads[0][0] = Vec3f(Z, Z, Z); quads[0][1] = Vec3f(H, Z, Z); quads[0][2] = Vec3f(H, H, Z); quads[0][3] = Vec3f(Z, H, Z);
        quads[1][0] = Vec3f(O, Z, Z); quads[1][1] = Vec3f(H, Z, Z); quads[1][2] = Vec3f(H, H, Z); quads[1][3] = Vec3f(O, H, Z);
        quads[2][0] = Vec3f(O, O, Z); quads[2][1] = Vec3f(H, O, Z); quads[2][2] = Vec3f(H, H, Z); quads[2][3] = Vec3f(O, H, Z);
        quads[3][0] = Vec3f(Z, O, Z); quads[3][1] = Vec3f(H, O, Z); quads[3][2] = Vec3f(H, H, Z); quads[3][3] = Vec3f(Z, H, Z);
    }
    Vec2f* uvs = lbl_803BEA78;
    if (!lbl_80405B4C) {
        lbl_80405B4C = 1;
        uvs[0] = Vec2f(lbl_80345038[0], Z); uvs[1] = Vec2f(O, Z); uvs[2] = Vec2f(O, O); uvs[3] = Vec2f(lbl_80345038[0], O);
    }
#undef Z
#undef H
#undef O

    void* r = fn_8029FEEC(0x13);
    GP(void)* out = &F(GP(void), p, 0x164);
    Vec3f (*q)[4] = quads;
    do {
        *out = fn_8029F2E4(r, 0, 0xfffe, 0x20, *q, uvs, &lbl_80404CE0, -1);
        out++;
        q++;
    } while (out <= &F(GP(void), p, 0x170));
}
