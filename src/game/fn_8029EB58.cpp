#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F84[];
void fn_801BAC74(void* p);
void fn_8029FEA0(void);
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_8029EB58(void)
{
    char* g = lbl_803D6F84;
    if (PORT_F(S32, g, 4)) {
        fn_801BAC74(PORT_F(char*, g, 4));
        fn_801BAC74(PORT_F(char*, g, 0x34));
        fn_801BAC74(PORT_F(char*, g, 0x38));
        fn_801BAC74(PORT_F(char*, g, 0x3c));
        fn_8029FEA0();
        memset(g, 0, 0xf4);
    }
}
