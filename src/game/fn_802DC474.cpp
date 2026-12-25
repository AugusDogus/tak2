#include "port/types.h"
#include "game/vtab.h"
extern "C" {
void CTextItem_dtor(void* p, int a);
void CMenuItem_dtor(void* p, int a);
void fn_802CD700(void* o, int a);
}
extern "C" void fn_802DC474(char* o, int a)
{
    CTextItem_dtor(o + 0x61b4, 2);
    char* p = o + 0x5e6c;
    CMenuItem_dtor(o + 0x6018, 2);
    CMenuItem_dtor(p, 2);
    CTextItem_dtor(o + 0x5c80, 2);
    fn_802CD700(o, a);
}
