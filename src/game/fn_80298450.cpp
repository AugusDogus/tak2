#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F58[];
void fn_80298990(void);
void fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_80298450(void)
{
    fn_80298990();
    char* g = lbl_803D6F58;
    if (PORT_F(S32, g, 0)) fn_801BAC74(PORT_F(char*, g, 0));
    memset(g, 0, 0x2c);
}
