#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6F0C[], lbl_803D6F18[];
char* fn_801BBBB8(void* l);
void fn_801BBC00(void* l, void* p);
}
extern "C" char* fn_8028BBA0(void)
{
    char* n = fn_801BBBB8(lbl_803D6F0C);
    if (!n) return 0;
    fn_801BBC00(lbl_803D6F18, n);
    return n;
}
