#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6EEC[], lbl_803D6EF8[];
char* fn_801BBBB8(void* l);
void fn_801BBC00(void* l, void* p);
}
extern "C" char* fn_8028B9C8(int a)
{
    char* n = fn_801BBBB8(lbl_803D6EEC);
    if (!n) return 0;
    fn_801BBC00(lbl_803D6EF8, n);
    PORT_F(S32, n, 8) = a;
    return n;
}
