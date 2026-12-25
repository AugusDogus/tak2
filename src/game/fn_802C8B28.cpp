#include "port/types.h"
#include "game/vtab.h"
struct Ch { char d[0x4e4 - 0x19c + 0x19c - 0x19c]; };
extern "C" void CTextItem_SetText(void* p, int a);
extern "C" void fn_802C8B28(char* o, int i, int a)
{
    char* p = (char*)(i * 0x540);
    p += (int)o;
    p += 0x4e4;
    CTextItem_SetText(p, a);
}
