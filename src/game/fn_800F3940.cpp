#include "port/types.h"
// ppcdiff-run: PPC_CMPVALS=1
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#define VEC_ONE 1.0f
#include "math/vec.h"
#include "game/vtab.h"
extern "C" {
extern F32 lbl_803D5278[];     // frame time
extern float lbl_8035EBA8[], lbl_8035EBAC[], lbl_8035EBB0[], lbl_8035EBB4[];
extern float lbl_8035EBB8[], lbl_8035EBBC[], lbl_8035EBC0[], lbl_8035EBC4[];
void fn_800F4164(char*);
void fn_800F42A4(char*);
float fn_8018CF54(float);
int fn_800543DC(char*, int, int);
}
// Sub-object at p+0x40c with vptr at +0xa0: slot 15 takes a float, slot 16 none.
struct Anim { char pad[0xa0]; VS8(a) VS7(b) virtual void s15(float); virtual void s16(); };
static inline float Clamp(float v, float lo, float hi) {
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

// Per-frame update of the glider-style steering block p (tilt p+0x694, flaps p+0x688/0x68c).
extern "C" void fn_800F3940(char* p) {
    if (F(int, p, 0x67c) != 0) {
        float t = F(float, p, 0x680) + lbl_803D5278[0];
        F(float, p, 0x680) = t;
        if (t > lbl_8035EBA8[0]) fn_800F4164(p);
    }
    if (F(int, p, 0x654) == 0) return;
    Vec3f ref(lbl_8035EBAC[0], lbl_8035EBB0[0], lbl_8035EBAC[0]);
    char* m = p + 0x40;
    Vec3f a = Vec3f(F(float, m, 0x18), F(float, m, 0x1c), F(float, m, 0x20));
    Vec3f b = Vec3f(F(float, p, 0x40), F(float, m, 4), F(float, m, 8));
    float d = -(a * ref).Ref().Sum();
    float g = (d > lbl_8035EBAC[0]) ? F(float, p, 0x6c0) : F(float, p, 0x6bc);
    F(float, p, 0x694) = (d * g + F(float, p, 0x694)) * F(float, p, 0x6c4);
    F(float, p, 0x694) = Clamp(F(float, p, 0x694), F(float, p, 0x6cc), F(float, p, 0x6d0));
    fn_800F42A4(p);
    if (F(char*, p, 0x62c) != 0 && F(int, p, 0x6a4) == 0) {
        float c = Clamp(F(float, F(char*, p, 0x62c), 8) * lbl_8035EBB8[0] + lbl_8035EBA8[0], lbl_8035EBBC[0], lbl_8035EBB0[0]);
        float step = lbl_803D5278[0] + lbl_803D5278[0];
        float x = F(float, p, 0x688);
        if (x > c) {
            x = x - step;
            F(float, p, 0x688) = x;
            if (x < c) F(float, p, 0x688) = c;
        } else if (x < c) {
            x = x + step;
            F(float, p, 0x688) = x;
            if (x > c) F(float, p, 0x688) = c;
        }
        Vec3f v = F(Vec3f, p, 0x64);
        v *= lbl_8035EBB0[0] / fn_8018CF54((v * v).Ref().Sum());
        Vec3f vn = v;
        float s = Clamp((b * vn).Ref().Sum() * lbl_8035EBC0[0], lbl_8035EBB4[0], lbl_8035EBB0[0]);
        float c2 = s * lbl_8035EBA8[0] + lbl_8035EBA8[0];
        float step2 = lbl_803D5278[0] * lbl_8035EBC4[0];
        float x2 = F(float, p, 0x68c);
        if (x2 > c2) {
            x2 = x2 - step2;
            F(float, p, 0x68c) = x2;
            if (x2 < c2) F(float, p, 0x68c) = c2;
        } else if (x2 < c2) {
            x2 = x2 + step2;
            F(float, p, 0x68c) = x2;
            if (x2 > c2) F(float, p, 0x68c) = c2;
        }
        float h = F(float, F(char*, p, 0x62c), 8);
        F(float, p, 0x6b4) = h;
        if (h < lbl_8035EBAC[0]) F(float, p, 0x6b4) = h * F(float, p, 0x6d4);
        else if (h > lbl_8035EBAC[0]) F(float, p, 0x6b4) = h * F(float, p, 0x6d8);
        if (F(float, p, 0x694) + F(float, p, 0x6b4) < lbl_8035EBB0[0]) F(float, p, 0x6b4) = lbl_8035EBAC[0];
        if (fn_800543DC(F(char*, p, 0x62c), 0, 1) != 0) F(int, p, 0x6a4) = 1;
    }
    char* an = p + 0x40c;
    F(float, p, 0x684) = F(float, p, 0x694);
    F(float, p, 0x4dc) = F(float, p, 0x694) + F(float, p, 0x6b4);
    ((Anim*)an)->s16();
    ((Anim*)an)->s15(F(float, p, 0x694) + F(float, p, 0x6b4));
    F(float, p, 0x6b4) = lbl_8035EBAC[0];
}
