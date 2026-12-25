// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80274F60=0x92100000 PPC_POKE=0x92000030=0,0x92100000=0x00040000,0x92100004=0x92200000,0x92100008=0x92210000,0x9210000c=0x92220000,0x92100010=0x92230000,0x9220004c=0,0x92200000=0x3f800000,0x92200004=0x40000000,0x92200008=0x40400000,0x92200060=0x3f000000,0x92200028=0x40400000,0x9220002c=0x40800000,0x92200030=0x41400000,0x92200070=2,0x9221004c=4,0x92210000=0x40000000,0x92210004=0x40400000,0x92210008=0x40800000,0x92210060=0x3f000000,0x92210028=0x40400000,0x9221002c=0x40800000,0x92210030=0x41400000,0x92210070=2,0x9222004c=5,0x92220000=0x40400000,0x92220004=0x40800000,0x92220008=0x40a00000,0x92220060=0x3f000000,0x92220028=0x40400000,0x9222002c=0x40800000,0x92220030=0x41400000,0x92220070=2,0x9223004c=7,0x92230000=0x40800000,0x92230004=0x40a00000,0x92230008=0x40c00000,0x92230060=0x3f000000,0x92230028=0x40400000,0x9223002c=0x40800000,0x92230030=0x41400000,0x92230070=2
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_RET=fn_80274F60=0 PPC_POKE=0x92000030=0
// ppcdiff-run: PPC_ARGS=a1=0x92000000 PPC_POKE=0x92000030=1
// ppcdiff-run: PPC_RET=fn_80274F60=1 PPC_FEWVALS=2
// ppcdiff-run: PPC_CMPVALS=1
// ppcdiff-run: PPC_FEWVALS=2
// ppcdiff-run: PPC_FEWVALS=3 PPC_SEEDSTUB=1
#include "math/vec.h"
struct Color4 {
    F32 r, g, b, a;
    void Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
};
// Assignment returns the plain base by value, copies go through Set.
struct Color : Color4 {
    const Color& Ref() const { return *this; }
    Color() {}
    Color(float ar, float ag, float ab, float aa) { Set(ar, ag, ab, aa); }
    Color(const Color& o) { Set(o.r, o.g, o.b, o.a); }
    Color4 operator=(const Color& o) { Set(o.r, o.g, o.b, o.a); return *this; }
};
inline float R(const Color& c) { return c.r; }
inline float G(const Color& c) { return c.g; }
inline float B(const Color& c) { return c.b; }
inline Color& SetScale(Color& c, const Color& p, float s) { c.Set(R(p) * s, G(p) * s, B(p) * s, 1.0f); return c; }
inline Color Scale(const Color& p, float s) { Color c; return SetScale(c, p, s); }
inline void NormFast(Vec3f& r) { float l = r.Length(); r *= 1.0f / l; }
struct Light {
    Color color;
    Vec3f pos;
    char pad1c[0xc];
    Vec3f dir;
    char pad34[0x18];
    U32 type;
    char pad50[0x10];
    F32 scale;
    char pad64[0xc];
    U32 flags;
};
struct LightMgr {
    U32 count, count2, nAmbient, nDir, nPoint;
    GP(GP(Light)) lights;
    GP(GP(Light)) lights2;
    char pad1c[0x14];
    S32 f30, f34, f38;
};
struct Chunk {
    U16 count;
    GP(Light) lights[1];
};
extern "C" {
extern S32 lbl_803D53F4[];
Chunk* fn_80274F60(int, const char*, int, int);
}
// Loads the light chunk "1000", scales the colours, normalises the directions and counts the kinds.
extern "C" void fn_80278358(LightMgr* o)
{
    o->count = 0;
    if (o->f30)
        return;
    Chunk* c = fn_80274F60(0x200, "1000", lbl_803D53F4[0], 0);
    if (!c)
        return;
    o->lights = c->lights;
    o->count = c->count;
    o->f30 = 1;
    o->f38 = 1;
    for (U32 i = 0; i < o->count; i++) {
        Light* l = o->lights[i];
        switch (l->type) {
        case 0:
            l->flags |= 1;
            l->color = Scale(l->color, l->scale).Ref();
            o->nPoint++;
            break;
        case 4:
            l->flags |= 1;
            NormFast(l->dir);
            l->color = Scale(l->color, l->scale).Ref();
            o->nDir++;
            break;
        case 5:
            l->flags |= 1;
            o->nAmbient++;
            break;
        }
    }
}
