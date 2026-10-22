#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6224[];
void fn_8028AAE8(void);
int fn_801BAC74(void* p);
void* memset(void* p, int c, unsigned n);
}
extern "C" void fn_8028AB48(void)
{
    char* g = lbl_803D6224;
    if (PORT_F(S32, g, 4)) {
        fn_8028AAE8();
        fn_801BAC74(PORT_F(char*, g, 4));
        memset(g, 0, 0x90);
    }
}
