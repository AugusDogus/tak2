#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern S32 lbl_803D6DE0[];
void fn_80273934(int v);
int fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
// Resets the state: frees the block (+0x8c) and clears it.
extern "C" void fn_80273990(void)
{
    fn_80273934(1);
    char* g = (char*)lbl_803D6DE0;
    if (PORT_F(S32, g, 0x8c)) fn_801BAC74(PORT_F(char*, g, 0x8c));
    memset(g, 0, 0xa8);
}
