// ppcdiff-plain: off random item counts (+0x18, +0x34) loop past the step limit; steered objects below
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=2
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=0 PPC_POKE=0x803D617C=0,0x803D6180=0x01000000,0x803D6184=0,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=2,0x81000038=0x84000000,0x81000040=0x84000100,0x81000041=0,0x81000004=2
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=0.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=1
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=100.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=0,0x804057FC=0x40000000
// ppcdiff-run: PPC_ARGS=a1=0x81000000,a2=1,f2=-1.0 PPC_POKE=0x803D617C=1,0x81000008=0x82000000,0x81000010=0x82000100,0x8100000c=0x3f800000,0x81000014=0x40400000,0x81000018=2,0x8100001c=0x83000000,0x81000020=0x3f000000,0x81000024=0x83000100,0x81000028=0x41200000,0x83000058=0x3f800000,0x83000158=0x40000000,0x81000034=1,0x81000038=0x84000000,0x81000004=3,0x804057FC=0x40a00000
// ppcdiff-run: PPC_POKE=0x803D617C=0,0x803D6180=0
#include "port/types.h"
struct Vec3 {
    F32 x, y, z;
};
struct Color4 {
    Vec3 rgb;
    F32 a;
    void Set(float r, float g, float b, float aa) { rgb.x = r; rgb.y = g; rgb.z = b; a = aa; }
};
// Assignment returns the plain base by value, copies go through Set.
struct Color : Color4 {
    Color() {}
    Color(float r, float g, float b, float aa) { Set(r, g, b, aa); }
    Color(const Color& o) { Set(o.rgb.x, o.rgb.y, o.rgb.z, o.a); }
    Color4 operator=(const Color& o) { Set(o.rgb.x, o.rgb.y, o.rgb.z, o.a); return *this; }
};
inline float R(const Color& c) { return c.rgb.x; }
inline float G(const Color& c) { return c.rgb.y; }
inline float B(const Color& c) { return c.rgb.z; }
inline Color& SetScale(Color& c, const Color& p, float s) { c.Set(R(p) * s, G(p) * s, B(p) * s, 1.0f); return c; }
inline Color Scale(const Color& p, float s) { Color c; return SetScale(c, p, s); }
inline Color Add(const Color& p, const Color& o) { return Color(R(p) + R(o), G(p) + G(o), B(p) + B(o), 1.0f); }

struct Light { Color color; char pad[0x48]; F32 radius; };
struct AmbientRef { GP(Color) color; F32 dist; };
struct LightRef { GP(Light) light; F32 dist; };
struct LightSet {
    S32 pad0;
    U32 nAmbient;
    AmbientRef ambient[2];
    U32 count;
    LightRef refs[3];
    U32 count2;
    LightRef refs2[1];
};
struct LightMgr { S32 count, count2; char pad[8]; };
extern "C" {
extern LightMgr lbl_803D617C;
extern Vec3 lbl_803A8D18;
extern F32 lbl_804057FC;
void fn_802BA708(Vec3*);
void fn_802BA8E8(int, Light*, float);
void fn_8027933C(LightMgr*, int);
}
// Loads the ambient colour (the two nearest ones blended by distance) and the lights of the set.
extern "C" void fn_80277F80(LightSet* o, int near, float scale, float dist)
{
    int slot = 0;
    if (lbl_803D617C.count == 0 && lbl_803D617C.count2 == 0) return;
    if (o->nAmbient) {
        if (o->nAmbient > 1) {
            float d0 = o->ambient[0].dist, d1 = o->ambient[1].dist;
            float s = d0 + d1;
            Color c;
            c = Add(Scale(*o->ambient[0].color, d1 / s), Scale(*o->ambient[1].color, d0 / s));
            PORT_TEMP0(Vec3, p);
            p = c.rgb;
            fn_802BA708(&p);
        } else {
            PORT_TEMP0(Vec3, p);
            p = o->ambient[0].color->rgb;
            fn_802BA708(&p);
        }
    } else {
        PORT_TEMP0(Vec3, p);
        p = lbl_803A8D18;
        fn_802BA708(&p);
    }
    unsigned i;
    for (i = 0; i < o->count; i++) {
        if (near) {
            if (!(dist >= 25.0f)) {
                Light* l = PORT_F(Light*, o, i * 8 + 0x1c);
                if (!(l->radius * l->radius * PORT_F(F32, o, i * 8 + 0x20) >= lbl_804057FC)) fn_802BA8E8(slot++, l, scale);
            }
        } else {
            fn_802BA8E8(slot, PORT_F(Light*, o, i * 8 + 0x1c), scale);
            slot++;
        }
    }
    for (i = 0; i < o->count2; i++, slot++) fn_802BA8E8(slot, o->refs2[i].light, scale);
    fn_8027933C(&lbl_803D617C, slot);
}
