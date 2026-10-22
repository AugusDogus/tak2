#include "port/types.h"
#include "game/vtab.h"
extern "C" { void fn_802B39F8(int a, char* b, char* c); }
extern "C" void fn_802B6ECC(char* o)
{
    fn_802B39F8(*(S32*)(o + 0x264), o + 0x260, o + 0x6c);
}
