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
extern S32 gLevelDbl[];
Chunk* dblFindSection(int, const char*, int, int);
}
// Loads the light chunk "1000", scales the colours, normalises the directions and counts the kinds.
extern "C" void fn_80278358(LightMgr* o)
{
    o->count = 0;
    if (o->f30)
        return;
    Chunk* c = dblFindSection(0x200, "1000", gLevelDbl[0], 0);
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
