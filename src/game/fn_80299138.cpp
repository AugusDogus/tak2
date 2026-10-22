#include "port/types.h"
#include "game/vtab.h"
extern "C" { extern char lbl_803D6B98[]; }
extern "C" void fn_80299138(int i, int b_, int c)
{
    int off = i * 12;
    char* b = (char*)lbl_803D6B98;
    S32* p2 = (S32*)(b + 8);
    S32* p1 = (S32*)(b + 4);
    *(S32*)((char*)p2 + off) = c;
    *(S32*)((char*)p1 + off) = b_;
    *(S32*)(b + off) = 1;
}
