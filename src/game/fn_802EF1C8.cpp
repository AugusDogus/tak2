#include "port/types.h"
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_RET=fn_802EF13C=0 PPC_FEWVALS=2
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
#include "game/vtab.h"
#include "game/fcmp.h"
extern "C" {
extern F32 lbl_8038A2BC[], lbl_8038A2C0[];  // 1.0f, 0.0f
extern F32 lbl_803D5278;               // frame time
float fn_8018CF54(float);                // sqrtf
int fn_802EF028(char* t, char* e, Vec3f* pa, Vec3f* pb, int x);
int fn_802EF13C(char* t, char* e, Vec3f* pa, Vec3f* pb);
void fn_802EED80(char* t, char* subs, int n, int z);
void fn_802EF6F8(char* t, char* e);
void fn_802F0678(char* t, char* e, char* sub, float dt);
void fn_802EF760(char* t, char* e, char* sub);   // r5 = the sub-record (PORT proto_asm 2026-10-06)
}

// Object with vptr at +0x14; slot 3 returns a distance/strength for a point.
struct Probe {
    char pad[0x14];
    VS3(a) virtual float Strength(Vec3f* p);
};

// Every compare of the original is an ordered one (blt, or cror + bso), so a NaN falls through; the helpers of game/fcmp.h keep that.
static inline float Clamp(float v, float lo, float hi) {   // NaN -> lo
    if (!OGe(v, lo)) return lo;
    if (OLe(v, hi)) return v;
    return hi;
}

static inline float Clamp01(float v) {   // NaN -> 1.0
    if (OLt(v, 0.0f)) return 0.0f;
    if (OLe(v, 1.0f)) return v;
    return 1.0f;
}

// Update an influence entity e of system t for the current samples pa/pb: refresh its derived
// bounds (+0x18..0x40), pick the active sample (fn_802EF028/13C), react to state changes (+0x64),
// then fade every sub-influence (0x1c0 bytes each at +0x58) in or out depending on its distance.
extern "C" void fn_802EF1C8(char* t, char* e, Vec3f* pa, Vec3f* pb, int x) {
    char* body = F(char*, e, 0);
    Vec3f v = F(Vec3f, body, 0x64);
    Vec3f sq(v.x * v.x, v.y * v.y, v.z * v.z);
    F(float, e, 0x18) = sq.x + sq.y + sq.z;
    F(Vec3f, e, 0x20) = F(Vec3f, body, 0x58);
    F(Vec3f, e, 0x2c) = F(Vec3f, body, 0x40);
    float len = fn_8018CF54(F(float, e, 0x18) * F(float, e, 0x1c));
    F(float, e, 0x38) = OGe(len, 1.0f) ? 1.0f : len;
    if (F(Probe*, e, 0x3c)) {
        Vec3f p = F(Vec3f, body, 0x34);
        float s = F(Probe*, e, 0x3c)->Strength(&p);
        F(float, e, 0x40) = OLe(s, 0.0f) ? 0.0f : s;
    }
    int k = fn_802EF028(t, e, pa, pb, x);
    int r = fn_802EF13C(t, e, pa + k, pb + k);
    if (r != F(int, e, 0x64)) {
        if (r == 0) fn_802EED80(t, F(char*, e, 0x58), F(int, e, 0x5c), 0);
        else if (F(int, e, 0x60)) fn_802EF6F8(t, e);
        F(int, e, 0x64) = r;
    }
    if (r == 0) return;
    float dt = lbl_803D5278;
    for (int i = 0; i < F(int, e, 0x5c); i++) {
        char* sub = F(char*, e, 0x58) + i * 0x1c0;
        fn_802F0678(t, e, sub, dt);
        Vec3f d;
        int inside;
        if (F(int, e, 0x54)) {
            d = F(Vec3f, sub, 0x120) - pa[k];
            inside = OLt(F(float, e, 0x40) - F(float, sub, 0x1b8), F(float, e, 0x48) * 0.4f);
        } else {
            d = F(Vec3f, sub, 0x120) - pa[k];
            Vec3f pr(d.x * pb[k].x, d.y * pb[k].y, d.z * pb[k].z);
            if (!OLe(pr.x + pr.y + pr.z, 0.0f)) {
                inside = 1;
            } else {
                Vec3f s2(d.x * d.x, d.y * d.y, d.z * d.z);
                inside = OLt(s2.x + s2.y + s2.z, F(float, e, 0x50));
            }
        }
        if (inside) {
            Vec3f s3(d.x * d.x, d.y * d.y, d.z * d.z);
            float m = s3.x + s3.y + s3.z;
            F(float, sub, 0x8c) = Clamp01(1.0f - (m - F(float, t, 0x24c)) * F(float, t, 0x248));
        } else {
            float cur = F(float, sub, 0x8c);
            if (!OLe(cur, 0.1f)) {
                F(float, sub, 0x8c) = Clamp(cur - dt * F(float, t, 0x250), lbl_8038A2C0[0], lbl_8038A2BC[0]);
            } else if (F(int, e, 0x60)) {
                fn_802EF760(t, e, sub);
            } else {
                F(unsigned short, sub, 2) = F(unsigned short, sub, 2) | 1;
            }
        }
    }
}
