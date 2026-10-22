#include "port/types.h"
#define F(T, p, off) PORT_F(T, p, off)
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_8035A430[];       // 0.0 (viewing distance used for the LOD choice)
extern F32 lbl_804055D0;
extern GP(char) lbl_80405780;         // name table
int fn_80257444(char*, char*, int, int);
float fn_8018CF54(float);
void* memset(void*, int, ...);
}
struct WorldObj { char pad[0x30]; VS8(a) VS8(b) VS1(c) virtual void s17(); };

// Level-of-detail node of p's model: null when the model is hidden, else the entry for the current distance.
static inline char* Pick(char* p) {
    char* n = F(GP(char), p, 0x80);
    float k = lbl_8035A430[0];
    if (F(U8, n, 1) & 0x20) return 0;
    if (!(F(U16, n, 2) & 4)) return F(GP(char), n, 0x78);
    char* c = F(GP(char), n, 0x78);
    if (k < F(F32, c, 8)) return F(GP(char), c, 0);
    if (k < F(F32, c, 0xc)) return F(GP(char), c, 4);
    return F(GP(char), c, 8);
}
static inline void CopyM(Mtx33* d, Mtx33* s) {
    d->m[0] = s->m[0]; d->m[1] = s->m[1]; d->m[2] = s->m[2];
    d->m[3] = s->m[3]; d->m[4] = s->m[4]; d->m[5] = s->m[5];
    d->m[6] = s->m[6]; d->m[7] = s->m[7]; d->m[8] = s->m[8];
}
static inline void Ident(Mtx33& m) {
    m.m[4] = 1.0f; m.m[8] = 1.0f; m.m[0] = 1.0f;
    m.m[1] = 0.0f; m.m[2] = 0.0f; m.m[3] = 0.0f; m.m[5] = 0.0f; m.m[6] = 0.0f; m.m[7] = 0.0f;
}

// Fit a bounding box (corners from the LOD node) to the model p: centre, half extents, identity frames,
// the "throne" sound handle and the two scale matrices (x10000 and its inverse).
struct Name40 { char c[0x40]; };
struct Str7 { char c[7]; };
extern "C" const char lbl_8035A428[];   // "throne"
extern "C" void fn_800A0B50(char* p) {
    Vec3f a = F(Vec3f, Pick(p), 0x14);
    Vec3f b = F(Vec3f, Pick(p), 0x20);
    Vec3f c = (b - a) * 0.5f;
    Vec3f e = Vec3f(-c.x, -c.y, -c.z);
    F(Vec3f, p, 0x13c) = e;
    F(Vec3f, p, 0x148) = c;
    F(F32, p, 0x154) = F(Vec3f, p, 0x148).Length();
    Vec3f s = a + b;
    Vec3f mid = s * 0.5f;
    F(Vec3f, p, 0x1ec) = mid;
    Mtx33 m;
    Ident(m);
    CopyM(&F(Mtx33, p, 0x1f8), &m);
    ((WorldObj*)p)->s17();
    F(Vec3f, p, 0x2dc) = mid;
    CopyM(&F(Mtx33, p, 0x2e8), &m);
    ((WorldObj*)p)->s17();
    lbl_804055D0 = 14.0f;
    // char name[0x40] = "throne": the string from .rodata, the rest cleared (as the original); passed by address to fn_80257444,
    // so it lives in guest memory on the host
    PORT_TEMP0(Name40, namew);
    char* name = namew.c;
    *(Str7*)name = *(const Str7*)lbl_8035A428;
    memset(name + 7, 0, 0x40 - 7);
    F(S32, p, 0x348) = fn_80257444(lbl_80405780, name, -1, 0x40);
    float ten = 10.0f;
    float big = 10000.0f;
    F(F32, p, 0x1a4) = big;
    F(F32, p, 0x19c) = ten;
    F(F32, p, 0x1a0) = 1.0f / ten;
    float inv = 1.0f / big;
    F(F32, p, 0x1c4) = big;
    F(F32, p, 0x1a8) = 0.0f; F(F32, p, 0x1ac) = 0.0f; F(F32, p, 0x1b0) = 0.0f;
    F(F32, p, 0x1b4) = big;
    F(F32, p, 0x1b8) = 0.0f; F(F32, p, 0x1bc) = 0.0f; F(F32, p, 0x1c0) = 0.0f;
    F(F32, p, 0x1c8) = inv;
    F(F32, p, 0x1e8) = inv;
    F(F32, p, 0x1e4) = 0.0f;
    F(F32, p, 0x1cc) = 0.0f; F(F32, p, 0x1d0) = 0.0f; F(F32, p, 0x1d4) = 0.0f;
    F(F32, p, 0x1d8) = inv;
    F(F32, p, 0x1dc) = 0.0f; F(F32, p, 0x1e0) = 0.0f;
    F(S32, p, 0x360) = 0;
    F(F32, p, 0x354) = F(F32, p, 0x34c);
}
