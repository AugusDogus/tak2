#include "port/types.h"
extern "C" {
char* fn_802AB73C(void* o, int ch, S32* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_8023B958(char* g, char* name, unsigned char* out);   // out a3=1
struct Ret3 { F32 x, y, z; };   // 3-float result returned by value (the callee's definition)
Ret3 fn_8023BF5C(char* e, int b);   // returns by value like its definition (was an out pointer; host ABI, 2026-10-07)   // out a1=3
void fn_802AB5A4(void* o, int ch, float v);
void fn_801BBA44(void* p);   // operator delete[]
}
struct V3 { F32 x, y, z; };
// Looks up the name argument for the entry and pushes the three floats fn_8023BF5C returns.
extern "C" void fn_801DB608(char* o, int ch)
{
    unsigned char b;
    V3 out;
    int own;
    char* name = fn_802AB73C(o, ch, &own);
    char* e = fn_801D5FBC(o, ch, 0);
    fn_8023B958(e, name, &b);
    *(Ret3*)(&out.x) = fn_8023BF5C(e, b);
    fn_802AB5A4(o, ch, out.x);
    fn_802AB5A4(o, ch, out.y);
    fn_802AB5A4(o, ch, out.z);
    if (own && name) fn_801BBA44(name);
}
