#include "port/types.h"
extern "C" {
extern char lbl_80387F18[];
int CMenuItem_ctor(void*);
void CMenuItem_AddChild(void*, void*);
}
extern "C" char* fn_802C8530(char* o)
{
    char* a = o + 0x19c;
    CMenuItem_ctor(o);
    char* b = o + 0x338;
    *(GP(char)*)(o + 0x198) = lbl_80387F18;
    char* c = o + 0x4d4;
    char* d = o + 0x670;
    CMenuItem_ctor(a);
    CMenuItem_ctor(b);
    CMenuItem_ctor(c);
    CMenuItem_ctor(d);
    CMenuItem_AddChild(o, a);
    CMenuItem_AddChild(o, b);
    CMenuItem_AddChild(o, c);
    CMenuItem_AddChild(a, d);
    *(S32*)(o + 0x80c) = 0;
    *(S32*)(o + 0x810) = 0;
    *(S32*)(o + 0x814) = 0;
    *(S32*)(o + 0x818) = 1;
    return o;
}
