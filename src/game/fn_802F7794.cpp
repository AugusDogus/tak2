#include "port/types.h"
#ifdef TAK2_HOST
#include <string.h>
#else
extern "C" void* memset(void*, int, unsigned);
#endif
struct V3 {
    F32 x, y, z;
    V3() {}
    V3(float a, float b, float c) { x = a; y = b; z = c; }
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct Src { S32 on, infinite; V3 pos, color; F32 fallStart, fallOff; Src() {} };    // 0x28 bytes
struct Light { char pad[0x34]; Light() {} };
struct O;
extern "C" void WorldLighting__SetLight(O* o, unsigned i, int on, int infinite, V3* pos, V3* color, float start, float off);
// Sky and light settings with their defaults.
struct O {
    V3 sky; F32 clipNear; F32 clipFar; F32 fogDensity; F32 fogStart; F32 fogEnd; V3 fogColor; V3 shadowColor;
    F32 shadowAlpha; V3 ambient;
    Src src[5];         // +0x48
    Light light[5];     // +0x110
    S32 handle[5];      // +0x214
    O() {}
};
#ifndef TAK2_HOST
inline void* operator new(unsigned, void* p) { return p; }
#else
#include <new>
#endif
extern "C" O* fn_802F7794(O* o)
{
    new (o) O;
    o->sky.Set(148.0f, 176.0f, 180.0f);
    o->clipNear = 0.1f;
    o->clipFar = 500.0f;
    o->fogDensity = 0.2f;
    o->fogStart = 0.4f;
    o->fogEnd = 1.0f;
    o->fogColor = o->sky;
    o->shadowColor.Set(208.0f, 208.0f, 208.0f);
    o->shadowAlpha = 255.0f;
    o->ambient.Set(0.25f, 0.25f, 0.25f);
    memset(o->src, 0, sizeof(o->src));
    V3 pos, color;
    pos.Set(783.89795f, 490.066f, 782.696f);
    color.Set(0.48600003f, 0.43200004f, 0.43400002f);
    WorldLighting__SetLight(o, 0, 1, 1, &pos, &color, 1.0f, 1.0f);
    pos.Set(-103.772f, 128.638f, -59.1549f);
    color.Set(0.28054905f, 0.24211767f, 0.2959216f);
    WorldLighting__SetLight(o, 1, 1, 1, &pos, &color, 4.0f, 6.0f);
    int j = 0;
    for (int i = 0; i < 5; i++) {
        if (j <= 4) {
            o->handle[j] = 0;
            j++;
        }
    }
    return o;
}
