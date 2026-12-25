#include "port/types.h"
#include "game/vtab.h"
extern "C" {
extern char lbl_803D6EEC[], lbl_803D6EF8[];
char* fn_801BBBB8(void* l);
void SList__PushFront(void* l, void* p);
}
extern "C" char* MatrixPool__Alloc(int a)
{
    char* n = fn_801BBBB8(lbl_803D6EEC);
    if (!n) return 0;
    SList__PushFront(lbl_803D6EF8, n);
    PORT_F(S32, n, 8) = a;
    return n;
}
