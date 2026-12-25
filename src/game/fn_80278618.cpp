#include "port/types.h"
struct Vec3 {
    F32 x, y, z;
};
struct Color {
    Vec3 rgb;
    F32 a;
    Color() {}
    void Set(float r, float g, float b, float aa)
    {
        rgb.x = r;
        rgb.y = g;
        rgb.z = b;
        a = aa;
    }
    Color(const Color& o) { Set(o.rgb.x, o.rgb.y, o.rgb.z, o.a); }
};
struct Light {
    Color color;
    Vec3 pos;
    char pad[0x3c];
    F32 radius;
};
struct LightRef {
    GP(Light) light;
    F32 dist;
};
struct LightSet {
    char pad[0x18];
    U32 count;
    LightRef refs[3];
    U32 count2;
    LightRef refs2[1];
};
extern "C" {
extern S32 lbl_80405800;
extern F32 lbl_804057FC;
void DebugDraw__LineRgb(void*, Vec3*, Vec3*);
}
extern "C" void fn_80278618(LightSet* o, int flag, void* d)
{
    if (lbl_80405800) {
        unsigned i;
        for (i = 0; i < o->count; i++) {
            Light* e = PORT_F(Light*, o, i * 8 + 0x1c);
            float f = PORT_F(F32, o, i * 8 + 0x20);
            PORT_TEMP0(Vec3, pos); pos = e->pos;
            Color c = e->color;
            float t = e->radius * e->radius * f;
            if (!flag || !(t >= lbl_804057FC)) {
                Vec3 col = c.rgb;
                PORT_TEMP0(Vec3, col2); col2 = col;
                DebugDraw__LineRgb(d, &pos, &col2);
            }
        }
        for (i = 0; i < o->count2; i++) {
            Light* e = o->refs2[i].light;
            PORT_TEMP0(Vec3, pos); pos = e->pos;
            Color c = e->color;
            Vec3 col = c.rgb;
            PORT_TEMP0(Vec3, col2); col2 = col;
            DebugDraw__LineRgb(d, &pos, &col2);
        }
    }
}
