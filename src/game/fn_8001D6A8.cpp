#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;
extern char lbl_803D5340[];
char* fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB5A4(void*, void*, float);
char* fn_802AB73C(void*, void*, S32*);
void fn_801BB9E0(void*);
void fn_801BBA44(void*);

extern F32 lbl_8034698C[], lbl_80346990[], lbl_80346994[];
float fn_8026BB1C(void*);
}
static inline char* Player0() {
    char* g = lbl_80404F64;
    return F(unsigned, g, 0x3e4) ? F(char*, g, 0x3dc) : 0;
}
struct Blend {
    char pad[0xa0];
    virtual void p0(); virtual void p1(); virtual void p2(); virtual void p3(); virtual void p4();
    virtual void p5(); virtual void p6(); virtual void p7(); virtual void p8(); virtual void p9();
    virtual void p10(); virtual void p11(); virtual void p12(); virtual void p13(); virtual void p14();
    virtual void SetB(float);   // +0x80
    virtual void SetA(float);   // +0x88
};
static inline void Approach(float& r, float cur, float target) {
    if (cur > target) {
        r = cur - lbl_80346990[0];
        if (r < target) r = target;
    } else if (cur < target) {
        r = cur + lbl_80346990[0];
        if (r > target) r = target;
    } else {
        r = target;
    }
}
static inline void SetBlend(char* self, float v) {
    ((Blend*)(self + 0x40c))->SetA(v);
    ((Blend*)(self + 0x40c))->SetB(v);
}

// Script (target, t0, t1, limit, object, scale): ease the caller's blend value (+0x438) toward
// target in 0.15 steps; when the object's timed window has passed, cap by the player's speed.
extern "C" void fn_8001D6A8(char* a, void* b) {
    char* self = F(char*, a, 0xc8);
    float target = fn_802AB6B8(a, b);
    float t0 = fn_802AB6B8(a, b);
    float t1 = fn_802AB6B8(a, b);
    float limit = fn_802AB6B8(a, b);
    void* o = (void*)fn_802AB650(a, b);
    float scale = fn_802AB6B8(a, b);
    float k = fn_8026BB1C(o);
    float cur = F(float, self, 0x438);
    float t = t0 * k - t1 * k;
    float v;
    if (t > limit || limit == lbl_8034698C[0]) {
        Approach(v, cur, target);
        SetBlend(self, v);
    } else if (t < limit) {
        char* p = Player0();
        float m = F(Vec3f, p, 0x64).Length() * lbl_80346994[0];
        float lim = target * scale;
        if (lim < m) lim = m;
        Approach(v, cur, lim);
        if (lim < target) v = target;
        SetBlend(self, v);
    }
}
