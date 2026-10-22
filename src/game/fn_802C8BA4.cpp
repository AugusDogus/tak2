#include "port/types.h"
#include "game/vtab.h"
extern "C" void fn_802D3130(void* p, float x, float y);   // x, y (f1/f2) pass through untouched (retlive --args 2026-10-07)
extern "C" void fn_802C8BA4(char* o, unsigned i, float x, float y)
{
    if (i > 11) return;
    char* p = (char*)(i * 0x540);
    p += (int)o;
    fn_802D3130(p + 0x348, x, y);
}
