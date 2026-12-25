#include "port/types.h"
// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB6B8=1/2/3/4/5/6/7
#include "math/vec.h"
extern "C" {
extern char lbl_803D617C[];              // light manager
void* memset(void*, int, unsigned long);
void fn_802787E8(char*, void*);           // register a light
void fn_802AB564(void*, void*, void*);    // push an object result
float fn_802AB6B8(void*, void*);         // pop a float argument
}
struct Color {
    F32 r, g, b, a;
    Color() {}
    Color(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; }
    Color Set(float ar, float ag, float ab, float aa) { r = ar; g = ag; b = ab; a = aa; return *this; }
    Color operator=(const Color& o) { return Set(o.r, o.g, o.b, o.a); }
};
struct Light {
    Color color;
    Vec3f pos;
    char p1c[0x4c - 0x1c];
    S32 f4c;
    F32 att0, att1, att2;
    char p5c[0xbc - 0x5c];
    void SetPos(const Vec3f& p) { pos = p; }
    void SetAtt(float a, float b, float c) { att0 = a; att1 = b; att2 = c; }
    void Clear() { memset(this, 0, sizeof(*this)); }
};
// Script command "create light": pops position (x, y, z), colour (r, g, b) and the attenuation, creates a zeroed
// 0xbc-byte light (colour alpha 1, attenuation 0 / 0 / given), registers it and pushes it as the result.
extern "C" void fn_800971C4(void* vm, void* ctx)
{
    PORT_TEMP0(Vec3f, pos);
    Vec3f* p = &pos;
    p->x = fn_802AB6B8(vm, ctx);
    p->y = fn_802AB6B8(vm, ctx);
    p->z = fn_802AB6B8(vm, ctx);
    float r = fn_802AB6B8(vm, ctx);
    float g = fn_802AB6B8(vm, ctx);
    float b = fn_802AB6B8(vm, ctx);
    float att = fn_802AB6B8(vm, ctx);
    Light* l = PORT_NEW(Light);
    l->Clear();
    l->f4c = 0;
    Color c(r, g, b, 1.0f);
    l->color = c;
    l->SetPos(pos);
    l->SetAtt(0.0f, 0.0f, att);
    fn_802787E8(lbl_803D617C, l);
    fn_802AB564(vm, ctx, l);
}
