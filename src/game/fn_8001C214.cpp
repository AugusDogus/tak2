#include "port/types.h"
#define F(T, p, off) (*(T*)((char*)(p) + (off)))
#include "math/vec.h"
extern "C" {
extern GP(char) lbl_80404F64;              // game globals
extern GP(char) lbl_80404EDC;              // globals 2
extern GP(char) lbl_80405788;
int fn_802AB650(void*, void*);
float fn_802AB6B8(void*, void*);
void fn_802AB564(void*, void*, int);
void fn_802AB5A4(void*, void*, float);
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
extern "C" void fn_8001C214(char* a, void* b) {
    int id = fn_802AB650(a, b);
    int on = 1;
    float t = fn_802AB6B8(a, b);
    float r = fn_802AB6B8(a, b);
    float g = fn_802AB6B8(a, b);
    float bl = fn_802AB6B8(a, b);
    if (!fn_802AB650(a, b)) on = 0;
    float f2 = fn_802AB6B8(a, b);
    float f3 = fn_802AB6B8(a, b);
    int flag = fn_802AB650(a, b) ? 1 : 0;
    Vec4f v;
    v.x = r;
    v.y = g;
    v.z = bl;
    v.w = 1.0f;
    fn_80299680(id, t, ToColor(v), on, f2, f3, flag, 0);
}
