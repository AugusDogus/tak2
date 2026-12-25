// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40000000,0x83000104=0x3f800000,0x83000108=0,0x83000300=0x3f800000,0x83000304=0,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40400000,0x83000104=0,0x83000108=0,0x83000300=0,0x83000304=0x40266666,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=1,0x81000000=4,0x81000014=0x82000000,0x82000000=0x83000000,0x82000004=0x83000100,0x82000008=0x83000200,0x8200000c=0x83000300,0x8300004c=0,0x8300014c=4,0x8300024c=5,0x8300034c=4,0x83000100=0x40000000,0x83000104=0x3f800000,0x83000108=0,0x83000300=0x3f800000,0x83000304=0,0x83000308=0,0x81000004=2,0x81000018=0x84000000,0x84000000=0x85000000,0x84000004=0x85000100,0x8500004c=0,0x8500014c=3,0x8300014c=1,0x8300034c=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=1,0x81000038=0
// ppcdiff-run: PPC_ARGS=a1=0x81000000 PPC_POKE=0x81000030=0
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
#include "port/types.h"
struct Vec3 {
    F32 x, y, z;
    void Set(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};
struct Color {
    F32 r, g, b, a;
    void Set(float ar, float ag, float ab, float aa)
    {
        r = ar;
        g = ag;
        b = ab;
        a = aa;
    }
    Color() {}
    Color(const Color& o) { Set(o.r, o.g, o.b, o.a); }
    const Color& Ref() const { return *this; }
    float Sum() const { return r + g + b; }
};
struct Light {
    Color color;
    Vec3 pos;
    char pad1c[0x30];
    S32 type;
};
struct Lights {
    U32 count;
    U32 count2;
    char pad8[0xc];
    GP(GP(Light)) lights;
    GP(GP(Light)) lights2;
    char pad1c[0x14];
    S32 active;
    char pad34[4];
    S32 enabled;
    GP(Light)& Light2(int i) { return lights2[i]; }
    int On() const { return active && enabled; }
};
// Colour product; the value-returning getters are what the original has, they decide the store addressing.
static inline float R(const Color& c) { return c.r; }
static inline float G(const Color& c) { return c.g; }
static inline float B(const Color& c) { return c.b; }
static inline float A(const Color& c) { return c.a; }
static inline Color& SetMul(Color& c, const Color& p, const Color& o) { c.Set(R(p) * R(o), G(p) * G(o), B(p) * B(o), A(p) * A(o)); return c; }
static inline Color Mul(const Color& p, const Color& o)
{
    Color c;
    return SetMul(c, p, o);
}
extern "C" {
extern F32 lbl_80405804;
extern U32 lbl_803D5268[];
void fn_8028B0A0(void);
void fn_80278D94(Lights*, Light*);
void fn_8028AB9C(Light*);
void fn_8028B404(Vec3*, Vec3*);
}
// Per-frame light update: advances the light clock, animates the lights and sets the strongest directional one.
extern "C" void fn_80278B1C(Lights* o)
{
    if (!o->On()) return;
    fn_8028B0A0();
    lbl_80405804 += (float)lbl_803D5268[0] * 0.001f;
    Light* best = 0;
    float mx = 0.0f;
    unsigned i;
    for (i = 0; i < o->count; i++) {
        Light* l = o->lights[i];
        if (l->type == 0) fn_80278D94(o, l);
        if (l->type == 4) {
            float s = Mul(l->color, l->color).Ref().Sum();
            if (s > mx) {
                mx = s;
                best = l;
            }
        }
        if (l->type == 5) fn_8028AB9C(l);
    }
    for (i = 0; i < o->count2; i++) {
        if (o->Light2(i)->type == 0) fn_80278D94(o, o->Light2(i));
    }
    if (best) {
        Vec3 col;
        col.Set(best->color.r, best->color.g, best->color.b);
        PORT_TEMP0(Vec3, pos); pos = best->pos;
        PORT_TEMP0(Vec3, dir); dir = col;
        fn_8028B404(&pos, &dir);
    }
    for (i = 0; i < o->count2; i++) {
        if (o->Light2(i)->type == 0) fn_80278D94(o, o->Light2(i));
    }
}
