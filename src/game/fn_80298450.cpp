#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F58[];
void ReflectionMgr__FreeAll(void);
int MemFree(void* p);
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_80298450(void)
{
    ReflectionMgr__FreeAll();
    char* g = lbl_803D6F58;
    if (PORT_F(S32, g, 0)) MemFree(PORT_F(char*, g, 0));
    memset(g, 0, 0x2c);
}
