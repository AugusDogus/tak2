#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F84[];
int MemFree(void* p);
void fn_8029FEA0(void);
void* memset(void* p, int c, unsigned n);
}
extern "C" void EffectHandle__ShutdownSystem(void)
{
    char* g = lbl_803D6F84;
    if (PORT_F(S32, g, 4)) {
        MemFree(PORT_F(char*, g, 4));
        MemFree(PORT_F(char*, g, 0x34));
        MemFree(PORT_F(char*, g, 0x38));
        MemFree(PORT_F(char*, g, 0x3c));
        fn_8029FEA0();
        memset(g, 0, 0xf4);
    }
}
