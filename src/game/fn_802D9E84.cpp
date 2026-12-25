#include "port/types.h"
struct O { char pad[0x2d60]; F32 f60; F32 f64; };
extern "C" void CTextItem_SetText(void*, int);
extern "C" void fn_802D9E84(O* o, float a, float b, int pa4)
{
    CTextItem_SetText((char*)o + 0x2b74, pa4);
    o->f60 = a;
    o->f64 = b;
}
