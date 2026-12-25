#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int fn_802AB650(void* o, int ch);
float fn_802AB6B8(void* o, int ch);
char* fn_802AB73C(void* o, int ch, int* own);
char* fn_801D5FBC(void* o, int ch, int stop);
void fn_801BBA44(void* p);   // operator delete[]
}
struct Sub0 {
    S32 pad0;
    S32 handle;
    char d[0x98]; VS2(a)
    virtual void Start(float, float, float, float, float, char*, int, int, int, int, int, int, int, int, int);   // slot 3
};
struct Gb { char d[0x40c]; Sub0 s[1]; S32 on; };
// Starts the entry's sub-object (+0x40c) from five float and eight integer channel arguments and a name, then records whether it got a handle (+0x4b0).
extern "C" void fn_801DCB84(char* o, int ch)
{
    int own;
    int a = fn_802AB650(o, ch);
    int b = fn_802AB650(o, ch);
    int c = fn_802AB650(o, ch);
    int d = fn_802AB650(o, ch);
    int e = fn_802AB650(o, ch);
    int f = fn_802AB650(o, ch);
    int g = fn_802AB650(o, ch);
    int h = fn_802AB650(o, ch);
    float f1 = fn_802AB6B8(o, ch);
    float f2 = fn_802AB6B8(o, ch);
    float f3 = fn_802AB6B8(o, ch);
    float f4 = fn_802AB6B8(o, ch);
    float f5 = fn_802AB6B8(o, ch);
    char* name = fn_802AB73C(o, ch, &own);
    Gb* en = (Gb*)fn_801D5FBC(o, ch, 0);
    Sub0* s = &en->s[0];
    en->s[0].Start(f5, f4, f3, f2, f1, name, h, g, f, e, d, c, b, a, 1);
    int on = 0;
    if (s->handle != 0) on = 1;
    en->on = on;
    if (own && name) fn_801BBA44(name);
}

