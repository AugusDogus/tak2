#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) gWorld;              // game globals
extern GP(char) gGame;              // globals 2
extern GP(char) gSound;
int ts_PopInt(void*, void*);
float ts_PopFloat(void*, void*);
void ts_PushInt(void*, void*, int);
void ts_PushFloat(void*, void*, float);
struct Color { unsigned char r, g, b, a; };
void fn_80299680(int, float, Color, int, float, float, int, int);
}

static inline Color ToColor(const Vec4f& v) {
    Color c;
    c.r = (int)(v.x * 255.0f);
    c.g = (int)(v.y * 255.0f);
    c.b = (int)(v.z * 255.0f);
    c.a = (int)(v.w * 255.0f);
    return c;
}

// Script (id, t, r, g, b, on, f2, f3, flag): fn_80299680 with the colour (r, g, b, 1) in bytes.
extern "C" void Game__FadeOutLikeThis(char* a, void* b) {
    int id = ts_PopInt(a, b);
    int on = 1;
    float t = ts_PopFloat(a, b);
    float r = ts_PopFloat(a, b);
    float g = ts_PopFloat(a, b);
    float bl = ts_PopFloat(a, b);
    if (!ts_PopInt(a, b)) on = 0;
    float f2 = ts_PopFloat(a, b);
    float f3 = ts_PopFloat(a, b);
    int flag = ts_PopInt(a, b) ? 1 : 0;
    Vec4f v;
    v.x = r;
    v.y = g;
    v.z = bl;
    v.w = 1.0f;
    fn_80299680(id, t, ToColor(v), on, f2, f3, flag, 0);
}
