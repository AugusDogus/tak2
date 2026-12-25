#include "port/types.h"
struct V3 {
    F32 x, y, z;
    V3() {}
    void Set(float a, float b, float c) { x = a; y = b; z = c; }
};
struct V2 {
    F32 x, y;
    V2() {}
    V2(float a, float b) { x = a; y = b; }
    void Set(float a, float b) { x = a; y = b; }
};
struct Color { U8 r, g, b, a; };
extern "C" {
void* memset(void*, int, unsigned int);
int fn_8029F2E4(int, int, int, int, V3*, V2*, Color*, int);
int EffectHandle__SetFrontPriority(int);
}
struct FlareSet { char pad[0x34]; S32 prim; };
extern "C" void fn_802F372C(FlareSet* o, int tex) {
    Color col[4];
    memset(col, 0, sizeof(col));
    V3 pos[4];
    pos[0].Set(0.0f, 0.0f, 0.0f);
    pos[1].Set(1.0f, 0.0f, 0.0f);
    pos[2].Set(1.0f, 1.0f, 0.0f);
    pos[3].Set(0.0f, 1.0f, 0.0f);
    V2 c(0.5f, 0.5f);
    V2 h(0.015625f, 0.015625f);
    V2 uv[4];
    uv[0].Set(c.x - h.x, c.y - h.y);
    uv[1].Set(c.x + h.x, c.y - h.y);
    uv[2].Set(c.x + h.x, c.y + h.y);
    uv[3].Set(c.x - h.x, c.y + h.y);
    o->prim = fn_8029F2E4(tex, 0x46, 0x8000, 0x120, pos, uv, col, -1);
    EffectHandle__SetFrontPriority(o->prim);
}
