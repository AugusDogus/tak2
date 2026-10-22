// ppcdiff-run: --sane
// ppcdiff-run: --sane PPC_RETSEQ=fn_802AB6B8=1/2/3/4/5/6/7
#define F(T, p, off) PORT_F(T, p, off)
#include "port/types.h"
#include "math/vec.h"
extern "C" {
extern char lbl_803D617C[];              // light manager
void* memset(void*, int, unsigned long);
void* fn_801BB8D8(int);                  // new
void fn_802787E8(char*, void*);          // register a light
void fn_802AB564(void*, void*, void*);   // push an object result
float fn_802AB6B8(void*, void*);         // pop a float argument
}
// Script command "create light": pops position (x, y, z), colour (r, g, b) and the attenuation, creates a zeroed
// 0xbc-byte light (colour alpha 1, attenuation 0 / 0 / given), registers it and pushes it as the result.
extern "C" void fn_800971C4(void* vm, void* ctx)
{
    Vec3f pos;
    pos.x = fn_802AB6B8(vm, ctx);
    pos.y = fn_802AB6B8(vm, ctx);
    pos.z = fn_802AB6B8(vm, ctx);
    float r = fn_802AB6B8(vm, ctx);
    float g = fn_802AB6B8(vm, ctx);
    float b = fn_802AB6B8(vm, ctx);
    float att = fn_802AB6B8(vm, ctx);
    char* l = (char*)fn_801BB8D8(0xbc);
    memset(l, 0, 0xbc);
    F(F32, l, 0) = r;
    F(F32, l, 8) = b;
    F(F32, l, 4) = g;
    F(F32, l, 0xc) = 1.0f;
    F(S32, l, 0x4c) = 0;
    F(Vec3f, l, 0x10) = pos;
    F(F32, l, 0x54) = 0.0f;
    F(F32, l, 0x58) = att;
    F(F32, l, 0x50) = 0.0f;
    fn_802787E8(lbl_803D617C, l);
    fn_802AB564(vm, ctx, l);
}
