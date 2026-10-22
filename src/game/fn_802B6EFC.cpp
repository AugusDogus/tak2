#include "port/types.h"
#include "game/vtab.h"
struct O { F32 f0, f4, f8, fc, f10, f14; S32 i18; char a[0x6c]; S32 i88; };
extern "C" { void fn_802706B4(void* p, int a, float b, float c, float d, float e, float f, float g); }
extern "C" void fn_802B6EFC(O* o)
{
    o->i88 = 0;
    fn_802706B4((char*)o + 0x8c, o->i18, o->f0, o->f4, o->f10, o->f14, o->f8, o->fc);
}
