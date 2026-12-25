// ppcdiff-run: PPC_ARGS=a1=0x92500000
#include "port/types.h"
struct Tex;
struct Vec3 { F32 x, y, z; Vec3() {} void Set(float a, float b, float c) { x = a; y = b; z = c; } };
struct Vec2 { F32 x, y; Vec2() {} void Set(float a, float b) { x = a; y = b; } };
struct Quad;
extern "C" GP(Tex) lbl_80406440;                    // gauge textures
extern "C" char lbl_8036A198[];                     // vtable
extern "C" void fn_8029F1D4(Tex*);                  // select the quad texture set
extern "C" Quad* fn_8029F2E4(int, int, int, int, Vec3*, Vec2*, int, int);   // in a5=12 a6=8   create a screen quad
extern "C" void fn_8029F8BC(Quad*, int);            // quad alpha
extern "C" int fn_800F0F1C(int);                    // texture of marker i
struct Sprite {
    F32 x, y, w, h;
    GP(Quad) quad;
};
struct Gauge {
    Sprite marker[2];
    Sprite bar;
    Sprite cap[2];
    F32 f64, f68;
    GP(char) vt;
};
// HUD gauge constructor: two markers, the bar (y is its centre line) and two end caps, all hidden.
extern "C" Gauge* fn_800F1964(Gauge* g)
{
    g->vt = lbl_8036A198;
    g->marker[0].x = 0.0f;
    g->marker[0].y = 208.0f / 448.0f;
    g->marker[0].w = 0.03125f;
    g->marker[0].h = 0.03125f;
    g->marker[0].quad = 0;
    g->marker[1] = g->marker[0];
    g->marker[1].y = 0.5f;
    g->bar.x = 0.0f;
    g->bar.y = 0.495f;
    g->bar.w = 1.0f;
    g->bar.h = 0.12f;
    g->bar.quad = 0;
    g->cap[0].x = 0.0f;
    g->cap[0].y = 216.0f / 448.0f;
    g->cap[0].w = 0.03125f;
    g->cap[0].h = 0.03125f;
    g->cap[0].quad = 0;
    g->cap[1].x = 0.96875f;
    g->cap[1].y = 216.0f / 448.0f;
    g->cap[1].w = 0.03125f;
    g->cap[1].h = 0.03125f;
    g->cap[1].quad = 0;
    PORT_TEMP0(Vec3, v[4]);
    PORT_TEMP0(Vec2, uv[4]);
    fn_8029F1D4(lbl_80406440);
    uv[0].Set(0.0f, 0.0f);
    uv[1].Set(1.0f, 0.0f);
    uv[2].Set(1.0f, 1.0f);
    uv[3].Set(0.0f, 1.0f);
    {
        float x0 = g->cap[0].x, y0 = g->cap[0].y;
        v[0].Set(x0, y0, 0.0f);
        v[1].Set(x0 + g->cap[0].w, y0, 0.0f);
        v[2].Set(x0 + g->cap[0].w, y0 + g->cap[0].h, 0.0f);
        v[3].Set(x0, y0 + g->cap[0].h, 0.0f);
        g->cap[0].quad = fn_8029F2E4(0x12, 0x8000, 0x2002, 0x408, v, uv, 0, -1);
        fn_8029F8BC(g->cap[0].quad, 0);
    }
    {
        float x0 = g->cap[1].x, y0 = g->cap[1].y;
        v[0].Set(x0, y0, 0.0f);
        v[1].Set(x0 + g->cap[1].w, y0, 0.0f);
        v[2].Set(x0 + g->cap[1].w, y0 + g->cap[1].h, 0.0f);
        v[3].Set(x0, y0 + g->cap[1].h, 0.0f);
        g->cap[1].quad = fn_8029F2E4(0x13, 0x8000, 0x2002, 0x408, v, uv, 0, -1);
        fn_8029F8BC(g->cap[1].quad, 0);
    }
    for (int i = 0; i < 2; i++) {
        int tex = fn_800F0F1C(i);
        float x0 = g->marker[i].x, y0 = g->marker[i].y;
        v[0].Set(x0, y0, 0.0f);
        v[1].Set(x0 + g->marker[i].w, y0, 0.0f);
        v[2].Set(x0 + g->marker[i].w, y0 + g->marker[i].h, 0.0f);
        v[3].Set(x0, y0 + g->marker[i].h, 0.0f);
        g->marker[i].quad = fn_8029F2E4(tex, 0x8000, 0x2002, 0x408, v, uv, 0, -1);
        fn_8029F8BC(g->marker[i].quad, 0);
    }
    float half = g->bar.h * 0.5f;
    float x0 = g->bar.x, y0 = g->bar.y - half;
    float x1 = x0 + g->bar.w, y1 = g->bar.y + half;
    v[0].Set(x0, y0, 0.0f);
    v[1].Set(x1, y0, 0.0f);
    v[2].Set(x1, y1, 0.0f);
    v[3].Set(x0, y1, 0.0f);
    g->bar.quad = fn_8029F2E4(0x15, 0x8000, 0x2001, 0x408, v, uv, 0, -1);
    fn_8029F8BC(g->bar.quad, 0);
    g->f64 = 0.0f;
    g->f68 = 0.0f;
    return g;
}
