#include "port/types.h"
extern "C" {
extern char lbl_80386820[];
int CMenuItem_ctor(void*);
int fn_802D9A8C(void*);
void CMenuItem_AddChild(void*, void*);
void Sphere__EnsureAnimSet(void*, int);
}
extern "C" char* fn_802CD674(char* o)
{
    char* a = o + 0x1a0;
    CMenuItem_ctor(o);
    char* b = o + 0x2f10;
    *(GP(char)*)(o + 0x198) = lbl_80386820;
    fn_802D9A8C(a);
    fn_802D9A8C(b);
    CMenuItem_AddChild(o, a);
    CMenuItem_AddChild(a, b);
    Sphere__EnsureAnimSet(o, 0);
    Sphere__EnsureAnimSet(a, 0);
    *(S32*)(o + 0x19c) = 0;
    return o;
}
