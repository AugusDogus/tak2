#include "port/types.h"
#include "game/vtab.h"
extern "C" {
int ts_PopInt(void* o, int ch);
float ts_PopFloat(void* o, int ch);
char* ts_PopString(void* o, int ch, int* own);
char* ts_PopActor(void* o, int ch, int stop);
void Heap_DeleteArray(void* p);   // operator delete[]
}
struct Sub0 {
    S32 pad0;
    S32 handle;
    char d[0x98]; VS2(a)
    virtual void Start(float, float, float, float, float, char*, int, int, int, int, int, int, int, int, int);   // slot 3
};
struct Gb { char d[0x40c]; Sub0 s[1]; S32 on; };
// Starts the entry's sub-object (+0x40c) from five float and eight integer channel arguments and a name, then records whether it got a handle (+0x4b0).
extern "C" void Floater__InitPathInfo(char* o, int ch)
{
    int own;
    int a = ts_PopInt(o, ch);
    int b = ts_PopInt(o, ch);
    int c = ts_PopInt(o, ch);
    int d = ts_PopInt(o, ch);
    int e = ts_PopInt(o, ch);
    int f = ts_PopInt(o, ch);
    int g = ts_PopInt(o, ch);
    int h = ts_PopInt(o, ch);
    float f1 = ts_PopFloat(o, ch);
    float f2 = ts_PopFloat(o, ch);
    float f3 = ts_PopFloat(o, ch);
    float f4 = ts_PopFloat(o, ch);
    float f5 = ts_PopFloat(o, ch);
    char* name = ts_PopString(o, ch, &own);
    Gb* en = (Gb*)ts_PopActor(o, ch, 0);
    Sub0* s = &en->s[0];
    en->s[0].Start(f5, f4, f3, f2, f1, name, h, g, f, e, d, c, b, a, 1);
    int on = 0;
    if (s->handle != 0) on = 1;
    en->on = on;
    if (own && name) Heap_DeleteArray(name);
}

